# Phosphor 0.43 — effects and continuous flow

## Effects performance

Previously, nonzero Glitch, RGB split, Warp or Mirror disabled sharp live rendering. That switched every pixel operation, including history, glow and color processing, to the full canvas resolution. At 4K this meant much more CPU and memory traffic from moving a single effect knob.

With Sharp vectors enabled, these controls now retain the selected effects buffer for history/glow and native-resolution lines. A final native-resolution distortion pass transforms both together. Its trigonometry is precomputed by row/column, rather than repeated inside each channel of each pixel. Feedback is also compiled with targeted CPU optimization, without a new GPU or CPU instruction requirement.

Live, Output and offline exports through the shared SceneStack use the same distortion order: color/glow/trails/feedback, sharp live cores where enabled, then distortion and aperture. This corrects the former separation of distorted lines and undistorted glow. Saved effect amounts remain unchanged, but an old distorted composition may look slightly different because the whole image is transformed together and frequencies now use consistent reference dimensions. Scanlines are part of the image being distorted.

The FX quality setting still governs the detail of glow and trail history. Sharp lines stay at the selected output dimensions. Higher history resolution, many active layers, dense glyphs, ornate webbing and simultaneous feedback effects still cost CPU. Requested FPS is a target; use the displayed actual FPS when assessing a particular machine.

## Depth > Endless travel

Select a Depth or Wormhole scene with World geometry enabled. Enable continuous tunnel travel in the new section. Direction / speed uses the existing host-automatable Travel parameter:

- Below **0.5**: outward expansion, approaching the viewer.
- **0.5**: stopped.
- Above **0.5**: inward collapse toward the center.

The mode uses 16 recycled perspective copies. Rings fade at the wrap boundary. No extra copies accumulate over a long performance. Spacing and Depth curve change the perspective separation. Existing camera, bend, twist, ring spin, waves and connection styles remain available. Hold motion pauses travel. Disable the mode to return to legacy depth spacing and the ordinary Depth layers setting.

For a sigil, select Current layer sigil in Depth > Geometry library, which enables depth copies. Existing sigil layers that intentionally use one inscription plane should enable Depth copies in the sigil maker to use the full repeated design.

## Depth or Effects > Tracers / decay

- **Light packets:** 0 disables; 1–8 creates repeated moving highlights around the depth/sigil paths.
- **Packet speed:** cycles per second; 0 freezes the packets. Hold motion also freezes them.
- **Packet tail:** fraction of each packet interval lit behind the moving highlight.
- **Decay time:** 0 retains legacy history behavior; above 0 enables timed previous-frame decay.
- **Trail amount:** existing host/LFO/audio target. The effective e-fold decay time is Decay time × Trail amount; 0 clears history. One e-fold leaves about 37% of the previous brightness, before fresh drawing and other processing.
- **Echo flow:** negative shrinks previous frames toward the center, positive expands them, 0 leaves them in place. Active with timed decay.

Previous-frame history remains a bounded image buffer. Light packets modulate path illumination; they do not create accumulating objects. Timed decay can be used on other visual scenes too. Feedback and trails are separate history stages: strong settings on both can build a bright, busy image.

## Effects > Fading aperture

Amount enables a circular fade to black outside an opening. Radius uses the canvas short edge as its unit; Feather controls the transition width. It is applied after trails/feedback, so their outer edges fade too. Amount 0 bypasses it. This is a spatial feather, rather than a timed iris animation.

## Saving, modulation and compatibility

New travel mode, packet, timed-decay, echo-flow and aperture settings save per layer and support project undo. They are project settings, not newly registered DAW parameters; the 2300 host IDs and order stay unchanged. Existing Travel, Spacing, Depth curve, Trail amount and related host controls retain LFO/audio/playlist automation. New controls accept double-click value entry. Defaults leave the new features disabled in existing projects.

All video export options remain 60 fps. Native CPU tests and cross-compiled Windows builds cannot certify actual FL Studio or GPU-driver behavior on your machine. Replace the complete VST3 folder with FL Studio closed and verify **0.43.0** in the header.
