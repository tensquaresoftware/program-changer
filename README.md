# Program Changer

Version: 1.0.0  
Manufacturer: Ten Square Software  
Formats: AU VST3 Standalone  
Changelog: [CHANGELOG.md](CHANGELOG.md)  
License: [MIT](LICENSE)

## First clone

A stranger should be able to configure this tree without the maintainer disk.

1. Install the prerequisites for your OS (below).
2. Install JUCE 9.0.7. Set `JUCE_DIR` if that SDK is not in a standard location (`/Applications/JUCE`, `C:/Program Files/JUCE`, `/usr/local/JUCE`).
3. Configure and build with a public preset from `CMakePresets.json`.
4. Run CTest.
5. Run the quality gate: `bash Scripts/quality/run_quality_gate.sh`.

`CMakeUserPresets.json` stays local and is not in Git. Copies to system folders or a central artefacts directory are **opt-in and OFF by default**. Enable them only in a local user preset (`USER_COPY_TO_SYSTEM_FOLDERS`, `USER_COPY_TO_ARTEFACTS_DIR`, and `ARTEFACTS_DIR` when artefact copies are ON).

Apple Silicon Debug example:

```bash
export JUCE_DIR=/path/to/JUCE
cmake --preset macos-debug-arm64 && cmake --build --preset macos-debug-arm64
ctest --test-dir Builds/macOS/ARM/Debug --output-on-failure
bash Scripts/quality/run_quality_gate.sh
```

Install gate dependencies once: `python3 -m pip install -r Scripts/quality/requirements.txt`.

## Build Instructions

### Prerequisites

#### Windows

- Windows 10 or later
- **Cursor** or **VS Code** with **CMake Tools** (and C/C++ debugging if you use **F5**)
- **CMake 4.2+** (required for the default `windows-debug` / `windows-release` presets targeting **Visual Studio 2026**)
- **Visual Studio 2026** with **Desktop development with C++** workload (default presets)
- **Legacy:** if you only have **Visual Studio 2022**, use CMake 3.22+ and select `windows-debug-vs2022` / `windows-release-vs2022` in CMake Tools
- JUCE 9.0.7 installed at `C:\Program Files\JUCE` (or set `JUCE_DIR` if elsewhere)

#### macOS

- macOS 13 or later (tested on recent releases)
- **Cursor** or **VS Code** with **CMake Tools** (and C/C++ debugging if you use **F5**)
- CMake 3.22+
- Ninja build system
- JUCE 9.0.7 installed at `/Applications/JUCE` (or set `JUCE_DIR` if elsewhere)

#### Linux

- Linux (e.g. Ubuntu 22.04; other distros: install equivalent packages)
- **Cursor** or **VS Code** with **CMake Tools** (and C/C++ debugging if you use **F5**)
- CMake 3.22+
- Ninja and a GDB-capable toolchain (example: `sudo apt install ninja-build build-essential gdb`)
- JUCE 9.0.7 installed at `/usr/local/JUCE` (or set `JUCE_DIR` if elsewhere)

### Environment Setup

JUCE is auto-detected at standard locations (`C:/Program Files/JUCE` on Windows, `/Applications/JUCE` on macOS, `/usr/local/JUCE` on Linux). If installed elsewhere, set `JUCE_DIR`:

**Windows:**

```powershell
# System environment variable: JUCE_DIR = C:\path\to\JUCE
```

**macOS:**

```bash
export JUCE_DIR=/path/to/JUCE
```

**Linux:**

```bash
export JUCE_DIR=/path/to/JUCE
```

### Build

**Important:** Build directories are separated by platform and architecture (`Builds/Windows`, `Builds/macOS/ARM`, `Builds/macOS/Intel`, `Builds/macOS/Universal`, `Builds/Linux`) to avoid mixing files when switching between configurations.

After building, plugins stay in the CMake build tree unless you opt in to copies (see **Build Artefact Copy Configuration**).

#### macOS (Apple Silicon)

```bash
cmake --preset macos-debug-arm64
cmake --build --preset macos-debug-arm64
ctest --test-dir Builds/macOS/ARM/Debug --output-on-failure
```

Or build a specific format:

```bash
cmake --build Builds/macOS/ARM/Debug --target Program-Changer_Standalone --config Debug
cmake --build Builds/macOS/ARM/Debug --target Program-Changer_AU --config Debug
cmake --build Builds/macOS/ARM/Debug --target Program-Changer_VST3 --config Debug
```

#### macOS (Intel) — native on Mac Intel

**Note:** These presets are native on Mac Intel. On Apple Silicon, configure is rejected; use an ARM preset (`macos-debug-arm64` / `macos-release-arm64`) or Universal. On Mac Intel, the Apple Silicon (ARM) presets are rejected at configure—stay on this Intel native flow.

```bash
cmake --preset macos-debug-x86_64
cmake --build --preset macos-debug-x86_64
```

#### macOS (Universal)

