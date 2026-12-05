# Supplied-preset comparison

Run the native test executable with:

    native_test --preset054 /absolute/path/to/test4gpt.phosphor

Omit the path to use tests/fixtures/test4gpt.phosphor. This is the original supplied
preset. Comparison uses its four-layer clip overlap, not its opening two-layer
section. The test uses deterministic band values because the original song is
not attached. Reference and candidate are rendered independently in alternating
execution order, at 1080x1920, preserving parameters and LFO routes. It compares
all channel bytes and verifies the fixture is not modified. llvmpipe is software
GL; performance results do not qualify real Windows/Radeon frame presentation.

The standalone fusion test checks cached-source reuse and spatial fallback as
well as trails, feedback and scanlines. Compile with the same GL/SDL development
headers used for the existing GPU checks and dl/pthread libraries on Linux.
