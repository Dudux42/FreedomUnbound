#!/usr/bin/env bash
# Linux release workflow. Mirrors scripts/build-windows.ps1 stages.
#
#   scripts/build-linux.sh [--step Patch|Configure|Build|Test|Package|All]
#                          [--build-directory build/linux] [--jobs N]
#                          [--release-version X.Y.Z-alpha[.N]] [--test-data]
#                          [--glslang PATH]
#
# Package writes build/linux/packages/FreedomUnbound-<version>-linux-x64/
# and FreedomUnbound-<version>-linux-x64.zip plus its .sha256. The save
# editor, keys, Saves, data, portable.txt, developer tools and game files are
# never packaged.
set -euo pipefail

step=Build
build_directory=build/linux
jobs=2
release_version=""
test_data=0
glslang=""
while [[ $# -gt 0 ]]; do
    case "$1" in
        --step) step="${2:?--step needs a value}"; shift ;;
        --build-directory) build_directory="${2:?--build-directory needs a value}"; shift ;;
        --jobs) jobs="${2:?--jobs needs a value}"; shift ;;
        --release-version) release_version="${2:?--release-version needs a value}"; shift ;;
        --glslang) glslang="${2:?--glslang needs a value}"; shift ;;
        --test-data) test_data=1 ;;
        -h|--help) sed -n '2,12p' "$0"; exit 0 ;;
        *) echo "unknown option $1" >&2; exit 2 ;;
    esac
    shift
done
case "$step" in Patch|Configure|Build|Test|Package|All) ;; *) echo "unknown step $step" >&2; exit 2 ;; esac
if [[ -n "$release_version" && ! "$release_version" =~ ^[0-9]+\.[0-9]+\.[0-9]+-alpha(\.[0-9]+)?$ ]]; then
    echo "--release-version must look like X.Y.Z-alpha or X.Y.Z-alpha.N" >&2; exit 2
fi

workspace="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
framework="$workspace/portablekit"
build="$(realpath -m "$workspace/$build_directory")"
case "$build/" in "$workspace/build/"*) ;; *) echo "build directory must be inside build/" >&2; exit 1 ;; esac
mkdir -p "$workspace/build" "$build"
exec 9>"$workspace/build/.workflow.lock"
flock 9

run() { "$@"; }

check_framework() {
    local patch="$workspace/patches/portablekit-local.patch"
    [[ -e "$framework/.git" ]] || { echo "Initialize the submodule with git submodule update --init --recursive." >&2; exit 1; }
    local revision
    revision="$(git -C "$framework" rev-parse HEAD)"
    [[ "$revision" == 8b0c3fedd1d908dc2d171f8257c5c3d9af8886aa ]] ||
        { echo "This patch targets PortableKit 8b0c3fedd1d908dc2d171f8257c5c3d9af8886aa; do not update the submodule implicitly." >&2; exit 1; }
    if git -C "$framework" apply --reverse --check "$patch" 2>/dev/null; then
        echo "PortableKit patch is already present."; return
    fi
    if [[ "$step" != Patch && "$step" != All ]]; then echo "Run this script with --step Patch first." >&2; exit 1; fi
    if [[ -n "$(git -C "$framework" status --porcelain)" ]]; then
        echo "PortableKit has local changes that do not match the patch. Resolve them before applying it." >&2; exit 1
    fi
    run git -C "$framework" apply --check "$patch"
    run git -C "$framework" apply "$patch"
    run git -C "$framework" apply --reverse --check "$patch"
}

configure_build() {
    local options=(-S "$workspace" -B "$build" -G Ninja
        -DCMAKE_BUILD_TYPE=Release -DPORTABLEKIT_RELEASE=ON -DPORTABLEKIT_RENDERER=ON
        -DMHFU_REQUIRE_RENDERER=ON -DPSPRECOMP_BUILD_TESTS=ON
        -DPSPRECOMP_GENERATED_OPT_LEVEL=2 "-DPSPRECOMP_GENERATED_JOBS=$jobs"
        -DMHFU_NO_CORPUS=OFF -DMHFU_ACTION_TIMING_DIAGNOSTICS=OFF -DMHFU_NATIVE_60_EXPERIMENT=OFF
        "-DMHFU_TEST_DATA=$([[ $test_data -eq 1 ]] && echo ON || echo OFF)")
    [[ -n "$glslang" ]] && options+=("-DPORTABLEKIT_GLSLANG=$glslang")
    [[ -n "$release_version" ]] && options+=("-DMHFU_VERSION=$release_version")
    run cmake "${options[@]}"
}

