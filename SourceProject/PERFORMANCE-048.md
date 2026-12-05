# Phosphor 0.48 — full-resolution sampling caches

This update addresses the report of 10–15 FPS with one layer and minor effects. The Ryzen 5 7520U information helps establish the intended laptop class, but the timings in this package come from the build host, not the user's machine.

## Changes

The scaler used to prepare the native vector image now caches two horizontally interpolated source rows per rendering worker. When adjacent output rows use the same source rows, the horizontal calculations are reused. The cache uses the same fixed-point weights and rounding as v0.47. It is two rows per worker rather than a second full-size history image. Native line drawing remains the same ordered JUCE path rasterization.

Pure RGB separation and aperture use one-dimensional sampling because they do not move vertically between source rows. Exact horizontal mappings are cached per output column. Combined RGB separation and displacement/mirroring share their Y coordinate, row pointers and vertical weights across the three channels. The previous fallback remains for other pixel formats.

The selected output dimensions, line geometry, glow quality, effect amounts, interpolation weights, clip timing and modulation are preserved. Pixel comparisons cover upsampling, downsampling, identity/tiny images, boundaries, zero/tiny/fractional/full RGB amounts, aperture, mixed effects and single/multiple workers. No project setting is automatically reduced.

A parallel vector-raster prototype was tested and measured slower on the test fixture. It was not included; this build retains ordered vector drawing and improves the sampling work around it.

## Reading the new diagnostics

Open **Canvas > Quality / stage**. The panel now shows:

- Total render work per frame and the selected FPS budget.
- **Source:** geometry/source preparation and its working-resolution rendering.
- **Vectors:** preparation of the native vector image, including effects-image scaling and sharp path drawing.
- **Spatial:** native RGB separation, displacement, mirror and aperture pass.
- Effective worker budget. Auto permits up to four workers; existing explicit 1–8 selections remain.

These are wall-clock stage durations, not CPU-utilization percentages. Total work also includes other tasks such as mixing, grading, final glamour and frame publication, so the three stage values need not sum to the total. Legacy non-layer rendering may show zero for these layer-stage diagnostics. Main FPS still comes from the live renderer's clock.

## Validation and limits

`performance-before.txt` records the v0.47 representative one-layer baseline, RGB, warp and mixed cases at 1080p and 4K. `validation.txt` includes the updated one-layer measurements and paired old/new sampling benchmarks. Paired comparisons use the previous functions and current functions in the same process. Before/after full-frame measurements are separate runs and are approximate comparisons on the build host.

This remains a CPU-rendered pipeline. The Radeon GPU is not a new vector/shader renderer in this release. A faster sampling pass does not guarantee 30/60 FPS in every scene or at 4K; geometry/source rendering and other effects can still dominate. Live FPS must be checked in FL Studio on the user's hardware. Existing 60-FPS export timing is unchanged.

## Paired 4K sampling measurements

These single-process comparisons used four workers on the build host. They measure individual passes, not whole-project FPS. The raw isolated run is included in `performance-isolated.txt`.

| Pass | v0.47 | v0.48 | Speed ratio |
|---|---:|---:|---:|
| Effects-image scaling to 4K | 31.28 ms | 15.84 ms | 1.98x |
| Pure RGB separation at 4K | 93.54 ms | 22.84 ms | 4.10x |
| RGB plus displacement at 4K | 75.36 ms | 57.78 ms | 1.30x |

Full-frame runs showed considerable timing variation, particularly for 4K native drawing. Some cases remain well above the 33.3 ms budget for 30 FPS. The patch improves repeat sampling; it does not establish a universal 30/60-FPS live guarantee.
