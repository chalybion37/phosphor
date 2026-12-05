# Phosphor 0.46 — left controls and persistent Output

The main editor now places layer enable/solo/opacity and the four LFO/four envelope drag sources in a narrow left rail. The parameter inspector sits beside that rail, with a taller visual preview on the right. Layer ordering and section tabs stay across the top; global save/export actions remain in the header. Control labels remain below the compact knobs, with selectors separated from the rotary groups.

The Playlist keeps its full-width timeline for long arrangements and zooming. LFO editing uses the left inspector beside the right preview; its assignment list remains scrollable so all 16 routes are reachable.

The Sigils workspace now has five sections on the left of a fixed editable canvas:

- **Symbols:** pack selection, search, glyph palette, Place and Clear picks.
- **Rings:** ring/shape selection, radius, spacing, sections, spin, borders, builder tools and rotation-pole design.
- **Placement:** section selection, one-symbol lock, glyph count/size/angle, fit/replace, Fill ring, Attach nearby, Fill 64, and placed-item removal.
- **Drawing:** layer/design/depth switches, freehand and snap, ink style/weight, reveal controls, Replay, Show all, Look/assets and SVG export.
- **Image:** image/SVG import, tracing mode, threshold, Retrace, transparent PNG export, edge-background removal and placed-item selection.

Switching sections changes only the layout. It retains selected rings, symbols, parameter values, modulation, artwork, and automation. The whole Sigils workspace no longer needs to scroll at the supported minimum window size. Drag glyphs from Symbols directly onto the canvas at right.

Output now opens as an always-on-top window, preventing it from slipping behind the host when returning to controls. Clicking outside it does not close it. Its close button or Escape explicitly hides it; the Output button reopens a hidden window, or closes a currently visible one. F11 still toggles fullscreen. Closing the plugin editor still ends its Output window.

The spatial-effects pass now calculates sample positions, bounds, neighboring pixels and interpolation weights once for all three color channels when RGB separation is off. RGB separation retains its separate-channel path. Resolution, effect amounts, interpolation precision and the rendered pixels are preserved. Pixel comparisons cover individual and combined effects, image edges and single/multi-worker runs; timing is recorded separately in validation.txt. An isolated single-worker 1080p mixed spatial-effects sample measured 56.73 ms before and 31.98 ms after (1.77x) on the build host; this is not a Windows/FL Studio FPS certification. This improves one stage of rendering and does not guarantee an equivalent increase in full-project FPS.

This is a layout/window-behavior and spatial-effects optimization update. It preserves all 2300 host parameter IDs/order, v0.45 envelopes and sidechain inputs, long LFO settings, unified tracing and existing visual assets. It does not change resolution or promise a frame-rate increase. Internal offline rendering still accepts one Main WAV rather than independent live sidechain streams.

Validation includes supported-size layout checks, actual GUI snapshots, parameter preservation during navigation, Output pin/visibility/close/reopen checks, existing regression suites and Windows cross-compilation. Native tests verify window flags and lifecycle; FL Studio/Windows focus and multi-monitor behavior need a local check.

## Driving a parameter from a mixer track with Phosphor on Master

In FL's Phosphor wrapper, open Processing > Connections and manually map Phosphor Sidechain 1 to the desired mixer-track feed. FL audio sends also carry sidechain feeds, so a source already routed to Master can remain audibly routed as before. Do not replace its normal Master send with a silent sidechain-only send. Leave Phosphor's Main input mapped to the mixed Master signal.

Choose a Phosphor layer, Audio, Envelope 1, and Input Sidechain 1. Verify that its meter follows the source. Set the detector band, sensitivity, attack and release, then drag that layer's ENV 1 chip onto a supported parameter. Click the modulation indicator to set amount and Up/Down/Both direction. This custom parameter link does not require enabling the built-in layer response switch.

A source routed only into a subgroup may not be directly available in Master's input list. An additional sidechain send to Master can supply its analysis feed while its audible route remains through the subgroup. Avoid any routing that creates a feedback loop. If FL does not show Phosphor's auxiliary inputs, rescan/refresh the VST3 input configuration.

Official FL routing references:
https://www.image-line.com/fl-studio-learning-content/fl-studio-online-manual/html/plugins/wrapper.htm
https://www.image-line.com/fl-studio-learning/fl-studio-online-manual/html/mixer.htm
