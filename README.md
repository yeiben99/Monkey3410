# Monkey3410

**Munkiki’s Castles for Windows x64** · A native recompilation of the Nokia 3410 puzzle game by IOMO. Windows port by [yeiben99](https://github.com/yeiben99).

**[Download Monkey3410 1.0.0](https://github.com/yeiben99/Monkey3410/releases/download/v1.0.0/Monkey3410-Windows-x64.zip)** · [Release notes and checksum](https://github.com/yeiben99/Monkey3410/releases/tag/v1.0.0) · [Guía en español](launcher/Leeme.txt) · [Historia y fuentes](launcher/Historia.md)

![Monkey3410 launcher with the original title and the Play button](docs/launcher.png)

## First launch

1. Extract the ZIP and open **Monkey3410.exe** on Windows 10 or 11 x64 with .NET Framework 4.8.
2. Drag your own **Munkiki’s Castles 1.06, pack N** JAR onto the launcher. Choose **Build and play**. The first run works offline without Java or a compiler.
3. Choose **Play** on your next visit. If the engine changes, select your original JAR again. Your saves and settings carry over.

The JAR is 32,884 bytes. Its filename can change. Other versions and repacked archives will be rejected. Check your file with `Get-FileHash .\Munkiki.jar` in PowerShell.

```text
SHA-256  43c4c2cbe12381d7d7abe19bb4c7d80411128f8f81c0cea1ab407eb4580c326a
```

The launcher adds eight resources from your JAR to a native x64 engine in a temporary file. It checks each resource before installing the game in `%LOCALAPPDATA%\MunkikiRecomp`. The original game archive and a playable installation are excluded from the download.

## Controls

The launcher and game start in English. The language selector in the launcher is
independent from F6. The original title screen lasts 2.5 seconds or until a game key
is pressed, with all PC overlays hidden. F12 switches between enhanced and LCD menus.

Select **Options** in the main menu or the pause menu. Use the D-pad or left stick
to select a category, A to enter and B to go up one level. Left and right change a value.
LB and RB change categories. Options > Progress > Level select opens a grid of 30 castles.
The optional keyboard shortcuts below duplicate menu actions.

| PC key | Xbox controller | Phone key | In game |
|---|---|---|---|
| Arrows | D-pad, left stick | 2 4 6 8 | Walk / turn |
| Enter, Space | A | 5 | Action (push, lift) / select |
| Z | X | 0 | Hit a block |
| C or numpad / | Y | # | Look around (toggle) |
| P or numpad * | Start | * | Pause menu |
| Esc, Backspace | B | right softkey | Back / menu |
| 0–9, numpad | | 0–9 | Same as phone |
| Tab | R3 | | Open Options |
| N | | | Cycle through phone frames |
| H | | | Game history |
| F1 | | | Show / hide contextual gameplay hints |
| F11 | View | | Fullscreen |
| F2 | LB | | Scaling: whole pixels / LCD dot grid / fit window (smoothed) |
| F3 | RB | | High resolution (smooth 3D in real greys, smooth text) ↔ original 96x65 1-bit |
| F4 | | | 3D colours: Original LCD / Colour / Sunset / Night (blocks, floor, sky and items) |
| F5 | | | Toggle item radar. Options > Item radar controls orientation and wall visibility. |
| F6 | | | Language: Auto (Windows) / English / Magyar / Polski / Română (the game's own) / Español, French, German, Italian (Custom: this port's translations) |
| F7 | | | Select level: castles 1–30, starts a new game there (26–30 are the secret castles) |
| F8 | | | Controls: shows the controller layout if one is connected, otherwise the keyboard |
| F9 | | | Default graphics, as on the phone: 96x65 1-bit, whole pixels, LCD colours, frame off |
| F10 | | | Reset progress (asks first): factory reset, deletes the saved game, high scores, unlocked levels, secret castles and all settings, then closes the game (open it again to start fresh) |
| F12 | | | Enhanced menus / original LCD menus |

The controller (XInput: Xbox One/Series/360 and compatibles) works while the game window is focused and can be
plugged in at any time.

Progress is shared with the legacy game in %APPDATA%\MunkikisCastles. F10 resets that
shared progress. The recomp reads the old display options on first use and saves its own
preferences in recomp.properties. It leaves display.properties untouched.

Items: musical notes complete a castle; a Secret Key unlocks the next secret castle (26–30); a Shortcut skips
to the end of the current group of five castles.

## History and Nokia frame

The ZIP includes [historical sources and tests](launcher/History.md), [Historia y fuentes](launcher/Historia.md) and the [guía en español](launcher/Leeme.txt).

Press **H** or choose **Options → Game history**. Move through the index with the D-pad or arrows. **A / Enter** opens a page, **B / Esc** returns to the index and **Y / C** switches language. Articles 11 and 12 cover reports of the game failing to open on the 3410 and the separate castle 15 issue. For a local comparison, run `python test/compare_maps.py` and `python test/check_castle15.py` from the project root with the three local versions arranged as described below. The Windows route is part of `python test/pad.py` after building the engine.
The game reads bilingual text from native/src/history.h. Both views use the 800 × 1200 photo of the Nokia 3410 from the [Mobile Phone Museum](https://www.mobilephonemuseum.com/phone-detail/nokia-3410) in native/res/nokia3410.png. The renderer in native/src/phone.inl adds a graphite trim inside the photographed glass and centres the live LCD within it. [Museum licensing enquiries](https://www.mobilephonemuseum.com/contact). Use Tab or R3 for the options menu in either style.

## Build and verification

From the repository root, run the following in PowerShell with Visual Studio Build Tools (MSVC x64 and Roslyn C#), the Windows SDK and .NET Framework 4.8 installed. Packaging never reads a JAR.

    .\launcher\make.ps1

The optional checks below expect your original JAR at `..\Munkiki.jar`, one directory above the checkout. The interface smoke test
uses Python 3 on Windows and a temporary profile. Java equivalence needs JDK 17+.

    .\launcher\make.ps1 -Test
    python test\launcher_ui.py
    python test\pad.py
    javac --release 17 -encoding UTF-8 -d qa\test (Get-ChildItem -Recurse src,test -Filter *.java).FullName
    Copy-Item ..\Munkiki.jar qa\test\game.jar
    java "-Dexe=qa\MunkikiRecomp\Munkiki's Castles.exe" -cp qa\test Equivalence qa\sync

- native\src\game.cpp contains the translated game logic. The original timer, input
  and title are preserved. platform.cpp draws the PC menus at window resolution.
- native\build.cmd builds the data-free engine in native\build. The native resources
  include the existing icon, font atlas and custom translations. To regenerate them
  after changing native\lang, run the command in native\tools\Assets.java.
- launcher\Cover.cs colours title.lcd at runtime. Its 784 bytes start at offset 3311 in the original d entry.
  The title graphic is separate from the playable resources. Use .\launcher\make.ps1 -LauncherOnly
  to keep the current native engine for an interface-only update.
- launcher\Builder.cs verifies and installs the game. Launcher.cs hosts the Windows UI.
- `src` contains the reference Java platform. `test/Record.java` steps the original MIDlet with its timer blocked. The equivalence test compares the LCD before desktop overlays. The optional `test/compare_native.py` needs a previous native build named `Munkiki's Castles.exe` in the project root.
- `test/compare_maps.py` and `test/check_castle15.py` use a local collection. Each version has its own folder two levels above the checkout, for example `../../Munkiki v1.03 (packn)/Munkiki.jar`. Use the same naming scheme for 1.06 and 1.00. The Java route uses 1.03 and 1.06. Map comparison also uses 1.00.

## Credits

Monkey3410 is an unofficial Windows project by **yeiben99**. IOMO developed the original game for Nokia. The launcher recolours the original title screen and the icon uses its artwork. The 3410 photograph is from the Mobile Phone Museum. See [History.md](launcher/History.md) for development and preservation credits, including the original phone dumps.
