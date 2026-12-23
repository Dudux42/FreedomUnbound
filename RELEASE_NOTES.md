# Freedom Unbound — Alpha 0.1.8

23 December 2026 · Windows x64 and Linux x64 (experimental) · `v0.1.8-alpha`

## Linux (experimental)

**The Linux version is experimental. Your feedback is wanted and appreciated!**

- **First Linux x64 version.** Extract the `.zip` and start
  `./start-freedom-unbound.sh`. It needs Vulkan graphics, an AVX-capable CPU
  and your own USA ISO (ULUS10391).
- **Tested so far:** only on a virtual display with software graphics. That
  covered installing the game, creating a new character, autosave, the village,
  and the Shop and Smithy lists.
- **Not tested yet:** a real Linux graphics card, controllers, audio,
  performance, quests, loading an existing save, multiplayer and the Esc menu.
- **How to help:** open an issue at
  https://github.com/Dudux42/FreedomUnbound/issues and include your distro, your
  graphics card and driver, and what happened. Reports that it works help too.

## HD textures

- HD texture packs are prepared faster when you change areas, which reduces
  pop-in.
- Texture packs that use the PPSSPP **quick** hash are now supported.

## Fixes

- **Shop and Smithy preview:** weapon and armour models now draw in front of
  your hunter instead of behind.
- **Camera:** pressing **L** now lets the camera finish recentering behind your
  hunter.

## Mods

- **Weapon Upgrade Tree:** a more compact layout with smaller weapon cards, and
  a legend with aligned icons and wrapped text.

## Known issues

- Occasional stutters, sometimes with audio dropouts on some PCs.
- HD texture packs can still pop in, especially on a first visit to an area.
- LAN multiplayer (Host/Join before boot) is untested.
- Frame interpolation can distort the background inside the hunter's house.
- The Gathering Map hints are currently shown in English only.

# Freedom Unbound — Alpha 0.1.8 (Português do Brasil)

23 de dezembro de 2026 · Windows x64 e Linux x64 (experimental) · `v0.1.8-alpha`

## Linux (experimental)

**A versão para Linux é experimental. Queremos o seu feedback, e ele é muito bem-vindo!**

- **Primeira versão para Linux x64.** Extraia o `.zip` e inicie o
  `./start-freedom-unbound.sh`. É preciso ter vídeo compatível com Vulkan, um
  processador com AVX e a sua própria ISO americana (ULUS10391).
- **Testado até agora:** somente em uma tela virtual com gráficos por software.
  O teste cobriu a instalação do jogo, a criação de um personagem, o salvamento
  automático, a vila e as listas da Loja e da Ferraria.
- **Ainda não testado:** uma placa de vídeo real no Linux, controles, áudio,
  desempenho, missões, carregar um save existente, multijogador e o menu do Esc.
- **Como ajudar:** abra uma issue em
  https://github.com/Dudux42/FreedomUnbound/issues e informe a sua distribuição,
  a placa de vídeo e o driver, e o que aconteceu. Avisar que funcionou também
  ajuda.

## Texturas HD

- Os pacotes de texturas HD são preparados mais rápido quando você muda de área,
  o que reduz o atraso no aparecimento das texturas.
- Pacotes de texturas que usam o hash **quick** do PPSSPP agora são compatíveis.

## Correções

- **Prévia da Loja e da Ferraria:** os modelos de armas e armaduras agora aparecem
  na frente do caçador, e não atrás.
- **Câmera:** ao apertar **L**, a câmera agora termina de se centralizar atrás do
  caçador.

## Mods

- **Árvore de Melhoria de Armas:** um layout mais compacto, com cartões de armas
  menores e uma legenda com ícones alinhados e quebra de linha no texto.

## Problemas conhecidos

- Travadinhas ocasionais, às vezes com cortes de som em alguns PCs.
- As texturas HD ainda podem aparecer com atraso, principalmente na primeira
  visita a uma área.
- O multijogador por LAN (Hospedar/Entrar antes de iniciar) não foi testado.
- A interpolação de quadros pode distorcer o fundo dentro da casa do caçador.
- As dicas do Mapa de Coleta aparecem só em inglês.

# Freedom Unbound — Alpha 0.1.7

18 December 2026 · Windows x64 · `v0.1.7-alpha`

## Saves

- **Local Saves folder:** saves now live in a `Saves` folder next to
  `FreedomUnbound.exe` instead of on `C:`. On first start, existing saves and
  Equipment Wishlist pins are copied over, and the originals on `C:` are left
  untouched. If the game folder is not writable (for example under
  `Program Files`), saves stay on `C:` and the Saves screen shows a notice.
- Import, export and automatic backups use the same `Saves` folder.
- `portable.txt` still keeps settings, logs and mods in `data`, while saves
  stay in `Saves`.
- **Copy `Saves` out before deleting an old game folder.**

## Fixes

