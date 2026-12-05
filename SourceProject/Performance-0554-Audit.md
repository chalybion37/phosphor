# Performance audit — 0.55.4 in progress

Acceptance fixture: opencrown(1).phosphor, unchanged 1080-square canvas, Brow
geometry plus 24-item current-layer sigil. Repeatable audio-band stimulus,
not the original song. Physical Windows/Radeon execution is unavailable.

## Implemented / undergoing final validation

- GPU -> CPU synchronous frame readback, image conversion and two software
  display paints: owned native GPU display surfaces, shared completed texture.
  Automatic per-surface fallback and a saved compatibility switch.
- Main/output UI still scheduled software repaints beneath the new native
  displays: skip per-frame image repaint requests while native display is active;
  repaint on native/fallback transitions, with ordinary controls still updating.
- 2,300 host-parameter lookups and dynamic choice checks per modulation snapshot:
  stable raw-value references and cached choice metadata; allocation-free ID
  lookups. The isolated snapshot test gave 1.0804 -> 0.0130 ms with exact values.
- Six wide-radius blur passes: optional GL 4.3 shared-memory triple-box filter.
  Three horizontal passes happen in one dispatch, then three vertical passes
  in another. Shared strips use sliding sums, explicit half-float intermediate
  rounding and proper zero extension after every logical pass. An XOR address
  permutation spreads the strided per-thread windows across shared-memory
  banks; this is a hardware-informed precaution, not a measured Radeon gain. Original fragment
  blur retained for small radii and older GPUs. Reordering the separable passes
  can change the last color bit; image comparison bounds must be checked.
- Full-resolution spatial effect followed by a separate neutral Screen composite:
  combined MRT pass preserves both the held-layer texture and composite output,
  including the existing 8-bit quantization and partial-opacity behavior.
- Area downsampling: pair adjacent texels using bilinear filtering with explicit
  coverage weights, reducing texture fetches while retaining the area filter.
- CPU vector parallel selection excluded 1080-square canvases: lower eligibility
  threshold; the measured serial/parallel chooser and pixel algorithm retained.
- Production source compilation used -O1 for the processor and editor/render
  integration: selected -O3 processor and -O2 editor translation units; no fast
  math, architecture-specific ISA, resolution reduction or effect removal.

## Investigated and not promoted as standalone wins

- Branch-free fragment blur with a zero-border sampler: about 1% in the first
  combined preset test; not a meaningful measured improvement by itself.
- One-output-per-thread shared-memory blur: slower for the tested large radii
  under software GL. Revised sliding sums and fused triple passes are different.
- Small-radius compute dispatches: overhead outweighed savings. Retain fragment
  blur below the shared-kernel threshold.

## Remaining potential bottlenecks / scope of evidence

- Native WGL swaps and driver synchronization: no actual Windows/Radeon timing.
  Current conservative glFinish protects owned window lifetime and counts
  completed frames, but prevents deep CPU/GPU overlap. A bounded asynchronous
  pipeline needs explicit completion tracking and safe window teardown.
- Unsupported layer paths (e.g. shafts), CPU fields, scope and other pixel scenes
  can force CPU rasterization and GPU uploads. The current fixture does not
  exercise every fallback combination. GPU-source counters distinguish them.
- Global text/art overlays currently allocate/rasterize a canvas-sized CPU image
  then upload it when visible. They are absent from this fixture. Glyph/texture
  caching and GPU placement are candidates for a separate measured workload.
- Windows video decoding/seeking is synchronous on the render path. Multiple
  videos and seeks need independent decode/queue tests; disk/codec limits differ
  from a procedural-geometry preset. Linux test decoding uses an external tool.
- The worker pool serializes submissions across instances and offline jobs.
  Very small stroke batches can spend more on worker wakeups than useful work;
  pixel-row tasks and stroke tasks need different grain policies.
- Eight full-size layer cache textures plus frame ping-pong and native ink/post
  targets scale with resolution. 4K/8K memory/bandwidth and simultaneous live +
  offline exports require separate tests. Extra available RAM does not eliminate
  shader work or GPU/CPU synchronization.
- A comparison-harness issue was corrected: independent GL objects on one
  thread need explicit context activation before readback. Rechecked kernel
  results are within 2/255, not the earlier provisional zero-difference report.
  Offscreen presentation tests now retain separate targets for both views,
  avoiding test-only texture reallocations on every frame.
- GUI modulation indicators, sigil-canvas drawing and label updates run on the
  message thread. Native presentation bypasses their frame-paint scheduling,
  but editing responsiveness and DAW host contention still need Windows tests.
- Driver stalls on dynamic vertex-buffer upload and instancing thresholds are
  hardware-specific. Existing compact/expanded paths retain identical geometry;
  persistent mapping or lower thresholds need Radeon measurements.
- The source evaluates many ring/property transforms per frame. 0.55.3 already
  caches ring styles, palettes and axes; further batching must preserve tracing,
  noise, modulation, holds, group pivots and per-ring clocks.
- Offline rendering/encoding is a separate workload. PNG compression, RGB/NV12
  conversion, H264 encoding and container/audio muxing can dominate it even when
  native live presentation is fast. Live FPS is not export throughput.

This is a bounded audit, not a claim that every possible scene/host/driver
bottleneck has been measured. Final isolated production-build results are recorded below. No 5x or sustained 28–30 FPS hardware claim is established.

AMD primary architecture reference used for the shared-memory layout review:
https://www.amd.com/content/dam/amd/en/documents/radeon-tech-docs/instruction-set-architectures/rdna2-shader-instruction-set-architecture.pdf
The layout change is not a physical Radeon performance measurement.

## Final isolated results

| Workload | Reference ms | Optimized ms | Throughput ratio |
| --- | ---: | ---: | ---: |
| Render/readback + software paints vs direct GPU presentation | 55.44 | 38.35 | 1.446x |
| Supplied two-layer preset, both direct, original vs new kernels/lookups | 51.064 | 39.657 | 1.288x |
| Synthetic eight-layer stress, both direct | 170.250 | 134.740 | 1.264x |

All timings use software EGL, not physical Radeon/WGL/FL Studio presentation.
The eight-layer run has matching 37,116 final strokes and all eight GPU layers.
Its reference/optimized p95 is 186.852/148.152 ms, with maxima 188.783/175.162 ms.
The two-layer run has matching 9,590 final strokes; its p95 is 59.283/49.093 ms,
with maxima 62.983/66.793 ms. That last pair includes an optimized-path outlier;
mean throughput is not a guarantee of every-frame latency.

The two-layer rendered-frame maximum channel difference is 1/255. Across 32
stress comparison frames the maximum is 3/255 and mean absolute RGB error is
0.059986/255. A separate 180-frame feedback test stays within 2/255. Identical
mathematical filters can differ in the last channel levels because of half-float
intermediate rounding, normalized texture interpolation and stacked UNORM writes.
No source strokes, selected resolution, effect settings or animation routes are
removed. Native-size display and weighted downsample coverage are tested.

47 integrated groups passed, plus the standalone kernel test. After the final
shared-memory address permutation, kernel, integrated live-GPU and presentation
checks passed again. Windows builds succeed; native Windows execution remains
unverified. A 5x gain or sustained 28-30 FPS on the user's hardware is not proven.
