# Phosphor 0.55.5-dev — modulation coverage candidate

## Install

Close FL Studio and keep your current plugin bundle and project backups.
Replace the whole PhosphorSuite.vst3 folder with the bundle under Plugin/.
Reopen/rescan if necessary; the header reads 0.55.5 DEV. Standalone/ contains
the independent executable. Restore the previous complete bundle to roll back.

## What was wrong

The modulation engine had only 16 total assignments. After those were used,
new drops failed. Several newer Effects and ring controls also saved settings
without registering modulation targets, so they could not accept an LFO or
an envelope. The routing dropdown filtered out additional parameter families.

## What changed

- 256 simultaneous assignments. Any one of the four LFOs or 32 envelopes
  (four per layer) can drive many targets, including targets on different layers.
  Different sources can share a target; each assignment keeps its own amount
  and Up only / Down only / Both directions setting.
- The newer runtime visual knobs now use the shared assignment path: ring waves,
  scanline size/spacing/width, light packets, decay/echo flow, fading aperture,
  glamour diffusion, CRT progress/duration, tone grading, connection designs,
  video timing, and numeric ring/design/asset transforms. Existing host-backed
  visual knobs remain assignable as before.
- These controls have modulation badges and live position indicators. Their
  saved knob position remains the base value, separate from the moving value.
- New visual-property targets also support playlist curves, combined with
  LFO/envelope offsets. Existing ring curve addresses remain supported.
- Envelope cutoff, sensitivity and attack/release controls accept internal
  modulation too. Envelope-source settings are evaluated per audio block;
  envelope-to-envelope links use the previous block's measured level.
- Expanded routes and amounts save/recall and participate in undo/redo.
  Registering targets while navigating tabs does not edit the layer design.

## Use

Drag an LFO or ENV chip onto a knob, or right-click the knob and choose
Assign LFO / Assign envelope. Repeat with the same source on other knobs.
Open its assignments to set each route's amount and direction, or remove it.
Use Create / edit automation curve from the knob menu for visual parameters.
The routing list expands as assignments are added.

## Compatibility / boundaries

All 2,300 existing host parameter IDs and their ordering are unchanged,
including the first 16 host-exposed modulation depth controls. The additional
property targets and route amounts are internal Phosphor controls, saved in
its project state; they do not add entries to FL Studio's native parameter list.
File operations, export/performance settings, transport and asset-generation
inputs remain settings/tools, rather than oscillating visual destinations.
Envelope-source configuration is not a playlist-curve target.

0.55.4's direct GPU presentation, shared preview/Output frame, kernel optimizations,
8K encoder fallback and earlier feature work remain included. Private evaluated
asset nodes are cached; modulation does not deep-copy the full design every frame.
This release does not claim an additional frame-rate gain.

## Validation

The focused test exercises LFO 1 plus an envelope across 64 host Effects targets
on all eight layers; more than 128 simultaneous assignments; the full 256-slot
capacity/reuse; recall, amount undo/redo; 272 numeric Effects/connection knob
bindings; moving badges; private design/tone/global/scanline/ring values; an
actual UI drop; CPU and software-OpenGL output pixel changes; and a playlist
curve combined with an envelope, without overwriting saved base values.

All 48 integrated regression groups passed. The validation logs in Tests/
include the full suite and build results. Tests run in the native Linux harness with software OpenGL. Windows
VST3 and standalone binaries are cross-compiled successfully; Windows/FL Studio
runtime and physical Radeon performance are not exercised in this environment.
The source archive includes the changes and regression tests. The supplied
opencrown-output example is unchanged. The deferred MIDI prototype remains in
source only and is not linked into this candidate.