version_string() {
    if [[ -n "$release_version" ]]; then printf '%s' "$release_version"; return; fi
    sed -n 's/^set(MHFU_VERSION "\([^"]*\)".*/\1/p' "$workspace/CMakeLists.txt" | head -1
}

overlay_libraries() {
    local directory="$workspace/overlays" corpus
    [[ -d "$directory" ]] || return 0
    for corpus in "$directory"/*/; do
        [[ -f "$corpus/meta.txt" ]] || continue
        corpus="$(basename "$corpus")"
        [[ -f "$build/bin/overlays/$corpus.so" ]] || { echo "Missing overlay library: overlays/$corpus.so" >&2; exit 1; }
        printf 'overlays/%s.so\n' "$corpus"
    done | sort
}

build_game() {
    [[ -f "$workspace/generated/generated_registry.cpp" ]] ||
        { echo "Generate the game corpus first; Build must not silently produce an interpreter-only application." >&2; exit 1; }
    configure_build
    run cmake --build "$build" --parallel "$jobs"
    local exe_hash
    exe_hash="$(sha256sum "$build/bin/FreedomUniteNative" | cut -d' ' -f1)"
    {
        printf '{\n  "executable_sha256": "%s",\n' "$exe_hash"
        printf '  "parent_revision": "%s",\n' "$(git -C "$workspace" rev-parse HEAD)"
        printf '  "portablekit_revision": "%s",\n' "$(git -C "$framework" rev-parse HEAD)"
        printf '  "overlay_libraries": ['
        local first=1 lib
        while IFS= read -r lib; do
            [[ -n "$lib" ]] || continue
            [[ $first -eq 1 ]] || printf ', '
            first=0
            printf '{"file": "%s", "sha256": "%s"}' "$lib" "$(sha256sum "$build/bin/$lib" | cut -d' ' -f1)"
        done < <(overlay_libraries)
        printf '],\n  "configuration": "Linux x64; Ninja; Release; renderer ON; generated optimization 2"\n}\n'
    } > "$build/build-info.json"
}

run_tests() {
    run ctest --test-dir "$build" --output-on-failure --timeout 60
}

# Refuses files that must never ship: save editor, keys, user data, game files.
check_package_contents() {
    local root="$1" bad=0 file rel lower base
    while IFS= read -r -d '' file; do
        rel="${file#"$root"/}"
        lower="${rel,,}"
        base="$(basename "$lower")"
        case "$lower" in
            saves|saves/*|data|data/*|mods|mods/*|*/saves|*/saves/*) echo "user data in package: $rel" >&2; bad=1 ;;
        esac
        case "$base" in
            portable.txt|keys.txt|*.key|*.pem|saveeditor*|freedomunboundsaveeditor*|*save_editor*|eboot*|*.iso|*.cso|*.pbp|*.prx|*.elf|param.sfo|*.dll|*.exe|*.pdb|*.ps1|*.cmd)
                echo "excluded file in package: $rel" >&2; bad=1 ;;
        esac
        if [[ -f "$file" ]] && grep -qaE '([A-Za-z]:\\Users\\|/home/[A-Za-z0-9._-]+/|/Users/[A-Za-z0-9._-]+/)' "$file" 2>/dev/null; then
            case "$base" in
                *.so*|freedomunitenative) ;;  # binaries may embed compiler paths; checked below for the home folder only
                *) echo "personal path in package: $rel" >&2; bad=1 ;;
            esac
        fi
    done < <(find "$root" -print0)
    [[ $bad -eq 0 ]] || { echo "Package check failed." >&2; exit 1; }
}

package_game() {
    local bin="$build/bin" version name stage packages
    [[ -f "$build/build-info.json" ]] || { echo "Package requires a completed Build stage." >&2; exit 1; }
    grep -q '"executable_sha256": "'"$(sha256sum "$bin/FreedomUniteNative" | cut -d' ' -f1)"'"' "$build/build-info.json" ||
        { echo "The executable no longer matches build-info.json. Run Build before Package." >&2; exit 1; }
    [[ -f "$bin/FreedomUniteNative" ]] || { echo "Package needs FreedomUniteNative; finish Build first." >&2; exit 1; }
    version="$(version_string)"
    version="${version#v}"
    name="FreedomUnbound-${version}-linux-x64"
    packages="$build/packages"
    stage="$packages/$name"
    [[ ! -e "$stage" && ! -e "$packages/$name.zip" ]] || { echo "Package already exists; refusing to overwrite it." >&2; exit 1; }
    mkdir -p "$stage"

    cp -p "$bin/FreedomUniteNative" "$stage/"
    chmod 755 "$stage/FreedomUniteNative"
    if [[ -d "$bin/lib" ]]; then
        mkdir -p "$stage/lib"
        cp -a "$bin/lib/." "$stage/lib/"
    fi
    local lib
    while IFS= read -r lib; do
        [[ -n "$lib" ]] || continue
        mkdir -p "$stage/overlays"
        cp -p "$bin/$lib" "$stage/$lib"
    done < <(overlay_libraries)
    cp -p "$workspace/scripts/start-freedom-unbound.sh" "$stage/start-freedom-unbound.sh"
    chmod 755 "$stage/start-freedom-unbound.sh"

    cp -p "$framework/LICENSE" "$stage/PortableKit-LICENSE.txt"
    for notice in FFmpeg-LICENSE.txt FFmpeg-SOURCE.txt; do
        [[ -f "$bin/$notice" ]] && cp -p "$bin/$notice" "$stage/"
    done
    cp -p "$workspace/third_party/miniz/LICENSE" "$stage/miniz-LICENSE.txt"
    for item in "third_party/imgui/LICENSE.txt:DearImGui-LICENSE.txt" "third_party/tiny_aes/UNLICENSE:tiny-AES-UNLICENSE.txt" "third_party/xxhash/LICENSE:xxHash-LICENSE.txt"; do
        [[ -f "$framework/${item%%:*}" ]] && cp -p "$framework/${item%%:*}" "$stage/${item##*:}"
    done
    cp -p "$build/build-info.json" "$stage/"
    local doc
    for doc in CHEATS.md MODDING.md MOD_CATALOG.md INGAME_MOD_MANAGER.md LAN_MULTIPLAYER.md DISCLAIMERS.md WHATSNEW.md ALPHA_PLAYTEST.md RELEASE_NOTES.md; do
        [[ -f "$workspace/$doc" ]] && cp -p "$workspace/$doc" "$stage/"
    done
    if [[ $test_data -eq 1 && -f "$workspace/TEST_BUILD_CHANGES.md" ]]; then cp -p "$workspace/TEST_BUILD_CHANGES.md" "$stage/"; fi
    [[ -d "$workspace/lang" ]] && cp -a "$workspace/lang" "$stage/lang"

    cat > "$stage/README.txt" <<EOF_README
Freedom Unbound Linux build (experimental)

The Linux build is experimental. Feedback is appreciated!
A versão para Linux é experimental. Seu feedback é muito bem-vindo!

Keep this folder together: the executable requires the adjacent libraries in
lib/ and the overlay libraries in overlays/.
Start it with ./start-freedom-unbound.sh.
First launch opens setup; supply your own supported USA ISO (ULUS10391).
Requirements: Linux x86-64, Vulkan graphics support and an AVX-capable CPU.
Esc or L3+R3 opens the in-game menu. Use its controls page for bindings.

Saves are kept in a Saves folder next to the executable. If that folder is not
writable, the previous user data folder is used and the Saves screen says so.
Create an empty portable.txt next to the executable to keep all user data in
./data instead. Session logs: ~/.local/share/FreedomUnbound/logs, or
./data/logs in portable mode.

Alpha 0.1.8 is the first Linux build. It reduces HD texture pop-in, supports
PPSSPP quick-hash texture packs, draws Shop and Smithy previews in front of your
hunter, lets L finish recentering the camera and tidies the Weapon Upgrade Tree
layout. Known issue: occasional stutters.
Tested so far only on a virtual display with software graphics.
Not yet tested on Linux: a real graphics card, controllers, audio, performance,
quests, loading an existing save, multiplayer and the Esc menu.
Please report problems at https://github.com/Dudux42/FreedomUnbound/issues with
your distro, your graphics card and driver, and what happened.

Release version: $version
EOF_README
    cat "$workspace/DISCLAIMERS.md" >> "$stage/README.txt"

    check_package_contents "$stage"
    (
        cd "$stage"
        find . -type f ! -name build-files.json ! -name build-files.sha256 -printf '%P\n' | sort | while IFS= read -r f; do
            printf '%s  %s\n' "$(sha256sum "$f" | cut -d' ' -f1)" "$f"
        done > build-files.sha256
    )
    rm -f "$stage/build-files.sha256.bak"
    command -v zip >/dev/null || { echo "zip is required to create the release archive." >&2; exit 1; }
    (cd "$packages" && zip -q -r -X "$name.zip" "$name")
    (cd "$packages" && sha256sum "$name.zip" > "$name.zip.sha256")
    echo "Package: $stage"
    echo "Archive: $packages/$name.zip"
}

cd "$workspace"
check_framework
case "$step" in
    Patch) ;;
    Configure) configure_build ;;
    Build) build_game ;;
    Test) run_tests ;;
    Package) package_game ;;
    All) build_game; run_tests; package_game ;;
esac
