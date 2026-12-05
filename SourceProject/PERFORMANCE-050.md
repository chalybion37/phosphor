# Phosphor 0.50 — live rendering performance checkpoint

This release continues performance work from 0.49. It does not ship the unfinished
MIDI-pad/ADSR feature. The last released feature set and all existing parameter IDs
are retained.

## Live frame backlog

Previously SceneStack subdivided a long update into multiple full source renders.
Each intermediate pass rasterized geometry, blur, history and post processing even
though only the final image was displayed. Higher layer speed or host tempo could
also trigger these extra passes. A slow update could therefore increase the work
needed for its successor.

Live rendering now performs one source pass for each visible layer. It advances
motion by the elapsed live time instead of rendering unseen intermediate images.
The live clock's former 100 ms cap is removed (the existing one-second elapsed
safety bound remains). Pause and hold still stop motion. Offline rendering keeps
its existing deterministic 100 ms maximum substeps and 60 fps export workflow.

At low actual frame rates, feedback and accumulated trails can look different:
there are no synthetic intermediate live exposures. Effects with their own bounded
integration retain those bounds. Motion clocks advance without manufacturing frames.
This change cannot make a missed frame visible or guarantee smooth 60 fps.

## Parallel glow

Glow downsampling, separable blur passes and reconstruction use the selected CPU
worker budget. Horizontal/vertical work writes disjoint rows/columns, with the
original summation order retained for every channel. The one-worker option keeps
the original serial implementation. No reduced live dimensions, geometry budgets,
line widths, glow settings, or effect-quality defaults are introduced.

## Verification

The new --performance050 regression compares exact floating-point glow output at
1/2/4/8 workers, several odd/small/portrait dimensions and blur radii. It checks
normal-frame byte parity, stalled-frame source-pass counts, elapsed geometry clocks,
pause behavior, unchanged offline substeps, and actual 1080p/4K pixel dimensions.
Detailed benchmark output and the previous regression results are in validation.txt.

Measurements are from the development environment, not the user's Ryzen 5 7520U
or FL Studio. Native vector drawing remains a CPU cost, especially at 4K. A new
Windows build must be checked against the same Root Chakra project before calling
the reported 3–4 FPS issue resolved. Raising a frame-rate target does not create
additional rendering throughput. There is no new GPU renderer in this release.

## Installation and comparison

Close FL Studio, replace the complete PhosphorSuite.vst3 folder, and confirm
0.50.0 in the header. Reopen the same Root Chakra project at the same resolution
and effects settings. Canvas quality diagnostics report measured FPS, Source,
Vectors and Spatial times, with vector Scale/Ink/Blend breakdowns. Compare those
numbers, rather than FL Studio's audio CPU meter, to assess this checkpoint.
