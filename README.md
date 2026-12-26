<p align="center"><img src="docs/banner.png" alt="Guardian of the Globe" width="720"></p>

# Guardian of the Globe

Native PC recompilation tooling for **Ben 10: Protector of Earth** (PS2). You bring your own disc image; the app turns it into a program that runs natively on your PC. It has its own menu for building, playing and settings.

> Unofficial fan project. Not affiliated with, endorsed by or connected to the owners of Ben 10 or the game. **No game files, disc images or game code are included or ever uploaded.** You need your own legally obtained copy of the game.

## Status (v0.1.0)

| Version | Disc ID | Status |
|---|---|---|
| USA (NTSC) | SLUS_216.61 | works |
| EU (PAL) | SLES_549.51 | works (includes a fix for a startup race in the PS2 IOP emulation, see `docs/EU-region-fix.md`) |

The Graphics settings tab is not finished yet and is greyed out. Full screen and widescreen are not available from the menu yet.

## Quick start (Windows 10/11, 64-bit)

1. Download this repository as a ZIP from the green **Code** button and unzip it anywhere.
2. Start `Guardian of the Globe.exe`. The first build downloads the build tools (about 122 MB) from this project's GitHub releases. If Windows or your antivirus blocks the exe, double-click `Start.cmd` instead: it starts the same app.
3. Press **COMPILE GAME** and pick your `.iso` (USA or EU). The first build takes a while and needs a few GB of free disk space.
4. Press **PLAY**.

The app needs internet only to download the build tools the first time. It does not check for updates.

## Settings

- **General:** keep the menu open while playing, save folder, game files.
- **Sound:** volume and mute (also F3 / F4 / F6 in the game).
- **Controls:** keyboard, mouse and controller. Press a row, then press the key or button you want within about 5 seconds; with no input the row is left empty.
- Saves (memory card) are kept in the save folder, by default `Documents\Guardian of the Globe\Saves`.

In a level (European version): Start, Esc or F1 open the pause menu. F5 quick save, F8 quick load, F11 full screen.

## Legal and credit

- Built on [exoteric33/ps2-native-recomp](https://github.com/exoteric33/ps2-native-recomp) (MIT, with Samir Nuri). See `LICENSE` and `NOTICE.md`.
- This repository contains tooling, configs, patches and our own interface only. All artwork in the app is original and drawn in code.
- Ben 10 and related names belong to their respective owners.

## Version 1.0.1

- **Picture:** two looks, Native (the game's own picture, the default) and Enhanced (sharpening and smoother edges), and an inner resolution of 1x to 4x. 2x is a good balance on a mid-range card. 3x and 4x cost a lot of graphics power, and the look has no effect at 3x and above. Vulkan is now the default graphics backend.
- **RecompLauncher:** this release works with RecompLauncher (Easy Setup takes your disc, and Resolution, Picture look and Text and menus are in its settings). The first Play opens our menu, where you press COMPILE GAME to build your game on your own PC. Under RecompLauncher your saves and key settings live in the Saves folder next to the app. Without it they stay in Documents\Guardian of the Globe\Saves.
- **Build tools:** downloaded once from this project's GitHub releases.
- **Texture overrides (developer feature):** the runner can load replacement textures from a folder (PS2_TEX_OVERRIDES) and can record the game's textures (PS2_TEX_DUMP). Both are off by default, and no textures are included in this project.

Bring your own game: this project contains no game files. It is unofficial and not affiliated with the owners of Ben 10.

## Official source
Guardian of the Globe is an independent project by EliasM108, built on the MIT-licensed engine ps2-native-recomp (see NOTICE.md).
The only official downloads are the releases at https://github.com/EliasM108/guardian-of-the-globe . Copies from anywhere else
are unofficial and may be modified or unsafe. Our original files are under LICENSE-GOTG.md. No game files are included.