- **"Lower frame rate when behind" (Auto FPS):** the frame rate now steps down
  from 60 to 45 to 30 FPS and climbs back up on its own, instead of getting
  stuck at 30.
- **Language flags:** switching the launcher language with the flags now works.
- **Mod catalog:** mods listed on their own release no longer make the catalog
  report "invalid or duplicate entry".

## Mods

- **Weapon Upgrade Tree** (**F8** while it is enabled) and **Solo Guildhall
  Scaling** are available as separate downloads from the in-game mod catalog
  (**F9**).
- **Camera Unbound** fixes **LB** snapping the camera back behind your hunter.
- Mod packs are separate downloads, not bundled.

## Known issues

- HD texture packs can still pop in. A fix is planned for 0.1.8.
- LAN multiplayer (Host/Join before boot) is untested.
- In the equipment shop preview, weapon and armour models can draw behind the
  hunter.
- Some PCs may see occasional stutter with audio dropouts.
- Frame interpolation can distort the background inside the hunter's house.
- The Gathering Map hints are currently shown in English only.

# Freedom Unbound — Alpha 0.1.6

31 October 2026 · Windows x64 · `v0.1.6-alpha`

## Equipment Wishlist and mods

- **Equipment Wishlist mod (separate download):** the wishlist is a mod, not
  part of the launcher. With that mod installed and switched on, you can now pin
  equipment from any page of the smithy list, not only the first, and its
  **Pin materials** and **Remove pin** hints follow the launcher language.
  Without the mod, F7 does nothing.
- **Mod support:** this release includes the support needed for the **Weapon
  Upgrade Tree** and **Solo Guildhall Scaling** mods. Both are separate
  downloads, released shortly after 0.1.6. While Weapon Upgrade Tree is on,
  **F8** is reserved for it.
- Camera Unbound stays at version 0.3.0 for this release.

## Saves and launcher

- **Save portraits:** each save card always shows a portrait. If a hunter's
  portrait is out of date, the most recent one for that slot is shown; if
  there is none, a placeholder appears.
- **Load** buttons on save cards can now be reached and highlighted with the
  keyboard and gamepad.
- **Mods page:** a mod's details now open at the top, on its name and
  description.
- Importing a save now always makes a fresh backup of your current save first,
  even if it hasn't changed since the last backup. Automatic backups are more
  reliable.
- **Brazilian Portuguese:** new and corrected launcher text, including the
  language flag tooltips, the smithy hints and the reserved-key notes.

## Known issues

- In the equipment shop preview, weapon and armour models can draw behind the
  hunter.
- Some PCs may see short stutters with brief sound dropouts. We're
  investigating.
- Experimental interpolation can distort the background inside the hunter's
  house; use 30 FPS if this happens.
- HD textures can still pop in on first visits.
- The Gathering Map options are shown in English only.
- The LAN hunt is not fully tested: completed multiplayer quests, rewards and
  save/reload on separate PCs are still pending.

# Freedom Unbound — Alpha 0.1.5

19 October 2026 · Windows x64 · `v0.1.5-alpha`

## Display and texture packs

- **Fill** aspect ratio: widescreen, 16:10 and resized windows show a wider 3D
  view instead of falling back to Original. Menus and other 2D screens keep
  their shape.
- **F10** switches the installed HD texture pack off/on, and only while a
  texture pack is installed; without one, F10 does nothing.
- Texture warmup: when a quest area or the village/lobby starts, textures that
  scene used on earlier visits are prepared before drawing, within a time and
  memory budget, with the normal loading as fallback.

## Keys and in-game panels

- **Equipment Wishlist (F7):** an in-game panel for the Equipment Wishlist mod,
  with crafted-item notices. F9 from the panel switches to the mod manager.
- **F7** is reserved only while the Equipment Wishlist mod is on, and **F10**
  only while a texture pack is installed; otherwise you can bind them to game
  controls. **F8** is free for your own bindings. Esc, F3, F9 and F12 stay
  reserved.

## Saves and launcher

- Save-screen error messages and the **Game data** label follow the launcher
  language, including Brazilian Portuguese.
- The application name is **FreedomUnbound**.
- Installing a mod version that is already installed now says **mod is already
  installed**. Installing an older version asks **A newer version is already
  installed. replace it?** with Yes/No (No is selected first). Both apply to
  dropped ZIPs and to catalog installs.
- As before, the **Load** button keeps sound off under the loading screen and
  turns it back on in the village, with your volume and mute settings.

## Mods

- Mods currently switch on built-in features only. Texture packs and text mods
  are fully supported, and anyone can make them; new features or game logic
  can't be added as third-party mods yet. A plugin system that lets mods add
  their own features is coming.
- Shared Guild Progression writes its changes into your save, so turning the
  mod off later doesn't undo progress you've already saved.
- pt-BR accented letters now match the game's font in the pt-BR mod 0.2.3.

