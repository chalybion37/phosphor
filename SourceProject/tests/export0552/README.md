# Built-in export validation

Run the native test executable with --builtin0552 and --repair0551.
The 8K compressor is compiled into the native test and Windows binaries.
A PATH guard forbids libx264 invocation during the built-in smoke test.
Linux uses external FFmpeg only to mux the resulting compressed video and AAC;
Windows instead uses its native compressed-input MP4 writer and AAC encoder.

The milliseconds printed by the smoke test include probe/decode/PNG validation,
file I/O, conversion, encode and mux. They are NOT an isolated codec benchmark
and do not measure live Preview or Output performance.

AddressSanitizer probe (from the Development-Source Validation directory):
gcc -O1 -g -fsanitize=address -fno-omit-frame-pointer -pthread builtin0552-probe.c SourceProject/Source/BuiltinH264.c -o builtin0552-asan
ASAN_OPTIONS=detect_leaks=0 ./builtin0552-asan 7680 4320
ASAN_OPTIONS=detect_leaks=0 ./builtin0552-asan 4320 7680
Strictly decode each generated builtin0552.264 using FFmpeg -xerror -err_detect explode.
LeakSanitizer cannot execute under the environment tracer; this is explicitly
not a leak-detection result. ASan bounds/use-after-free checks remain enabled.
The original probe includes its workspace-relative BuiltinH264.h include; adjust
that include to SourceProject/Source/BuiltinH264.h when running outside workspace.
