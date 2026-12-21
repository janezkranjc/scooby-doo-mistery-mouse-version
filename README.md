# Scooby-Doo Mystery, native reimplementation

A reverse-engineered, native reimplementation of the engine of the Sega
Genesis game, built on SFML 3. It needs your own copy of the cartridge image:
all graphics, text and scripts are read from it at run time, and none of it
is stored in this repository.

## Build and run

You need three things: Git, CMake 3.24 or newer, and a C++20 compiler. The
build downloads everything else by itself (SFML 3 and the two sound cores),
so the first configure needs an internet connection and takes a few minutes.

### 1. Install the tools

**macOS**

```bash
xcode-select --install        # compiler and Git
brew install cmake            # from https://brew.sh
```

**Linux (Debian, Ubuntu, Mint)**

```bash
sudo apt install git cmake g++ libx11-dev libxrandr-dev libxcursor-dev libxi-dev \
  libudev-dev libgl1-mesa-dev libfreetype-dev libflac-dev libvorbis-dev libogg-dev
```

On Fedora the same libraries are `git cmake gcc-c++ libX11-devel
libXrandr-devel libXcursor-devel libXi-devel systemd-devel mesa-libGL-devel
freetype-devel flac-devel libvorbis-devel libogg-devel`. On Arch:
`git cmake gcc libx11 libxrandr libxcursor libxi systemd-libs mesa freetype2
flac libvorbis libogg`.

**Windows**

