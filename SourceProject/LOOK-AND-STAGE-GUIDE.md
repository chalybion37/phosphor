> **0.37 update:** Live/Output now have explicit 1080p/4K and selectable fps controls;
> user-facing video/animation/PNG-sequence exports use 60 fps. CPU Net/Ether/Curtain
> sources are in Depth > Fields / flows.... See OUTPUT-AND-FIELDS-GUIDE.md.

# Phosphor 0.36 — local looks, stage quality and motion holds

## Palette and asset borders

Open **Sigils > Look / assets...**, or **Depth / Color > Palette / borders...**.
The controls belong to the selected layer; the title also identifies the selected ring.

**Palette** provides three, four or five RGB colors. Click a color swatch for a picker,
or enter `#RRGGBB` and press Enter. Enable **Use local sigil palette**. Choose one
slot per ring, alternating sections, or an angular gradient. Select the ring in the
main inspector before opening the panel to change its slot. The center has its own
slot. An explicit older Ring Hue override still takes priority; selecting a palette
slot clears that override for the selected ring.

**Use palette on depth geometry** independently colors the repeated depth shapes,
either cycling colors per copy or grading from front to back. Local hues bypass the
global palette-spread compression; global exposure, saturation and bloom still apply.
This is vector color control, not recoloring of uploaded image/video pixels.

**Asset borders** provides continuous outline, assets only, or outline plus assets.
Choose beads, diamonds, triangles, stars, or embedded captured artwork. Capture the
current mixed symbol picks, or a selected placed/custom glyph, for the selected ring.
Adjust count (3–256), size, angle and upright orientation. Polygon/circle boundaries,
double-border spacing and ring rotation poles remain available. Captured glyph paths
are embedded in the composition; changing the palette picks later doesn't replace them.
The existing 64,000-segment budget still applies, especially with detailed ink assets.

Local colors are carried through the editor, live compositor, PNG, SVG, animated
assets, tiling and tracing. Colors can mix where glowing strokes overlap.

## Stop selected motion

The top **Hold layer** button works on the selected layer. Its state is also in
**Look / assets > Center / holds**. Holding freezes that layer's rendered source
pixels while other layers continue. Playlist gating and final mixing still apply:
a held layer outside its clip remains hidden; mute/solo and blending still work.
Release resumes its animation clock with the paused time removed.
A live hold's exact feedback/image-history pixels remain in memory; reopening a
saved project reconstructs the saved held time/settings rather than storing a huge
raster snapshot. A held imported video still requires its original linked file.

**Hold selected ring now** captures that ring's current spin/reveal/pulse clock.
**Release selected ring** continues its clock from the captured pose. Ring-local
holds do not freeze parent camera, group/layer placement, or other rings. This lets
you stop one band while the composition continues to orbit. Changing the underlying
animation settings while held can intentionally change its appearance.

**Lock unattached center artwork spin** prevents the depth rig's in-plane rotation
from spinning free center glyphs/drawings. Attach an item to a ring when it should
follow that ring. Camera orbit/perspective and parent layer transforms still apply;
this is a rotation lock in the design, not a screen-pinned overlay.

For scheduled holds, use either **Automate selected ring Hold / Release** or
**Automate this layer Hold / Release**, then edit the stepped playlist plot:
`0` releases, `1` holds. Ring curves integrate paused time, including looped and
stretched clips, so seeking back evaluates the same ring clock. Use a point at the
start with value 0, a point at four bars with 1, and a later point with 0 to pause
and resume. Layer-wide holds use ring scope 1's `Hold / release entire layer` target.

## Sharp preview and output

Open **Canvas > Quality / stage...**. New defaults use **Match canvas** with adaptive
resolution disabled. Existing compositions retain explicitly saved performance
settings, so choose **Native 1080p** to switch an older low-resolution project.

- **Match canvas** renders the selected canvas dimensions, capped at a 3840-pixel
  long edge for live rendering. It doesn't divide resolution by active layer count.
- Explicit short-side options range from 360 to 2160 pixels.
- **Allow adaptive resolution** is optional; enable it when frame rate matters more
  than fixed resolution. Disable it to hold the requested resolution.
- Read the actual live dimensions and measured fps in the panel. The Output window
  uses this same live stream. A larger window alone doesn't increase pixel resolution.
- Preview fps remains independent of offline export fps. A high target cannot make
  a CPU-bound scene render faster; 4K with eight expensive layers can be demanding.

Stage choices: 16:9, 9:16, 1:1, 4:3, 16:10, 21:9, 32:9 dual-wide and 48:9 triple-wide.
Native 1080p / 4K / 8K buttons scale the chosen aspect. Wide canvases preserve aspect
and cap at 8192 pixels on the long edge. The existing legacy Canvas aspect control
remains for compatibility; stage presets override it while enabled.

**Export MP4 > Native stage canvas** exports the actual canvas dimensions, including
wide stage layouts. The older Full HD landscape/vertical choices remain. Native 8K
is an offline option, not a promise of real-time 8K inside FL Studio. Large canvases
need substantial RAM, disk space and rendering time; installed Windows encoders may
reject unsupported dimensions. Use PNG/Frames if the installed encoder cannot accept
that canvas. 8K encoding and real-time 4K throughput are not certified by the tests.

## LFO movement and organization

LFO-linked rotary pointers and linear thumbs now show the evaluated modulation
position. The numeric/base value stays editable and is not written back by the
animation. The colored assignment badges and range arcs remain available; while
dragging a knob, its pointer shows the base value you are editing.

The layout keeps symbols at left, the design in the middle, and ring controls at
right. **Build / motion...** contains construction/generation/library/export tasks;
**Ring design...** contains outline/lotus/decor/poles; **Look / assets...** contains
local palette, asset borders and motion holds. Quality/stage controls live under
Canvas. This is an incremental organization improvement, not a complete GUI redesign.

The eight layers, four-hour playlists, automation plots, earlier symbol packs,
media import, geometry tools and v0.35 workflows remain. Original 2300 host parameter
IDs/order are unchanged; new settings and hold targets are saved as project metadata.
