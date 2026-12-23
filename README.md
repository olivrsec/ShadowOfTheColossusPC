# Shadow of the Colossus PC

![Wander striking Valus in a looping pixel-art animation](docs/shadow-of-the-colossus-banner.gif)

Play the PS2 version of Shadow of the Colossus on your PC or Android phone. The launcher reads
your own disc and compiles the game on your computer. You do not need an
emulator or a BIOS.

This is a fork of [GenissonEmilio's port](https://github.com/GenissonEmilio/ShadowOfTheColossusPC),
maintained by olivrsec. It adds a mouse camera, autosave, and more control over
the game while you play.

**[Download the latest release](https://github.com/olivrsec/ShadowOfTheColossusPC/releases/latest)**

| System | State |
| --- | --- |
| Linux | Tested. This is the version I play. |
| Windows | **Untested.** It passes the automatic checks, but nobody has played it yet. |
| Android | **Untested.** It passes the automatic checks, but nobody has played it yet. |

If you try the Windows or Android version, please
[tell me how it went](https://github.com/olivrsec/ShadowOfTheColossusPC/issues).

## What this fork adds

**Mouse camera.** Your mouse turns the camera, and the view stays where you
leave it. In the original port the camera swung back when your hand stopped.
Press **R** to put the camera behind Wander.

**Autosave.** The game saves after 5 minutes of play and when you close it. It
keeps the last two saves in **F1 → States**. You can change the interval or turn
autosave off in **F1 → System**.

**Controls tab.** Press **F1** and open **Controls** to change mouse sensitivity,
invert an axis, or turn the mouse camera off. You see the result as soon as you
close the menu.

![The Controls tab in the F1 menu](docs/f1-controls.png)

**Your keys in the tutorials.** Tutorial messages, menus, and the map show your own
keyboard and mouse keys. Change the icons in **F1 → Controls → Button icons**.

**Cheats tab.** Press **F1** and open **Cheats** for infinite health, infinite
stamina, and teleports to any colossus or save shrine. The game autosaves before
a teleport. After you use a cheat, achievements you earn in that session are
marked as assisted.

**Sharp distance.** The PS2 fades far scenery into a small, blurry picture. This
fork draws it at your resolution. Turn it off in **F1 → Renderer**.

![Distant cliffs before and after Sharp distance](docs/sharp-distance.png)

**Field of view.** Show more around Wander in **F1 → Video → Field of view**, up to
30 degrees wider. Cutscenes keep their framing. A wider view can run slower in some
fights.

**Grab toggle.** Press the grab button once to hold on, and press it again to let
go. It works on the mouse and on a controller. Turn it on in
**F1 → Controls → Grab**.

**Pause.** The game stops when you switch to another window and while you use the
F1 tabs for video, sound, controls, and system. It keeps running on the graphics
tabs so you can see each change.

**Sharper picture.** New installs start in widescreen at twice the PS2
resolution. Pick **Original** in **F1 → Quality** if you want the PS2 look.

**Fixes**

- You keep your settings if the game crashes or your disk fills up during a save.
- The launcher deletes old versions and old builds. It keeps one of each in case
  you need to go back.
- Save messages follow the language of the menu.

The mouse camera, autosave, cheats, tutorial keys, field of view, and widescreen need
the USA disc.

## What you need

- Your own disc image: **SCUS-97472** (USA) or **SCES-53326** (Europe), as
  `.iso`, `.7z`, `.zip`, or `.rar`
- 64-bit Linux with glibc 2.39 or newer (Ubuntu 24.04, Fedora 40), or 64-bit
  Windows 10 version 1903 or newer
- A CPU with SSE4.1 and a GPU with OpenGL 3.3
- 8 GB of RAM and 15 GB of free disk space

On a phone: Android 9 or newer, a 64-bit ARM processor, OpenGL ES 3.0, and the USA
disc as `.iso`.

An Intel Core i5-13420H with its integrated graphics runs the opening areas at
about 60 FPS at twice the PS2 resolution.

## Install

1. Download the file for your system from
   [Releases](https://github.com/olivrsec/ShadowOfTheColossusPC/releases/latest).
2. Open the launcher:
   - **Linux:** make the `.AppImage` executable and open it, or extract the
     `.tar.gz` and open `ShadowOfTheColossusPC`.
   - **Windows:** extract the whole `.zip` and open `ShadowOfTheColossusPC.exe`.
   - **Android:** install the `.apk` and follow the
     [Android guide](PS2Recomp/android/README.md).
3. Choose your disc image.
4. Wait for the first build. It takes about 8 minutes on the i5 above. Later
   launches start the game without building it again.
5. Press **Play**.

If the AppImage does not open, run it with `--appimage-extract-and-run`.

The PC launcher checks this repository for new versions. The `.tar.gz` can update
itself. With the AppImage, the launcher opens the download page for you.

## Controls

| Key | Action |
| --- | --- |
| W A S D | Move |
| Mouse | Turn the camera, aim the bow |
| Space | Jump, mount Agro |
| Left click | Attack |
| Right click | Grab |
| Middle click | Use the selected item, raise the sword's light |
| C | Call Agro, speed up while riding |
| Q / E or mouse wheel | Change weapon |
| F | Look at the target |
| R | Put the camera behind Wander |
| Left Shift | Crouch |
| I / Esc | Map / pause |
| Enter / Backspace | Confirm / go back in menus |
| F1 | Settings |
| F3 | Quit, with a confirmation |
| F5 / F8 | Quick save / quick load |
| F11 | Full screen |

Change the keys in the launcher under **Controls → Customize keyboard and
mouse…**. New keys apply the next time you start the game.

Xbox, PlayStation, Nintendo, and generic controllers work over USB and
Bluetooth. If the launcher does not know yours, map it in
**Controls → Configure my controller…**. During play, **Select + Start** opens
the settings and **L3 + R3** asks if you want to quit.

## Saves

Save at the shrines, as on the PS2. The memory card is your permanent progress.
In the launcher, **My saves** exports the card or imports one from PCSX2
(`.ps2`, 8 MB).

Quick saves and autosaves store the exact moment you were in. They work after an
update if you keep the same disc edition. Loading one does not change your
memory card.

You find both in `~/.local/share/ShadowOfTheColossusPC/player`. The `.tar.gz`
version uses the `data/player` folder next to the launcher.

## More features

- **Graphics:** resolutions from half to 8 times the PS2, FSR 1 upscaling, frame
  generation, and your own GLSL filters. [Graphics guide (Portuguese)](docs/SHADERS.md)
- **Texture mods:** use PNG and DDS packs, including PCSX2 packs, with the USA
  disc. [Texture guide](docs/TEXTURE-MODS.md)
- **Two players:** fight the colossi together on the same network. This mode is
  experimental and needs the USA disc on both sides. [Multiplayer guide (Portuguese)](docs/MULTIPLAYER.md)
- **Cheats:** the launcher can start the game with infinite health or stamina already
  on. [Cheats guide (Portuguese)](docs/ASSISTS.md)
- **Languages:** you can use the launcher in English, Portuguese, Spanish, or Japanese.
  The USA game has a Brazilian Portuguese translation, and the European disc has
  English, French, German, Italian, and Spanish. [European edition](docs/PAL-SUPPORT.md)

## Known limits

- I beat the first three colossi on this fork: Valus, Quadratus, and Gaius. Eight
  more fights start correctly but have not been finished: Phaedra, Barba, Hydrus,
  Basaran, Dirge, Celosia, Pelagia, and Cenobia. The other five have not been
  started. GenissonEmilio beat Hydrus and Basaran on the original port.
- Some fog, shadow, and lighting effects differ from the PS2.
- If the game stutters with VSync on, turn it off in **F1 → Video**.
- The Cheats tab is not in the Android app.

Found a bug? [Open an issue](https://github.com/olivrsec/ShadowOfTheColossusPC/issues)
and attach `last-game.log`. It is in `~/.local/share/ShadowOfTheColossusPC`, or in
the `data` folder of the `.tar.gz` version.

## Build it yourself

You need Docker and Python 3.

```sh
python3 -m unittest discover -s tests/linux -v
tools/linux/build.sh
```

The script writes the package to `dist/`. It does not need a disc, and it stops if
it finds game files in the package. For the AppImage, install `squashfs-tools` and
run `python3 tools/desktop/release/appimage.py`.

## Credits

- **[GenissonEmilio](https://github.com/GenissonEmilio/ShadowOfTheColossusPC)**
  created the port this fork comes from, including the launcher.
- **[HenryKun55](https://github.com/HenryKun55/celosia)** and contributors made
  Celosia, the native code and decompilation under the port.
- **[ran-j](https://github.com/ran-j/PS2Recomp)** and contributors made PS2Recomp,
  which turns the PS2 code into C++.
- **Gledson999** and **Mumm-Ra / STR Brasil** made the
  [Brazilian Portuguese translation](https://www.retro-jogos.com/ps2-shadow-of-the-colossus/),
  included with their permission.
- GenissonEmilio adapted the launcher from ForbiddenMemoriesPC and
  CrashBandicootPC, and used
  [Tenkaichi3Decomp](https://github.com/stufno102/Tenkaichi3Decomp) as a
  reference for reading PS2 discs.

The project uses the [GPL-3.0 license](LICENSE). The launcher uses the
[MIT license](tools/desktop/LICENSE).

Shadow of the Colossus belongs to Sony and Team Ico. This project is unofficial
and does not include game files.
