# Phosphor 0.49 — Root chakra source and native vector rendering

The supplied screenshots show two bottlenecks in the actual project. At 2160x3840, Vector time is about 428 ms of a 463 ms frame. At 1080x1920, Source is about 175 ms and Vectors about 108 ms, while Spatial is zero. Faster RGB effects alone therefore cannot fix this case.

The regression fixture uses the actual Root chakra library outline, six depth copies and full webbing (about 986 captured line segments). It compares previous and candidate native drawing at portrait 1080p and 4K, including emissive and ordered shadow strokes. Native pixel comparisons are exact.

## Native drawing

The parallel renderer creates stroke outlines once, then paints disjoint row ranges using independent software rendering contexts. Each context has private image metadata and a fixed clip, while the backing bitmap remains scoped to one render call. Coordinates remain in the full native canvas, avoiding stripe-boundary rounding differences. Paths and colors are read-only across workers. The existing worker budget bounds concurrency, and one worker retains serial drawing.

Automatic selection samples both methods during a short startup period, favors the faster elapsed time, and periodically rechecks. This is a choice of drawing method, not adaptive resolution. Root 1080p samples on the build host favor parallel drawing; 4K results vary by case, so parallel is not forced everywhere. These measurements do not establish the user's laptop FPS.

## Source rendering

The history transform now runs through optimized row workers with exact bounded raster floors. Several per-pixel platform math calls are replaced by equivalent operations on finite, image-bounded coordinates. Post-color output and the serialized pixel callback remain unchanged. Tests compare history and color values bit-for-bit against the previous code.

The live rendering thread uses normal scheduling priority instead of low background priority. It does not raise the audio callback's priority or introduce a realtime graphics thread. Actual audio/visual coexistence still needs validation in the user's FL session.

## Diagnostics and resolution controls

Canvas > Quality / stage now splits Vector time into **Scale**, **Ink** and **Blend**, and reports segment count and serial/parallel layer counts. Ink includes preparing stroked paths and painting them. Source and Spatial remain separate. Times are elapsed wall time, not processor-utilization percentages.

The Native 1080p and Native 4K buttons now update live resolution even when Stage aspect ratio is set to legacy/custom. Previously that branch returned before changing the live preset. The top resolution dropdown controls the actual live/output size; the canvas readout can remain different when using a live override.

No quality reduction, changed geometry, deleted layers or remapped host IDs are included. 4K live work can still exceed the 16.7 ms budget for 60 FPS on CPU rendering. MIDI pad/ADSR work is separate from this performance checkpoint.
