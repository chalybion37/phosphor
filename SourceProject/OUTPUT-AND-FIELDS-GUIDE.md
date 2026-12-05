# Phosphor 0.37 — 60 fps exports, output quality and CPU light fields

## Live / Output

The Output window now has **1080p / 4K** and **frame rate** selectors along its top.
The same controls are available in **Canvas > Quality / stage...**. Live preview and
Output share one CPU-rendered frame stream so displaying both does not render the
scene twice. Changing the Output selectors also changes live preview settings.
F11 enters fullscreen and hides the controls; F11 returns to the window.

- 1080p uses a 1920×1080 landscape or 1080×1920 portrait bounding frame.
- 4K uses 3840×2160 or 2160×3840. Stage aspect ratios are preserved within that frame.
  For example, a 32:9 stage uses 3840×1080 at the 4K setting.
- Live / Output targets remain selectable: 15, 24, 30, 50, 60, 90 or 120 fps.
- Choosing a named preset in Output disables adaptive downscaling. The advanced
  Canvas controls still allow adaptive resolution when needed.
- Older saved advanced-quality settings remain available and show Advanced quality
  in Output until you choose 1080p or 4K. New projects default to 1080p / 60 fps.
- Read measured fps and actual dimensions in Canvas > Quality / stage.... A selected
  target is not a guarantee of achieved frame rate on every computer.

## Export is always 60 fps in the user interface

**Export MP4** offers explicit Full HD, 4K and 8K landscape/portrait choices plus
Native stage canvas. Video frame rate is fixed at **60 fps**, independently of live
preview fps. A live session running at 24 or 30 fps still exports at 60 fps.
Native stage canvas preserves the selected stage dimensions without Full HD padding.
The older 1080p format choices remain at their original menu positions.

Use **Export MP4** for direct video encoding: it does not write a PNG for each frame.
Windows uses Media Foundation and streams the output. 8K canvas dimensions are
supported, but a particular Windows encoder may reject them; 8K encoding still
requires a local check. PNG Frames are the lossless alternative.

**Frames** still writes individual lossless PNG files, now at 60 fps. Its generated
encoding script uses 60 fps too. It requires a WAV input as before. The flat sigil
animation export panel also uses 60 fps for PNG sequences, sprite timing, WebM and
sampled SVG. GIF requests the same frame cadence using rounded centisecond delays;
GIF players may clamp delays or play at a different rate. A single still PNG/SVG
and isolated-layer batch have no playback frame rate.

Full-resolution rendering and video encoding still require work. This release
removes unused main-renderer allocations for layered scenes and reuses export
output/audio buffers. It does not claim an arbitrary speed multiplier or real-time
4K/8K rendering on all hardware. The higher resolution does not have to increase
geometry density: lower the field budget while retaining sharp output pixels.

## Net, ether flow and fabric of light

Select the desired layer, open **Depth > Fields / flows...**, and choose:

- **Indra's Net:** a local lattice with luminous jewel nodes and nested glints.
- **Ether flow:** curved filaments flowing through a procedural vector-like field.
- **Light curtain:** dense vertical light threads, cross-weave connections and
  traveling folds/ripples, with curtain, ribbon, canopy and tube forms.

These are artistic CPU vector effects, with no GPU requirement or cloth/fluid solver.
Connections use a fixed local graph, not an all-pairs neighbor search. Geometry is
bounded: Lite 1,800, Balanced 4,200 or Detailed 8,400 segments maximum. Density affects
node/strand count inside that budget, independently of output resolution.

**Flow speed, mesh density, ripple amplitude, turbulence, wave tension, thread width
and audio response** use the selected layer's existing parameter bank. Drag LFOs
onto these controls or right-click for parameter/playlist automation. Bass modulates
ripples, mids displace the fabric and highs brighten the net's jewel glints. The
wave field is analytic, so seeking to a prior time reconstructs its geometry.

Pin the top, top and bottom, or sides of a mesh. Form and pinning controls apply to
Net/Light curtain; Ether flow uses free filaments. Use the existing Depth radius,
Camera / 3D, Layout scale, Color/glow and palette controls to frame and style it.
The local palette applies to the field just as it does to sigil geometry.

The source selector retains the previous depth/sigil/media source in this layer;
switch it back to return. Existing sigil artwork and linked media are retained.
Put a net/curtain on its own layer to combine it with sigils. Playlist gating,
blending, camera links and Hold layer remain available.

The field Source/Budget/Pins/Form also have stepped metadata automation targets in
Layer N / Ring 1 scope. **Automate field source...** opens its source curve directly.
An existing empty playlist in Arrange mode still hides layers: use Live while
building, or add/fill clips for the desired rows.

## Validation and examples

The new checks render all three sources and verify changing pixels, backward-seek
parity, bounded geometry, pinned edges, source curves and settings recall. A real
3840×2160 MP4 is probed at 60 fps and a six-frame PNG sequence verifies the default
60-fps manifest. The geometry construction benchmark excludes full-frame rasterizing,
post-processing, compositing and encoding; it is not a DAW performance certification.
Windows VST3 and standalone are cross-built; actual FL Studio and Windows encoding
remain local checks. A four-hour wall-clock soak is not part of this validation.

Example/Indras-Net-Live.phosphor is a lightweight 1080p / 60 fps starting composition.
Previews includes the three CPU fields and their controls. All earlier eight-layer,
long-set, sigil, automation, palette and media features remain; 2300 host IDs/order
are unchanged. New field selections and budgets are project metadata.