For **distribution**, build a Universal Binary (Apple Silicon + Intel in a single `.vst3` / `.component` / `.app`). One file works on both Apple Silicon and Intel Macs. Note: binaries are ~2× larger and builds take longer than single-architecture builds.

```bash
cmake --preset macos-debug-universal
cmake --build --preset macos-debug-universal
```

To verify the binary contains both architectures: `lipo -archs Builds/macOS/Universal/Debug/Program-Changer_artefacts/Debug/Program-Changer.vst3/Contents/MacOS/Program-Changer` (should show `arm64 x86_64`).

#### Windows

```powershell
# Configure (default — Visual Studio 2026; requires CMake 4.2+)
cmake --preset windows-debug

# Legacy Visual Studio 2022 only
cmake --preset windows-debug-vs2022
```

```powershell
cmake --build Builds/Windows --config Debug
ctest --test-dir Builds/Windows --output-on-failure -C Debug
```

**Windows path:** Keep the project on an **ASCII-only** path (no accented or special characters in folder names — e.g. avoid `été`, `Téléchargements`). MSVC and JUCE's `.rc` resource step often fail on non-ASCII paths (`MSB8066`, *Unhandled exception* while generating `*_resources.rc`). macOS and Linux are unaffected. If needed, move or clone the project to e.g. `C:\Dev\Program-Changer` before building.

**Note:** Audio Unit (AU) format is only available on macOS. On Windows, only VST3 and Standalone formats are built.

### Using Cursor or VS Code

The project uses **CMake Presets** for flexible configuration. Simply:

1. Open the project folder in **Cursor** or **VS Code** (CMake Tools extension installed)
2. Select your preferred CMake preset when prompted (Debug or Release per platform):
   - **Windows (default)**: `windows-debug` / `windows-release` → VS 2026 → `Builds/Windows`
   - **Windows (VS 2022 legacy)**: `windows-debug-vs2022` / `windows-release-vs2022` → `Builds/Windows`
   - **macOS Apple Silicon**: `macos-debug-arm64` / `macos-release-arm64` → `Builds/macOS/ARM/Debug` or `Release`
   - **macOS Intel**: `macos-debug-x86_64` / `macos-release-x86_64` → `Builds/macOS/Intel/Debug` or `Release`
   - **macOS Universal**: `macos-debug-universal` / `macos-release-universal` → `Builds/macOS/Universal/Debug` or `Release`
   - **Linux**: `linux-debug` / `linux-release` → `Builds/Linux/Debug` or `Release`

3. Build the project:
   - **Recommended**: `Cmd+Shift+B` (macOS) / `Ctrl+Shift+B` (Windows/Linux) if mapped to the default build task, or **F7** if you use CMake Tools defaults
   - **Or** command palette: `Cmd+Shift+P` / `Ctrl+Shift+P` → **CMake: Build**
   - **Or** **Tasks: Run Task** → choose a build task

**Switching presets**: Click the preset name in the status bar or use the palette → **CMake: Select Configure Preset**. CMake output paths (including debug `launch.json` placeholders) follow the active preset.

**Clean vs purge**: **Tasks: Run Task** → **Clean** runs `cmake --build --target clean` on the active preset (build tree stays configured). **Purge Builds** deletes the entire `Builds/` folder; run **Purge Builds and Configure** (or **CMake: Configure**) before building again.

#### C++ IntelliSense (no false red squiggles on JUCE includes)

1. **Wait for CMake to finish configuring** after opening the folder (status bar). IntelliSense needs the same include paths and defines as the active CMake target.
2. **Ninja / Makefile** presets generate `compile_commands.json` in the build tree; CMake Tools is set to **copy it to the project root** so tools that look there can find it. The root copy is gitignored.
3. This template uses **CMake Tools** plus **Microsoft C/C++** with CMake as the configuration provider. **clangd** is disabled in `.vscode/settings.json` and listed under **unwantedRecommendations** in `.vscode/extensions.json` so you do not get duplicate or conflicting diagnostics from two language servers.
4. **Windows** with the **Visual Studio** generator may not emit `compile_commands.json`; C/C++ IntelliSense still follows CMake Tools once configuration succeeds.

If the **CMake** status bar or a **terminal task** still shows **"Task has errors"** after a build that actually finished successfully, it is often a **false positive** from CMake Tools **output parsers** matching harmless lines (for example `cmake -E echo` from post-build copy steps). The generated `.vscode/settings.json` disables the generic **`cmake`** parser and keeps **compiler** parsers (`gcc`, `gnuld`, `msvc`, …). **Build** tasks in `tasks.json` use **no** `problemMatcher` so the shell task does not re-flag the same output—use the **Problems** panel for real compiler diagnostics.

### Build Artefacts

Build outputs live under `Program-Changer_artefacts/<CONFIG>/` in the preset build directory, for example `Builds/macOS/ARM/Debug/Program-Changer_artefacts/Debug/{AU,VST3,Standalone}` on Apple Silicon Debug.