## Known issues

- HD textures can still pop in on first visits: the warmup currently prepares
  2 of the 33 known village textures in time.
- Experimental interpolation can still distort the background inside the
  hunter's house; use 30 FPS if this happens.
- The Gathering Map options and the Equipment Wishlist close hint are shown in
  English only.
- The LAN hunt is not fully tested: completed multiplayer quests, rewards and
  save/reload on separate PCs are still pending.

# Freedom Unbound — Alpha 0.1.4

17 October 2026 · Windows x64 · `v0.1.4-alpha`

## Mod downloads and organization

- Download mods directly from the launcher, with progress, cancellation, exact
  size/SHA-256 verification and the normal install review.
- The built-in index is named **Freedom Unbound Official Mod Page**.
- Add public GitHub indexes; saved sources appear in separate expandable groups.
  Click a heading to show or hide its mods. Each source has its own refresh,
  error handling and download cache; custom sources can be removed.
- Installed versions are shown. New mods remain off until enabled; replacing an
  installed version keeps its enabled state. ZIP drag-and-drop still works.
- Move up/down actions have been removed from the installed mod list.

## In-game mod controls

- **F9** opens the built-in in-game mod manager. Supported gameplay mods can be
  toggled live; restart-only packs and save-affecting mods are identified.
- Gameplay keeps running while the panel is open, with gameplay input captured
  while navigating it. Close with F9, Esc or the controller Back button.
- Gathering Map includes independent gathering/mining/bug/carving options.
- **F10** switches the installed Freedom Unbound HD texture pack off/on during
  gameplay and saves that choice. The mod pack itself is a separate download.
- Includes the current native support for buff indicators, equipment material
  pinning, map markers, controller prompts, return timers and the other supported
  optional mods. These providers do not enable or bundle the mod ZIPs.

## Network and launcher

- Pre-game LAN Host/Join controls and network status are available in Settings.
  Join the same Online Gathering Hall number on every participating PC.
- Keeps the rotatable equipped-hunter previews, HD preview materials, equipment
  icons/colors, per-hunter loading, native Windows dialogs and foreground fixes.
- Keeps the progression-testing cheats, including progression-aware crafting,
  owned-decoration lists and optional L+R quest completion.

## Setup and current limits

Extract the complete Windows x64 ZIP and run **FreedomUnbound.exe**. You need a
Vulkan-capable graphics driver, an AVX-capable CPU, the Microsoft Visual C++ x64
runtime and your own supported USA PSP game image (ULUS10391). Keep all adjacent
DLLs, overlay libraries and startup scripts together.

Gameplay is 30 FPS. Higher presentation rates use experimental interpolation;
the hunter-house background issue remains known. Full campaign, all weapons and
monsters, broad PC compatibility, and internet/cross-emulator multiplayer are
not established. LAN Hall visibility/movement and transport checks have passed;
completed multiplayer quests, rewards and save/reload are still pending in the
recorded LAN validation. See LAN_MULTIPLAYER.md and the feature guides.

This package contains no game image, extracted original executable, personal
saves, installed mod packs or game-derived preview caches.

## AI-use disclosure

Freedom Unbound uses AI-assisted workflows for development, technical research,
debugging, testing support, documentation and some original project artwork.
AI-assisted work can contain errors. The project's recorded tests and known
limitations describe what has actually been checked; AI assistance does not
establish complete gameplay compatibility or an absence of bugs.

## Legal disclaimer

**Freedom Unbound** is an independent project and is not affiliated
with, authorized by, sponsored by, or endorsed by CAPCOM, Sony, or any of their
affiliates.

Monster Hunter, Monster Hunter Freedom Unite, CAPCOM, PlayStation, PSP, and all
related trademarks, game assets, artwork, audio, characters, and other intellectual
property belong to their respective owners.

**Freedom Unbound** does not distribute the original game files or game assets:
no disc image, original PSP executable or data files, and no original game
textures, models, audio or video. You must provide the required files from your
own legally obtained copy of **Monster Hunter Freedom Unite for PSP**. The
installer verifies the supported original **USA release (ULUS10391)**; other
releases are not currently supported.

Users are solely responsible for obtaining, dumping, extracting and using their
game copy in accordance with the laws applicable in their jurisdiction.

**Freedom Unbound** does not support, provide, link to, or encourage the use of
unauthorized or pirated copies of the game.

References to the original game and its trademarks are made solely for
identification, compatibility and interoperability purposes.

Screenshots and other depictions of the original game may be used to document
or demonstrate Freedom Unbound's functionality. All depicted third-party game
content remains the property of its respective rights holders.

Any license covering Freedom Unbound's own original code and materials does
not grant rights to third-party intellectual property. Third-party components
retain their respective licenses and notices.

**Freedom Unbound provides the software, not the game. You must provide your
own legally obtained copy.**
