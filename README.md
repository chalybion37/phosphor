# Phosphor 0.55.5 — editable source

Starting point: the source shipped with the Phosphor 0.55.5 Windows candidate.
Application code is unchanged in this initial repository import.

## Open the project

Open the repository folder in your code editor. This is a C++17 JUCE application/plugin
with a Windows CMake build. It is not a JUCE Projucer .jucer project.

## Main code

- Source/Plugin.h and Plugin.cpp: processor, host parameters,
  audio analysis, modulation routing and state serialization.
- Source/Editor.cpp and DepthEditor.h: main interface and workspace.
- Source/SceneStack.h: layer evaluation and composition.
- Source/LiveGpuRenderer.h: GPU rendering/presentation integration.
- Source/StudioUI.h: sigil maker interface.
- Source/ModUI.h and PropertyModulation.h: modulation controls,
  property target registry and evaluated property nodes.
- Source/ResponseUI.h: Effects callouts and their knob bindings.
- Source/Automation.h and AutomationUI.h: playlist curves.
- Source/Modulation0555Tests.h: latest modulation coverage tests.
- Assets/: fonts, symbol references and other assets.
- CMakeLists.txt: build targets and dependency paths.

## Build on Windows

Install CMake 3.22 or newer, GNU Make, Windows tar, and a 64-bit MinGW-w64 POSIX
C/C++ compiler. Ensure their commands are on PATH. This hand-configured CMake
project targets MinGW; it is not configured for Visual Studio/MSVC.

From a command prompt configured with that toolchain:

    cd path\to\phosphor
    Build-Windows.cmd

The script extracts the bundled JUCE 7.0.12 and SDL2 2.32.10 archives in vendor/
into deps/, configures CMake and builds the plugin and standalone application.

Outputs:

- build/Phosphor.exe — standalone
- build/PhosphorSuite.vst3 — plugin binary
- build/ProcessorTest.exe — processor smoke-test executable

For plugin installation, put the built binary into the bundle layout:

    PhosphorSuite.vst3/Contents/x86_64-win/PhosphorSuite.vst3

Close the DAW before replacing its installed bundle. Some older BUILD.txt notes
use the former Phosphor.vst3 name; the current CMake target is PhosphorSuite.vst3.
See BUILD.txt for toolchain details and START-HERE-0555.md for release behavior.

## Other folders

validation/ contains earlier validation/probe scripts. Some scripts refer to the
original validation environment and may need local path/toolchain adjustments.
The focused regression test code is also present under Source/.
experiments/midi-unreleased/ is unreleased experimental code, separate from the
application build. It is included for completeness, not enabled functionality.

Bundled dependency archives and their licenses/notices remain included.
No new build or code changes were performed for this source-only handoff.