Copies after each build are **OFF** unless you opt in locally:

1. **System folders** (`USER_COPY_TO_SYSTEM_FOLDERS`): Copies to standard locations where DAWs scan
   - **Windows**: VST3 → `C:\Program Files\Common Files\VST3\`. At each build, a **UAC prompt** appears—click **Yes** to copy. If you click No, the build still succeeds but the plugin is not copied.
   - **macOS**: `~/Library/Audio/Plug-Ins/Components/` (AU), `~/Library/Audio/Plug-Ins/VST3/` (VST3)
   - **Linux**: `~/.vst3/`

2. **Central custom folder** (`USER_COPY_TO_ARTEFACTS_DIR`): Organized location for all projects
   - Set `ARTEFACTS_DIR` in a local `CMakeUserPresets.json` (not in Git). Empty path with copies ON fails configure.
   - **Structure**: `{ARTEFACTS_DIR}/{OS}/{arch}/{format}/`
   - **Windows**: `Windows/VST3/`, `Windows/Standalone/`
   - **macOS**: `macOS/ARM/`, `Intel/`, or `Universal/` (each contains `AU/`, `VST3/`, `Standalone/`)
   - **Linux**: `Linux/VST3/`, `Linux/Standalone/`

### Build Artefact Copy Configuration

Control copies with CMake options (defaults OFF). Override them in a local `CMakeUserPresets.json`, not in the public presets:

- **`USER_COPY_TO_SYSTEM_FOLDERS`**: `ON`/`OFF`
  - Copies to standard locations where DAWs scan: **macOS/Linux** use JUCE’s built-in copy to user plugin folders; **Windows VST3** uses an elevated copy to `C:\Program Files\Common Files\VST3\` (UAC prompt when enabled)
  - **Use case**: Instant testing in your DAW

- **`USER_COPY_TO_ARTEFACTS_DIR`**: `ON`/`OFF`
  - Copies to `ARTEFACTS_DIR`
  - Organized by platform and architecture
  - **Use case**: Centralized management, backup, distribution prep

Both can be enabled simultaneously. CI forces both OFF.

### Tests

Core logic (`ProgramNumber`, `MidiChannel`, send request, host programs, MIDI output identifier, state roundtrip) is covered by `Program-ChangerTests`. GUI (`paint()`, editor widgets) stays manual.

```bash
ctest --test-dir Builds/macOS/ARM/Debug --output-on-failure
```

On Windows multi-config trees, add `-C Debug`.

### Tagged release gate

A tag `X.Y.Z` runs `.github/workflows/release.yml`. The workflow requires green `ci-success` on that commit, then rebuilds the public Release presets on macOS, Windows, and Linux and replays CTest. It does not zip, sign, or upload GitHub Release assets.

### Quality gate

From the repository root, same commands as CI:

```bash
python3 -m pip install -r Scripts/quality/requirements.txt
bash Scripts/quality/run_quality_gate.sh --base origin/main
```

### Debugging

Debug configurations use the active CMake preset’s build directory (`cmake.buildDirectory`). Press **F5** when the **C/C++** extension and debugger back end match your OS (**cppvsdbg** on Windows, **lldb** on macOS, **cppdbg**/GDB on Linux for Standalone).

- **macOS**: Standalone; AU in Logic Pro; VST3 in Reaper; AU in Ableton Live—edit `launch.json` if your DAW is installed in a non-default location.
- **Windows**: Standalone; VST3 in Reaper (default executable path targets `C:\Program Files\REAPER (x64)\reaper.exe`—change it if Reaper lives elsewhere).
- **Linux**: **Standalone** is configured with **GDB** in `launch.json`. There is no default Linux Reaper path in the template; duplicate a launch entry and set the `program` path to your DAW if you need plugin debugging.

**JUCE Audio Plugin Host (`AudioPluginHost`):** In your JUCE checkout, `extras/AudioPluginHost` builds on **macOS, Windows, and Linux** (CMake or Projucer). Use it as a **lightweight host** to load and debug AU/VST3 quickly without a full DAW, in addition to **Standalone** and the DAW entries in `launch.json`.

### Command Line Usage (Advanced)

For advanced users or CI/CD:

```bash
cmake --list-presets
cmake --preset macos-release-universal
cmake --build --preset macos-release-universal
```

## After generation

Luthier generates the **initial starter project only**. Continue development in your IDE or editor:

1. Edit `Source/`, `CMakeLists.txt`, and other files as your plugin evolves.
2. Reconfigure and build with CMake when you change build settings (see sections above).
3. **Do not** re-run Luthier **Generate Project** over an evolved project folder unless you intend a full starter project replace — and only in the **same Luthier session** with the destructive confirm (data loss otherwise).
4. The `.luthier.json` sidecar is **metadata written at generate** — optional reference for you or AI tools. Luthier does **not** read it back into the form. Machine paths in that sidecar are empty in Git.

## License

Program-Changer is released under the [MIT License](LICENSE).
