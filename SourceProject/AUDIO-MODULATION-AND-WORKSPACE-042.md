# Phosphor 0.42 — audio bands, geometry sources and control entry

## Sigil and None in Depth

Depth > Geometry library now contains **Current layer sigil** and **None / no
depth geometry**. Sigil uses this layer's editable sigil as the repeated depth
geometry, without adding the separate built-in shape behind it. Edit it in Sigils.
An empty sigil remains empty until you add content. None suppresses the depth
geometry and tracer without deleting the sigil. Existing trails/feedback can still
decay after geometry stops. Imported image/video source layers are retained.

Selecting these two modes returns the layer from a field/media source to Depth.
Other old geometry choices retain their existing behavior and indices. Seven flat
chakra drawings are also in Geometry library and Sigils > Chakra. They use the
outlines in the supplied reference, with no extracted labels or invented Sanskrit.
The 932 older glyph entries keep their IDs; seven new entries bring the total to
939. These are finite-resolution vector reconstructions for visual use.

## Drag layer order

Drag a layer button onto another layer button to swap their stacking positions.
Tabs, mixer rows and playlist clip rows follow the order. Layer IDs, content,
clips, automation targets, orbit links and audio-band source IDs stay attached to
the original layer. This changes Order values; it does not exchange asset banks.
Undo restores the order. The eight existing Order controls remain available.

## Type values

Double-click a custom knob or an embedded sigil slider to open numeric entry. Hover shows its formatted value.
Camera angles use degrees; positions use centered scene coordinates; line width
uses reference pixels; trace speed uses seconds per pass; depth layers use a count;
custom canvas width/height use pixels. Centered motion controls show zero at rest.
Other continuous controls use 0..1 and also accept a percent suffix (25% = 0.25).
Decimal comma input is accepted. Values outside the parameter range are clamped.
Host-facing parameter text and parsing now use matching units. Internal ranges,
IDs and saved raw values are unchanged. FL Studio's actual host UI needs a local
check; the native tests verify the parameter text/parse API and real entry dialog.

## Per-layer audio range and modulation

Select a layer and open **Audio**. Set Low cutoff, High cutoff, Sensitivity,
Attack and Release. A meter shows that band's peak-following envelope. Each of
the eight bands analyzes the same plugin input independently. This is analysis,
not an audible EQ; audio passes through unchanged. The lightweight analysis
filters have gradual edges rather than brick-wall frequency isolation.

- Enable **Use this band for built-in layer response** to replace that layer's
  broad bass/mid/high reactive inputs with its selected band envelope. Built-in
  amount sets the existing Response parameter. This option starts off to preserve
  previous projects' response behavior.
- Drag **L# ENV >** from beneath the preview onto a parameter, like an LFO source.
  Or right-click a parameter > Assign audio envelope > Audio L1..L8.
- The LFOs routing page now offers Audio L1..L8 alongside LFO 1..4. All sources
  share the existing 16 modulation route slots. Amount and Up / Down / Both use
  the existing modulation controls; audio assignments default to Up.
- Up uses zero offset in silence and increases with energy. Both spans below and
  above the base as the envelope goes from quiet to loud. Display motion never
  writes the base parameter. A badges identify audio assignments on knobs.

Band configurations and routes save with the project and support undo. Audio
bands can target another layer too. For example, set L1 to 40–150 Hz and route its
envelope to radius or brightness; set L2 to 3–8 kHz and route it to another layer's
tracer/glow. Start with small amounts. Native still previews use the current input
level; offline WAV-backed video/frame exports feed the same detectors from that
WAV. Silent exports naturally have no live-input energy. Live DAW automation is
not captured by offline export, as before.

## Centered defaults

New projects start with zero camera rotation/offsets, stopped rig/layer spin and
travel, and zero bend/twist. Usable lens/dolly/radius values remain. Existing saved
values are not reset on load. Camera and 3D expose **Zero / center** for camera
position/orientation. This does not disable active modulation or automation.

## Scanline spacing and thickness

Effects > Scanlines exposes amount, line spacing and dark-line width. Dimensions
use reference pixels at a 1080-pixel short edge; width stays below spacing. In
sharp live mode scanlines apply after native composition, preserving their native
pixel spacing. Amount retains LFO/audio/host automation. Spacing and thickness
are per-layer project settings without new host IDs.

## Ring waves

Depth > Waves adds amplitude, waves per ring, travel rate, phase and depth phase.
Zero amplitude preserves the original drawing. Radial waves affect depth-ring
points and the endpoints of their connecting strands. Locked center strokes stay
locked. Hold motion holds wave time. Wormhole's existing bend can add its own
motion; use Depth Charge for the simpler radial-wave view.

Wave settings save per layer. These new metadata controls do not have direct
LFO/audio/host routes; existing Bend, Twist, Pulse, Zoom and other parameter-bank
controls remain modulation targets. Light curtain/flow tools and whole-image
Warp are retained separately. No GPU requirement has been added. More geometry,
scanline work or dense layers can cost fps; export timing remains 60 fps.

## Validation

The new suite covers actual Sigil/None pixels and retained designs, chakra packs,
centered defaults, numeric host round trips, the real double-click value dialog,
actual layer-tab drop ordering, audio band isolation and unchanged samples,
modulation base/route recall, band configuration recall, compact panels, actual
wave geometry deformation and scanline thickness. The prior 26 native suites are
rerun. Windows x64 VST3/standalone are cross-built; FL Studio and Windows encoding
still need local runtime validation.
