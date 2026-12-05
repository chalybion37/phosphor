# 0.53 development checks

From this directory on a system with g++ and pthread:

    g++ -std=c++17 -O2 cpu053-raster-test.cpp -pthread -o raster-test
    ./raster-test

The standalone GL readback check also requires the existing SDL/OpenGL development
headers and dl/pthread libraries on Linux. Both tests use deterministic inputs.
Full renderer check: build the native test target described in tests/CMakeLists.txt,
then run native_test --cpu053 and native_test --live-gpu052.
The cpu053 flag exercises complete 1/3/8-layer 1080p frames at 1/4/8 workers,
including modulation and effects, and requires exact image parity. Its short
benchmark is not a sustained live Windows FPS qualification.
