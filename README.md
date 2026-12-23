<p align="center">
  <img src="assets/branding/freedom-unbound-logo-v2.png" alt="Freedom Unbound" width="640">
</p>

# Freedom Unbound — Alpha 0.1.8

<img src="assets/branding/wyvern-works-logo.png" width="96" alt="Team Wyvern Works"> Created by Team Wyvern Works

> **The Linux version is experimental, and your feedback is wanted and appreciated.** Alpha 0.1.8 is the first version for Linux, and it has had only limited testing. Please [open an issue](https://github.com/Dudux42/FreedomUnbound/issues) with your distro, your graphics card and driver, and what happened. See [what has been tested](#linux-experimental).

## What is Freedom Unbound?

**Freedom Unbound** is Team Wyvern Works' native PC recompilation of **Monster Hunter Freedom Unite**, built on [PortableKit](https://github.com/TeamGDB/PortableKit). It runs the game as a native application on Windows and, experimentally, on Linux, with a dedicated launcher, configurable controls, save management and optional mods.

Play Freedom Unite on PC with a dedicated launcher, configurable controls, save management and optional mods. You need your own supported USA copy of the game; game files and saves are not included.

## Current stage — Alpha 0.1.8, 23 December 2026

**Playable alpha.** Various Village Elder quests have been tested through **★3**, including progression, hunting, saving and reloading. The full game is expected to be playable, but a complete playthrough has not yet been verified.

Current features:

- Native PC gameplay at the original **30 FPS**, with optional experimental interpolation.
- A dedicated launcher with English and Brazilian Portuguese interface options.
- **Fill** aspect ratio: widescreen, 16:10 and resized windows show a wider 3D view; menus and other 2D screens keep their shape.
- **Portable game data:** saves live in a `Saves` folder next to `FreedomUnbound.exe`. With a `portable.txt` file next to the executable, settings, logs and mods are kept in a `data` folder there as well.
- Three save cards with rotatable equipped hunters, equipment details, rank, Zenny, Pokke/Guild Points and play time.
- A **Load** button for each occupied card to start that hunter.
- Automatic and manual save backups, restore, and compatible PSP save import/export.
- Configurable keyboard, mouse and gamepad controls.
- Optional texture, text and supported gameplay mods, with verified downloads from the launcher's Mod Catalog, including saved custom GitHub indexes and expandable source groups.
- A **Weapon Upgrade Tree** panel (**F8**) while the Weapon Upgrade Tree mod is enabled.
- **Solo Guildhall Scaling** support for the mod of the same name.
- An in-game mod manager (**F9**), plus a toggle for an installed texture pack such as the HD pack (**F10**); F10 does nothing if no texture pack is installed.
- An Equipment Wishlist panel (**F7**) while the Equipment Wishlist mod is enabled.
- **F7** only does something while its mod is enabled, **F8** only while the Weapon Upgrade Tree mod is enabled, and **F10** only while a texture pack is installed; otherwise you can bind them to game controls.
- The **Game data** label and save error messages on the **Saves** screen follow the launcher language, including Brazilian Portuguese.
- Texture packs prepare the replacement textures already seen in a quest area before it is first drawn, reducing pop-in.
- The launcher, window title and logs use the **Freedom Unbound** name.
- LAN Host/Join controls for the Online Gathering Hall.
- Optional cheats for progression testing.
- Screenshots, update checks and a built-in bug report tool.

### What's new in Alpha 0.1.8

- **Linux x64 (experimental):** the first version of Freedom Unbound for Linux.
- **HD textures:** texture packs are prepared faster when you change areas, which reduces pop-in, and packs that use the PPSSPP **quick** hash are now supported.
- **Shop and Smithy preview:** weapon and armour models now draw in front of your hunter instead of behind.
- **Camera:** pressing **L** now lets the camera finish recentering behind your hunter.
- **Weapon Upgrade Tree:** a more compact layout with smaller weapon cards and a tidier legend.

### Linux (experimental)

- **Tested so far:** only on a virtual display with software graphics. That covered installing the game, creating a new character, autosave, the village, and the Shop and Smithy lists.
- **Not tested yet:** a real Linux graphics card, controllers, audio, performance, quests, loading an existing save, multiplayer and the Esc menu.
- **Feedback:** if you try it, please [open an issue](https://github.com/Dudux42/FreedomUnbound/issues) with your distro, your graphics card and driver, and what happened. Reports that it works help too.

See [release notes](RELEASE_NOTES.md) and [What's new](WHATSNEW.md) for details.

**Known issues:**

- Occasional stutters, sometimes with audio dropouts on some PCs.
- HD texture packs can still pop in, especially on a first visit to an area.
- LAN multiplayer (Host/Join before boot) is untested in 0.1.8.
- Frame interpolation can distort the background inside the hunter's house. Use 30 FPS if this happens.
- The Gathering Map hints are currently shown in English only.
- Brief loading hitches may occur. Internet play, cross-emulator compatibility, broader hardware coverage and a complete campaign playthrough are unverified.

## Next steps

1. Broaden testing across quests, weapons, monsters, maps and different PCs.
2. Fix reported gameplay, save and stability issues.
3. Improve interpolation, loading and launcher usability.
4. Complete LAN hunt/reward/save testing and study internet/cross-emulator play; native 60 FPS remains a later goal.
5. Improve the experimental Linux version with your feedback and release a macOS version in 0.1.9, then Freedom Unbound 1.0. A Switch homebrew version is being studied.

These are development goals, with no confirmed release dates.

## Mods

Find my Freedom Unite mods, downloads and installation guides in [Freedom Unbound Mods](https://github.com/Dudux42/FreedomUnboundmods).

**No mods ship with 0.1.8.** The download contains no texture packs, text mods or gameplay mods; every mod is a separate, optional download through the launcher's **Mod Catalog** or [Freedom Unbound Mods](https://github.com/Dudux42/FreedomUnboundmods).

### How to install and enable mods

- **From the launcher:** open **Mods > Browse downloadable mods**, choose an index and version, review the download, then install and enable it. The **Freedom Unbound Official Mod Page** is included; you can add custom public GitHub indexes and expand or collapse each group. Downloads are checked against the index's size and SHA-256 before installation review.
- **From a ZIP:** download the mod ZIP and **do not extract it**. Drop it onto the launcher's **Mods** page, review the details, choose **Install**, then turn it on.
- New installs remain disabled until you enable them. Press **F9** in game to manage supported mods and open a mod's **Options**.
- Enable only one texture pack at a time.

Mods are downloaded separately. Check each mod's guide for launcher requirements, controls and known limitations. Some mods change saved progress. Shared Guild Progression, for example, writes its changes into your save, so turning the mod off later won't undo progress already saved.

### Current mod framework

Right now a mod can be:

- a **texture pack** (including HD artwork);
- a **text mod**, with its own font folder;
- a **toggle** for a feature already built into the launcher.

Mods are data packages (a `mod.json` plus their files). Texture packs and text mods are fully supported, and anyone can make them. New features or game logic can't be added as third-party mods yet, so please don't start building one expecting it to load. A plugin system that lets mods add their own features is coming soon.

Want to build your own? Read [Modding Freedom Unbound](MODDING.md). For native gameplay and overlay providers, see [Native Overlay Support](NATIVE_OVERLAY_SUPPORT.md).

### Official mods

| Mod | What it does |
| --- | --- |
| **Just Damage Numbers** | Shows how much damage each hit deals, right above the impact, with a small `*` on critical hits. In **F9 Options** you can change the number size, the hit colours and the strength of the white outline. |
| **Gathering Unbound** | An icon appears above your hunter when there's something nearby to use: a pickaxe for mining, a bug net for bugs, a knife for carving and a question mark for regular gathering. Hold Circle (or your mapped equivalent) to keep gathering. In **F9 Options** you can turn each icon type on or off and change the icon size. |
| **Monster Health Bars** | Shows the names and health bars of large monsters in your current area, stacked at the bottom-left of the screen, with poison, paralysis, sleep and stun buildup, and a notification when you break a part. In **F9 Options** you can change the bar size, HP display and colour. |
| **Camera Unbound** | Move the camera freely with the right stick during quests; the village and Gathering Hall keep their usual camera. **F9 Options** cover sensitivity, inversion, smoothing and monster targeting (ZL/LT/L2 to face the target, ZR/RT/R2 to switch targets). |
| **Key Quest Indicator** | Adds a gold star beside key quest names in the Village and Gathering Hall, so you can see which quests you need to complete to progress. |
| **Freedom Unbound HD** | A texture pack that gives the game a visual upgrade with sharper environments, menus, fonts, HUD, hunter and equipment textures. It is a work in progress. Press **F10** during gameplay to switch between HD and original textures. |
| **Return Timer** | Shows how much time you have left before returning from a completed quest. The countdown sits at the top-centre of the screen and turns red for the last ten seconds. |
| **Equipment Wishlist** | Keep track of the materials you need for equipment. At the smithy, pin a weapon, upgrade or armour piece with ZR/RT/R2 and remove its pin with ZL/LT/L2. Press **F7** to open your wishlist, which shows how many of each material you have, need and are still missing. |
| **Adaptive Button Prompts** | Changes supported on-screen button prompts to match your keyboard bindings or connected controller, including Switch, PlayStation and Xbox button art and raised keyboard keycaps. |
| **Weapon Upgrade Tree** | Highlight a weapon at the smithy and press **F8** to open its upgrade chart, with every upgrade path, including branches you haven't unlocked yet. Select a card to see its stats and materials. Browsing never crafts anything or spends materials. |
| **Solo Guildhall Scaling** | Large monsters have **35% less HP** in ordinary Offline Gathering Hall quests, so the Hall is fairer when you hunt alone. Online Gathering Hall quests, Village quests and small monsters keep their normal HP. Turn it on or off between quests. |

Weapon Upgrade Tree and Solo Guildhall Scaling need Freedom Unbound **0.1.6** or newer; the other mods need **0.1.5** or newer.

## Install and update

Download the ZIP for your system from the [release page](https://github.com/Dudux42/FreedomUnbound/releases). Choose the playable package under **Assets**, rather than GitHub's automatic Source code download.

**Requirements (Windows):** Windows x64, a Vulkan-capable GPU and driver, an AVX-capable CPU, the Microsoft Visual C++ x64 runtime, and **A LEGALLY OBTAINED DUMP of Monster Hunter Freedom Unite — USA version (`ULUS10391`), in ISO format**. You must supply your own dump; game files are not included.

### Install

1. Download the ZIP ending in `windows-x64.zip` from **Assets** on the [release page](https://github.com/Dudux42/FreedomUnbound/releases). You can check it against the `.sha256` file published next to it.
2. Extract the complete ZIP into a writable folder. Avoid `Program Files`, so the `Saves` folder can be created next to the executable.
3. Keep all extracted files together and run **`FreedomUnbound.exe`**.
4. Follow first-run setup and select your supported USA ISO.
5. Adjust your settings, then choose **Play**. If you already have a hunter, you can use its **Load** button.

Do not run the game from inside the ZIP or copy only the launcher executable. `Start-Freedom-Unbound.cmd` is available as a fallback.

### Install on Linux (experimental)

**Requirements:** Linux x86-64, Vulkan graphics support, an AVX-capable CPU and your own legally obtained USA ISO (`ULUS10391`), as above.

1. Download the ZIP ending in `linux-x64.zip` from **Assets** on the [release page](https://github.com/Dudux42/FreedomUnbound/releases).
2. Extract the complete ZIP into a writable folder and keep all extracted files together.
3. Run `./start-freedom-unbound.sh` from that folder, then follow first-run setup and select your ISO.

Saves are kept in a `Saves` folder in that same folder.

### Saves and portable mode

- Saves are stored in a `Saves` folder next to `FreedomUnbound.exe`. If that folder is not writable (for example under `Program Files`), saves stay on `C:` and the **Saves** screen shows a notice.
- To keep settings, logs and mods next to the game as well, create an empty file named `portable.txt` next to `FreedomUnbound.exe`. They are then kept in a `data` folder there, while saves stay in `Saves`.
- **Copy `Saves` out before deleting or moving a game folder.**

### Update

**Already installed? You can update directly through the launcher.**

To update manually:

1. Close Freedom Unbound.
2. Extract the complete 0.1.8 ZIP into a new, empty folder. Don't extract it over the old version.
3. If your old folder has a `Saves` folder, copy it into the new folder next to `FreedomUnbound.exe`.
4. Run **`FreedomUnbound.exe`** from the new folder. On first start, saves kept on `C:` by earlier versions are copied into `Saves` automatically.
5. Once 0.1.8 runs and your hunters appear, you can delete the old folder.

Your settings and installed mods are kept in your user data folder (or in `data` in portable mode), so they carry over. Keep a separate copy of your save before updating.

## Settings

| Setting | Explanation |
| --- | --- |
| Resolution | Auto follows the window size. ×1–×6 increase internal resolution; higher values give a sharper image and require more GPU power. |
| Fullscreen / Window size | Choose fullscreen or a resizable window and set its starting size. |
| Aspect ratio | Original preserves the PSP picture's proportions. Stretch fills the window by stretching it. Fill fills widescreen, 16:10 and resized windows by showing a wider 3D view, instead of falling back to Original; with Fill, the width follows the window's shape. |
| Scaling filter | Sharp preserves hard pixel edges; Smooth softens the image when it is resized to the window. |
| Texture filter | Choose sharper or smoother sampling of the game's textures. |
| Vsync | Synchronizes presentation with your display to reduce tearing. |
| Frame rate | Gameplay runs at 30 FPS. Higher presentation rates use experimental interpolation; they do not make gameplay native 60 FPS. |
| Lower when behind | Automatically reduces the presentation rate if the chosen rate would slow the game, stepping from 60 to 45 to 30 FPS and back up on its own. |
| Game speed | Normal keeps the game at its intended speed. Unlimited lets it run faster where possible. |
| Fast loading | Allows faster processing during supported silent loading sections. |
| Performance | Shows FPS and performance information. F3 toggles the on-screen display. |
| Audio | Adjust overall volume or mute without losing your volume setting. |
| Button bindings | Remap supported keyboard, mouse and gamepad buttons under Controls. |
| Sticks and triggers | Adjust stick dead zones and the trigger activation point. Higher dead zones help prevent drift. |
| Camera | Configure right-stick behavior, supported camera options, speed, inversion and axis swapping. Some camera features require the matching mod. |
| Mouse | Enable mouse control and adjust sensitivity and inversion. |
| Confirm button | Choose the bottom or right face button for confirmation. |
| Name entry | Choose the on-screen keyboard or a preset name when the game requests one. |
| Touch controls | Adjust on-screen controls, size, opacity and camera speed when using a touch screen. |
| Language | Choose English, Brazilian Portuguese or automatic selection for the launcher and host menus. This does not translate the entire game. |
| Restore defaults | Reset the settings on the selected page. |

### Default keys

Default keyboard and mouse bindings (change them under **Controls**):

| Game action | Default |
| --- | --- |
| Move forward / left / back / right | W / A / S / D |
| △ (Triangle) | Mouse Left |
| ○ (Circle, confirm) | Mouse Right / F |
| × (Cross, back) | Space |
| □ (Square) | E |
| L | Q |
| R | Left Shift |
| START | Enter / Tab |
| SELECT | Backspace |
| D-pad up / left / down / right | Arrow keys |
| Camera up / left / down / right | I / J / K / L |
| Extra left trigger (mod action) | F6 |
| Extra right trigger (mod action) | F7, which also opens the Equipment Wishlist when that mod is on |

Freedom Unbound keys:

| Key | Action |
| --- | --- |
| Esc (or L3+R3 on a gamepad) | Open the in-game menu. Always reserved. |
| F3 | Toggle performance information. Always reserved. |
| F7 / RT | Equipment Wishlist (while that mod is on) |
| F8 | Weapon Upgrade Tree, at the smithy (while that mod is on) |
| F9 | Open the in-game mod manager. Always reserved. |
| F10 | Toggle an installed texture pack; does nothing and is free for your own bindings if none is installed. |
| F12 | Take a screenshot. Always reserved. |

Esc, F3, F9 and F12 can't be bound to game actions.

Default gamepad buttons (Xbox / PlayStation):

| Game action | Default |
| --- | --- |
| ○ (confirm) | B / Circle |
| × (back) | A / Cross |
| △ | Y / Triangle |
| □ | X / Square |
| L | LB / L1 (also LT / L2) |
| R | RB / R1 (also RT / R2) |
| START | Start / Options |
| SELECT | Back / View / Share |
| D-pad | D-pad, and the right stick by default |
| Analogue stick | Left stick |
| Camera | Right stick, when the modern camera is on |
| In-game menu (Esc) | L3 + R3 together |

- The **Confirm button** setting swaps ○ and ×, and the menus follow it.
- When a mod uses the extra keys, LT / L2 is Extra left and RT / R2 is Extra right.
- L3, R3 and Guide can't be rebound.
- F3, F9, F10 and F12 are keyboard only.

**Classic layout:** the default keyboard layout is WASD plus the mouse. To switch, open the in-game menu (Esc or L3+R3), go to **Controls** and choose **Use the classic keyboard layout**. It copies in the keys from earlier versions: move I J K L, △ S, ○ X, × Z, □ A, L Q, R W, START Enter, SELECT Right Shift or Backspace, and the D-pad on the arrow keys. There's no toggle back; to undo it, rebind the keys.

The launcher can open your screenshots folder.

Use **Saves** to manage backups, restore or import/export a compatible save. Keep a separate copy of your original PSP save and follow any restart prompts.

Optional **Cheats** include unlimited health/stamina, one-hit kills, maximum Zenny, item-box stack multiplication, free crafting for available recipes and L+R quest completion. Some cheats require a restart after disabling. Money, items, crafted equipment and saved progress are not undone when a cheat is turned off.

To report a problem, use **Report a bug** in the launcher and share the report through the server's bug-report channel. Include what happened and how to reproduce it. The report excludes your saves, save keys and game files.

## Project documentation

- [Freedom Unbound Mods](https://github.com/Dudux42/FreedomUnboundmods): my FU mods, downloads and player guides.
- [Mod downloads and indexes](MOD_CATALOG.md): catalog format, custom sources and verified downloads.
- [In-game mod manager](INGAME_MOD_MANAGER.md): supported live controls and restart requirements.
- [LAN multiplayer](LAN_MULTIPLAYER.md): hosting, joining and current test coverage.
- [Modding Freedom Unbound](MODDING.md): how to create compatible mod packages.
- [Release notes](RELEASE_NOTES.md) and [What's new](WHATSNEW.md): Alpha 0.1.8 changes.
- [Disclosures and legal disclaimer](DISCLAIMERS.md).

## Credits

- **Team Wyvern Works / DuduX42:** Freedom Unbound and its launcher.
- **PortableKit and PSPRecomp contributors:** the recompilation framework and runtime that make this project possible. See [PortableKit](https://github.com/TeamGDB/PortableKit).
- **Capcom:** the original Monster Hunter Freedom Unite and Monster Hunter series.
- **Third-party library contributors:** SDL, FFmpeg, Dear ImGui, Vulkan Loader, miniz, stb, tiny-AES and xxHash. Their license notices are included with the Windows package.
- **Our playtesters and community:** testing, bug reports and feedback.

Freedom Unbound is an unofficial fan project and is not affiliated with or endorsed by Capcom.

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
