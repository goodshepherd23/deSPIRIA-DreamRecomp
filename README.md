# deSPIRIA (Dreamcast) on dream-recomp

Play Atlus's **deSPIRIA** (Sega Dreamcast, 2000) as a native Windows program, in English, using
[dream-recomp](https://github.com/phobos665/dream-recomp) by phobos665, an experimental Dreamcast
static recompiler, and the
[deSPIRIA Translation Initiative](https://github.com/deSPIRIA-Translation-Iniative/despiria-patcher-releases)'s
English fan translation.

dream-recomp translates the game's SH-4 program into C++ ahead of time and compiles it; the
graphics and sound hardware are emulated, and the console BIOS is replaced, so **no BIOS is
needed**. This kit adds the fixes deSPIRIA needs, its tuned configuration, and a launcher.

> **You need your own game.** This kit contains no game data, no translation files and no
> dream-recomp build. On first launch it downloads dream-recomp's public source and a portable
> compiler, and builds deSPIRIA on your PC from your own disc. The compiled game stays on your PC.

## Media

New to deSPIRIA? Marsh's video **The deSPIRIA Experience** is a good place to start.

[![The deSPIRIA Experience, a video by Marsh](https://i.ytimg.com/vi/de-8Vz5Ng0A/hqdefault.jpg)](https://www.youtube.com/watch?v=de-8Vz5Ng0A)

## What works

- The title screen and menus, the developer logo and the opening movies with sound, and **New
  Game into the opening story**. Tested by the kit author through the opening with the Chapter 1
  preview patch; not a playthrough.
- **English translation v1.0** (v0.1.8): setup accepts all four builds (Original or Swift,
  with or without VMU party status). Each 1.0 program keeps every address this kit's configuration
  names, and the **Swift** build is confirmed working: it builds with the unchanged configuration
  and boots to the English title screen. The other three builds have no reports yet.
- **Full Game Beta 2** (v0.1.3): the **Swift + VMU party status** build is confirmed
  working. It builds with the same configuration as Beta 1. Setup also accepts the other three
  builds (Original, and either pacing without VMU party status), but no one has reported on them
  yet.
- **Full Game Beta 1** (v0.1.2): the **Swift** build is confirmed working. Setup also accepts the
  Original and VMU party status builds, but no one has reported on them yet.
- **Full speed** on a 15 W Intel i7-1355U laptop with integrated graphics.
- **No more random crashes** (new in v0.1.10): the game could crash after a few minutes, or freeze,
  with `0x00000018` in `game.log`. See
  [what this kit changes](#what-this-kit-changes-in-dream-recomp).
- **Smoother movies and transitions** (v0.1.9): the game needs about half the CPU time
  it did, disc reads no longer hold up the game on a hard disk, and vsync no longer adds
  hitches. Movies were where slower PCs stuttered. See
  [what this kit changes](#what-this-kit-changes-in-dream-recomp).
- **Clean sound from the start** (v0.1.4): sound no longer glitches while the game is loading. A
  25-second test from boot on Beta 2 had no dropouts; see
  [what this kit changes](#what-this-kit-changes-in-dream-recomp).
- **Saves** go to a memory card file, `saves\vmu-a1.bin` in your
  [data folder](#where-your-files-live), outside the app folder.
- Keyboard and SDL-compatible controllers.

## What you need

- Windows 10 or 11, 64-bit, with a Vulkan-capable GPU (any recent Intel, AMD or NVIDIA).
- **deSPIRIA (Japan), T14402M**, dumped from your own disc as a **GDI** image (`.gdi` plus its
  track files).
- **The English patch applied to it** (see below), and the `.gdi` the patcher writes.
- About **3 GB** of free space and an internet connection for the first launch.

## The English patch

**The full English translation is out.** The deSPIRIA Translation Initiative released
[**deSPIRIA English Translation v1.0**](https://github.com/deSPIRIA-Translation-Iniative/despiria-patcher-releases/releases/tag/v1.0.0)
(v1.0.0, 2026-12-15), the finished translation after the Full Game betas. Download
`deSPIRIA-English-Translation-Setup.zip` from that page, extract it and run
`deSPIRIA-English-Translation-Setup.exe` on your own disc dump. It takes a GDI or CHD image and
writes an English-patched `despiria.gdi`; choose that file when this kit's setup asks for your
disc. Kit v0.1.8 and later accept it.

- **The whole story is in English**, start to finish, along with menus, MIND and item names,
  battle text, maps, signposts and the translated graphics.
- **Pacing:** *Original* (retail enemy health, encounter rate and rewards) or *Swift* (shorter
  regular battles, fewer random encounters, quicker MIND visuals, rewards rebalanced to keep
  progression and income). The kit accepts either.
- **VMU party status** is an optional extra, off by default. The team describes it as tested on
  real hardware and meant for real hardware, and says to leave it off on an emulator, where you
  won't see it. The same goes for this kit: dream-recomp accepts the game's VMU screen updates
  but does not show them. The kit still accepts discs patched with it.
- The setup also includes a save editor.

The release zip's SHA-256 is
`941bd7cdd9059e400e5c588eb284dc6e2b147ac4bc7827e4644312938ff4a266` (the release also lists it in
`SHA256SUMS.txt`); the setup program is unsigned, so some antivirus engines flag it. Before you
re-patch or switch, **back up your memory card** (`saves\vmu-a1.bin` in your
[data folder](#where-your-files-live)).

### Still on a beta or the Chapter 1 preview?

Re-patch your disc with v1.0, then run `deSPIRIA.exe --setup` and choose the new `.gdi`; the game
is rebuilt for it. The kit still accepts discs patched with Full Game Beta 2 or Beta 1 (all four
builds of each), so nothing breaks if you wait.

It also still accepts discs patched with the earlier Chapter 1 preview (any of its Original, Brisk
or Swift settings), but that preview translates only Chapter 1's story. Re-patching with v1.0 is
the way to read the rest.

Switching discs: patch the new disc, then run `deSPIRIA.exe --setup` and choose it. The game is
rebuilt for the new disc's program automatically.

## Install

**RecompLauncher:** find **deSPIRIA reBIRTH** in the catalog, install it and press Play. Updates
come through the launcher too.

**Quiver Launcher:** add deSPIRIA from the catalog and press Play.

**By hand:** extract the release zip anywhere and run `deSPIRIA.exe`.

On first launch a setup window opens:

1. It asks for your English-patched `.gdi` and checks it is deSPIRIA with the English patch
   (v1.0, or the earlier Full Game Beta 2, Beta 1 or Chapter 1 preview).
2. It downloads the build tools into `tools\` in the data folder: a portable clang (llvm-mingw),
   CMake, Ninja, Python, SDL3 and the Vulkan headers, about 1 GB unpacked. Every download is
   pinned and checked.
3. It downloads dream-recomp at a fixed commit (`51a148c`), adds this kit's fixes and the
   deSPIRIA configuration, translates your disc's program and compiles it. That takes about 5 to
   15 minutes.
4. The game starts. Later launches start straight away.

To choose a different disc, run `deSPIRIA.exe --setup`. To rebuild, run `deSPIRIA.exe --rebuild`.

## Controls

| Dreamcast | Keyboard |
| --- | --- |
| D-pad | Arrow keys |
| A / B / X / Y | Z / X / A / S |
| Start | Enter |
| L / R triggers | Q / W |

**F1** (or a controller's select button) opens the screen for changing the bindings. **F10**
shows the frame rate, **F12** saves a screenshot, **Esc** quits.

The game draws at the Dreamcast's 640x480 and is scaled to the window, which keeps it at full
speed on integrated graphics. On a faster GPU, `deSPIRIA.exe --scale 2` (up to 4) draws at a
higher resolution.

## Where your files live

`%LOCALAPPDATA%\deSPIRIA-DreamRecomp`:

| | |
| --- | --- |
| `saves\vmu-a1.bin` | your memory card |
| `game\` | the built game and the path to your disc |
| `tools\`, `build\` | build tools and the build; safe to delete (setup fetches them again) |
| `setup.log`, `game\game.log`, `launcher.log` | logs |

A file named `portable.txt` beside `deSPIRIA.exe` keeps all of this in the app folder instead.

## Antivirus warnings

`deSPIRIA.exe` is a small, unsigned launcher, and some antivirus engines flag programs that do what
it does:

- It runs `kit\setup.ps1` in PowerShell for setup, in a console window you can see.
- It starts the game, `game\despiria_en_boot.exe`, which setup built on your PC, and puts it on the
  CPU's fastest cores at above-normal priority.

From v0.1.12, releases are built by GitHub Actions from this repository's source
(`.github/workflows/release.yml`). To check that your download is one of those builds:

`gh attestation verify deSPIRIA-DreamRecomp-v0.1.12-windows-x64.zip --repo goodshepherd23/deSPIRIA-DreamRecomp`

## What this kit changes in dream-recomp

All fixes are in `kit\overlay`, applied over dream-recomp `51a148c`:

- **Sound**: 32-bit stores to the sound chip's registers now count as 16-bit stores, as the
  hardware does. deSPIRIA's sound driver keys notes on with 32-bit stores and was silent.
- **Movies**: stride textures keep their size for texture coordinates and take only their row
  spacing from `TEXT_CONTROL`, and textures the game rewrites in place are re-read each frame.
  Movies were smeared and froze.
- **Smooth pacing** (v0.1.1): the frame pacing kept its state in a variable that had gone out
  of scope, so its target wandered, and when it fell behind it sprinted to catch up, playing
  ahead and throwing sound away. It now owns its state and forgives a hitch instead of sprinting.
- **No crackles** (v0.1.1): instead of dropping sound when the sound card's clock and the PC's
  drift apart, playback speed is nudged by at most half a percent to keep the queue steady.
- **Clean sound at start** (v0.1.4): the sound device used to start playing on an empty queue,
  and the gentle speed nudge above took about 19 seconds to build up its cushion, so a slow frame
  while the game was still loading made it crackle. It now waits until the queue holds its cushion
  (under a tenth of a second) before playing, and if it ever runs dry it pauses to refill: one
  short gap instead of a run of crackles.
- **Letterbox bars** (v0.1.1): in a wide window the right-hand bar showed the picture's last
  column smeared across it; the bars are now black.
- **Smooth movies and transitions** (v0.1.9): three causes of stutter, each measured.
  - Every guest memory access went through a virtual call and the full address decoder, which
    took over half of the CPU time during movies. Main RAM is now read and written inline. Movies
    cost 2.3 times less CPU time and other scenes 1.7 times less, and a 120-second run ends with
    every byte of RAM and video memory identical to before.
  - The disc image was read one sector at a time on the game's own thread. On a hard disk with a
    cold cache, single reads held the game for 0.2 to 0.8 seconds, including in the middle of
    movies. A background thread now reads ahead in 294 KB chunks.
  - The window presents in mailbox mode (tear-free, like vsync) where the driver offers it. Under
    vsync, each frame's drawing queued behind the previous frame's present and waited for the
    monitor's refresh, so the monitor's clock and the game's beat against each other and caused
    regular hitches. `--present-mode vsync` brings vsync back.
  - In one 125-second windowed test, frames over the 16.7 ms budget fell from 1,568 to 53.
- **Random crashes and freezes** (v0.1.10): the game runs several threads and switches between them
  on a timer. When a paused function was resumed at the moment the timer fired, the translated code
  saved the start of the function as the place to continue from, not the place it had reached. The
  function later ran again from the top on a half-used stack, and the game jumped to a junk address
  or a thread died. The right address is saved now (`translator\src\emit\emit.cpp`).
- **Measuring** (v0.1.9): `DREAM_FRAME_LOG=file.txt` writes one line per frame with the time it
  took and where that time went. `DREAM_NO_FAST_RAM=1` turns the inline RAM path off, for
  comparison. `DREAM_GPU=text` draws on the graphics card whose name contains the text.
- **Windows builds** copy the DLLs a program needs next to it.
- **Shaders**: precompiled shader headers are used when `glslc` is not installed, so no Vulkan
  SDK is needed.

The deSPIRIA configuration (`kit\game\despiria_en.toml.in`) leaves one function to
dream-recomp's interpreter: the thread library's context switch, whose translation starves the
movie player. That is a workaround for a translator defect, documented in the file. Two more
functions were held back for crashes that v0.1.7 could no longer reproduce; translating them is
worth 20-34% of the host time a run costs, so they are translated now.

## Credits and license

- [dream-recomp](https://github.com/phobos665/dream-recomp) by phobos665, GPL-2.0.
- The English translation is the
  [deSPIRIA Translation Initiative](https://github.com/deSPIRIA-Translation-Iniative/despiria-patcher-releases)'s
  work: translation by rio de popomocco; programming by DinoJesus (John) and Swamp Izzo Stan 2025;
  testing, feedback and QA by Swamp Izzo Stan 2025 and Hazric. This kit contains none of it and
  only checks that it is applied.
- deSPIRIA is © Atlus 2000. This project is not affiliated with Atlus or Sega.

This kit is GPL-2.0 (see LICENSE), like dream-recomp, whose files it contains in modified form.

Development disclosure: this kit was put together with the help of an AI coding assistant.
