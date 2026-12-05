# Phosphor 0.55.5 — editable source

This is the source archive from the 0.55.5 Windows candidate, with this guide
added. Application code is unchanged. Extract the ZIP before editing/building.

## Open the project

Open SourceProject/ in your code editor. This is a C++17 JUCE application/plugin
with a Windows CMake build. It is not a JUCE Projucer .jucer project.

## Main code

- SourceProject/Source/Plugin.h and Plugin.cpp: processor, host parameters,
  audio analysis, modulation routing and state serialization.
- SourceProject/Source/Editor.cpp and DepthEditor.h: main interface and workspace.
- SourceProject/Source/SceneStack.h: layer evaluation and composition.
- SourceProject/Source/LiveGpuRenderer.h: GPU rendering/presentation integration.
- SourceProject/Source/StudioUI.h: sigil maker interface.
- SourceProject/Source/ModUI.h and PropertyModulation.h: modulation controls,
  property target registry and evaluated property nodes.
- SourceProject/Source/ResponseUI.h: Effects callouts and their knob bindings.
- SourceProject/Source/Automation.h and AutomationUI.h: playlist curves.
- SourceProject/Source/Modulation0555Tests.h: latest modulation coverage tests.
- SourceProject/Assets/: fonts, symbol references and other assets.
- SourceProject/CMakeLists.txt: build targets and dependency paths.

## Build on Windows

Install CMake 3.22 or newer, GNU Make, Windows tar, and a 64-bit MinGW-w64 POSIX
C/C++ compiler. Ensure their commands are on PATH. This hand-configured CMake
project targets MinGW; it is not configured for Visual Studio/MSVC.

From a command prompt configured with that toolchain:

    cd path	o\SourceProject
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

Validation/ contains earlier validation/probe scripts. Some scripts refer to the
original validation environment and may need local path/toolchain adjustments.
The focused regression test code is also present under SourceProject/Source/.
Deferred-MIDI-Prototype/ is unreleased experimental code, separate from the
application build. It is included for completeness, not enabled functionality.

Bundled dependency archives and their licenses/notices remain included.
No new build or code changes were performed for this source-only handoff.