Install [Visual Studio 2022 Community](https://visualstudio.microsoft.com/)
with the "Desktop development with C++" workload (it includes CMake), and
[Git for Windows](https://git-scm.com/download/win). Run the commands below
in the "Developer PowerShell for VS 2022" from the Start menu.

### 2. Get the source and build

The same on every platform:

```bash
git clone --recursive https://github.com/janezkranjc/scooby-doo-mistery-mouse-version.git scooby
cd scooby
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

The program ends up at `build/scooby` (`build\scooby.exe` on Windows).

### 3. Add your ROM and play

You need your own dump of the USA release of the cartridge: a plain 2 MB
file, usually ending in `.md`, `.bin` or `.gen`. If it is in a zip, unzip it
first.

Put the file in the same folder as the program (`build/`) and start the
program. The file can have any name; the program recognises it by its
contents. A `rom` folder beside the program or in the source folder works
too. If no ROM is found, a message tells you which folder to put it in.

You can also name the file yourself:

```bash
./build/scooby "path/to/Scooby-Doo Mystery (USA).md"
```

On Windows that is `build\scooby.exe "C:\path\to\rom.md"`, or drag the ROM
file onto `scooby.exe`.

Options: `--crt off|scanlines|crt` picks the filter, `--panel wide|classic` picks the panel layout,
`--floor-fix on|off` turns the floor fix (F6) on or off,
`--fullscreen` starts in fullscreen, `--scale N` sets the window size, `--mute` turns sound off. The picture is always shown 4:3 and centred,
with black bars where the display is wider.

### Building for Windows on Linux

With MinGW-w64 installed (`sudo pacman -S mingw-w64-gcc` on Arch,
`sudo apt install g++-mingw-w64-x86-64-posix` on Debian and Ubuntu):

```bash
cmake -S . -B build-windows -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build-windows --parallel
```

`build-windows/scooby.exe` runs on Windows 10 and 11 without any DLLs beside it.

### If something goes wrong

| Message | Meaning |
|---|---|
| "ROM not found" | No usable ROM is in the program's folder. Put it there |
| "The file could not be opened" | The path you gave is wrong. Put it in quotes if it has spaces |
| "It is not a plain 2 MB cartridge image" | The file may still be zipped, or be an interleaved `.smd` dump |
| "It is not the USA release" | A different release or a modified ROM. Only the USA release works |
| CMake cannot find a package on Linux | One of the libraries in step 1 is missing |

Played on macOS (Apple Silicon, Clang) and checked on Ubuntu 24.04 (GCC 13).
Every push is built on Linux, macOS and Windows by GitHub Actions
(`.github/workflows/build.yml`), so the Windows build compiles and starts,
but nobody has played it on a real Windows machine yet; please report what
breaks.

## Controls

| Input | Action |
|---|---|
| Mouse move | Moves the pointer |
| Left click | Pick a verb, or use the chosen verb on an object. With no verb chosen, walk to the clicked spot |
| Right click | On a hotspot, run its suggested verb. Elsewhere, drop the chosen verb |
| In conversations | Point at a line and click it to say it |
| Mouse wheel | Turn the inventory's pages, like its arrows |
| Click the panel's arrow button, middle click, or D | Swap the verb panel and the inventory (in the original layout; side by side, D moves the pad's pointer between them) |
| Title menus | Point at an option and click it. On the password screen click letters and commands, click in the password to move the caret, right click to go back |
| Sound test | Mouse wheel picks the tune, left click plays, middle click stops. Click the line at the bottom, or right click, to leave. On the pad: arrows pick, B plays, C stops, A leaves |
| Arrow keys | Move the pointer, or walk Shaggy directly after Tab. They take over from the mouse until you move or click it |
| Tab | Switch the arrow keys between moving the pointer and walking. The choice is remembered |
| A / S / D, or Z / X / C | Pad buttons A / B / C |
| Enter | Start: confirm in menus, pause in game |
| Space | Pause and resume the game and its music, also during cutscenes |
| F5 | Save and load: opens the saved games dialog (see below) |
| F10 | Cheats: adds the game's hidden room select and object mover to the pause menu (Enter). With the object mover you can put any item in your inventory |
| F6 | Floor fix: Shaggy steps back onto the floor when an action leaves him outside it (see below), or off, as on the console. The choice is remembered |
| F7 | Panel layout: verbs and inventory side by side, the room at 3x and the panel at 2x, or the original sliding panel. The choice is remembered |
| F9 | CRT filter: off, scanlines, or a curved CRT screen. The choice is remembered |
| F8 | Picture shape: 4:3 as on a TV, square pixels (the shape the art was drawn in), or square pixels at whole multiples for perfectly even, sharp pixels. The choice is remembered |
| F11, F or Alt+Enter | Toggle fullscreen at the desktop resolution |
| Esc | Skip: ends the line being spoken, skips the intro screens |
| Cmd+Q (macOS), Alt+F4, or F5 then Quit | Quit |

## Saving and loading

Press F5 for the saved games dialog, laid out like the ones in the classic
point-and-click adventures: nine numbered slots on the left, and Save, Load,
Play and Quit on the right.

- **Save:** pick a slot, type a name, then OK or Enter.
- **Load:** pick a saved game, then OK or Enter, or double-click it.
- **Play** or Esc goes back to the game. **Quit** asks first.

You can save whenever you have control of the characters, not in the middle
of a cutscene or conversation; F5 does nothing then. On the title screens F5
opens the dialog for loading only. A saved game resumes exactly where it was
made, music included, and the original passwords still work as well.

In the original, some actions (looking at a picture on a wall, say) walk
Shaggy off the floor, and from there he cannot walk back. Here he steps back
onto the floor once the action is done, and a game saved while he was stuck
outside loads with him back on the floor. F6 turns this off and on.

Saved games are kept in `~/Library/Application Support/scooby/saves` on
macOS, `%APPDATA%\scooby\saves` on Windows and `~/.local/share/scooby/saves`
on Linux.

## Status

Working: boot screens, title menu, password screen, sound test, episode intro, rooms,
scrolling, the script interpreter, actors with depth scaling, walking, the
verb panel, inventory, speech and dialogue trees, mouse pointer, and sound.
Sound runs the cartridge's own driver program on a Z80 core with FM and PSG
chip models (`third_party/`, MIT and BSD licences). `--mute` turns it off.

See `docs/` for details.

## Layout

- `src/core` machine model: memory, the software video chip, frame hand-off.
- `src/game` the engine, ported routine by routine from the 68000 code.
- `tools` analysis scripts: Ghidra exports, disassembly viewers, and the
  reference-emulator harness used to check the port.
- `docs` notes on the engine and the script interpreter.
- `tests/vdptest.cpp` checks the video chip model against emulator captures.

## Licence

The code in this repository is under the MIT licence; see `LICENSE`.

That licence covers this code only. It grants no rights to the original
game, its graphics, text, music or program, or to any names and trademarks
connected with it, all of which belong to their owners. No part of the game
is included here, and you need your own legally obtained ROM to use the
program. This project is not affiliated with or endorsed by the game's
publishers or rights holders.

The CRT filter is based on Timothy Lottes' CRT shader, which he released
into the public domain.

The libraries built into the program keep their own licences: SFML (zlib),
ymfm (BSD-3-Clause) and the Z80 core (MIT). Their texts are in
`third_party/` and in the `licenses` folder of each download.
