# 0.55 checks

Native flags:

    native_test --expansion055
    native_test --opencrown055
    native_test --crt-export055

Expansion checks visible LFO modes and typed frequency, metadata recall, spiral
geometry/snap/direction/controls, center-to-edge thirds/quarters, pack counts and
stable Chakra indices, Depth choices, CRT CPU/GPU agreement and trigger/restore.
The opencrown check uses the original fixture, preserves parameters/LFO routes,
and separates the copies-OFF correction from an explicit copies-ON same-work
comparison. The reference restores v0.54 copy forcing, expanded vertices and
opaque-only fusion. The latter comparison retains all geometry. Timings here
are software-GL render/readback timings, not Windows/Radeon presentation FPS.

The CRT export check writes a real 60-frame, 1080x1920 MP4 and decodes frames
before, during and after power-off. It verifies project state is unchanged.
Native FFmpeg is exercised; Windows Media Foundation is cross-compiled only.

The standalone instancing check uses the existing GPU-test GL/SDL development
headers and dl/pthread libraries on Linux. It compares dense line batches
against expanded geometry with opacity, glow, history, scan and ordered shadow ink.
