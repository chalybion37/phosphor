# Phosphor 0.38 — sharp live rendering and a compact workspace

## What changed, and why 0.37 could slow down

The earlier quality updates moved live rendering from a small adaptive buffer to
actual Full HD / UHD while leaving expensive glow, history, grading and compositing
work at full pixel resolution. The requested fps was a target, not achieved fps.
A representative 0.37 depth scene reproduced approximately 2.8 fps at 1080p on the
test host. This was a performance regression, not evidence that a 30 fps target
was being honored. Legacy quality controls were also easy to confuse with named
resolution presets.

0.38 introduces **Sharp vector live**. Vector lines are drawn at the selected
1080p/4K canvas resolution; soft glow/history effects use a separately selected
buffer. The native lines are not just an enlargement of that effect image.
The software rasterizer, common color-processing path, glow and single-layer
compositing have also been optimized. No GPU requirement has been introduced.

Open **Canvas > Quality / stage...**:

1. Select **1080p - live + Output** and your desired fps target.
2. Enable **Sharp vector live** (the new default).
3. Start with **360p effects**. Increase the effect-buffer size if your scene can
   afford it. This changes soft effects, while fresh vector lines remain native.
4. The main header now shows actual canvas dimensions, measured fps, requested fps
   and the active sharp/full-pixel path. Do not infer resolution from window size.

Spatial RGB separation, displacement, glitch or mirror effects use the full-pixel
path so unwarped vector strokes aren't incorrectly overlaid. Those effects can
still be expensive. The sharp live path approximates effect treatment and batches
stroke widths to subpixel precision; use the full-pixel path to review the offline
look. Imported image/video detail is limited by its source and is not reconstructed.

Offline MP4/PNG frame rendering retains the native full-pixel geometry path. Video
and frame sequences remain 60 fps. Direct MP4 still avoids individual PNG writes.
The optimized glow is a soft effect and does not reduce native line resolution.
Live and offline antialiasing/effects are not guaranteed to be pixel-identical.

Sharper lines do not make every dense eight-layer 4K scene run at 30/60 fps. The
included benchmark records the actual representative timings on the test host;
Windows/FL Studio performance must still be checked locally. Use 1080p, fewer
simultaneous expensive layers and a lighter effect buffer for heavier sets.

## Fields are now directly discoverable

**Fields** is a permanent shortcut in the main navigation. **Depth** also retains
**Fields / flows...** beside the palette control. Both open the actual CPU field
panel. Their visibility is checked at compact 900×648 and normal editor sizes.
The Output window title now includes **0.38.0**, making the loaded build easier
to identify. Close FL Studio before replacing the complete VST3 folder.

## Knob movement follows attached LFOs

The knob display previously sampled completed video frames. A slow renderer could
make a periodic LFO appear stationary through undersampling. The UI now evaluates
its display values on the audio/transport clock independently of video publication.
Only assigned modulation moves the display pointer; unassigned knobs stay at their
base values. Dragging still edits the base value and doesn't record display motion
back into the parameter. Existing routing, direction choices and host IDs remain.
The UI no longer repaints the large preview repeatedly when no new frame exists.

## Compact controls and less scrolling

- Rotary labels sit beneath their knobs, within subtle control cards.
- Layer On, Solo and Opacity are in a compact strip beneath the preview.
- Depth has **Form / size**, **Motion** and **Tracing** sections.
- Effects has **Color / distortion** and **Trails / feedback** sections.
- Inspector controls fit within the page at the supported minimum editor size.
- The mixer now has eight distinct compact rows; the old four-column positioning
  could overlap controls from the added layers.

Layer switching must remain read-only. Status attachments are detached before
rebinding them, so selecting another layer cannot copy a button/opacity value into
the previously selected layer. That invariant is covered by the existing suite.
The existing three-column sigil workspace and builder dialogs remain available.

## Playlist zoom

- **+ / - / Fit** buttons are beside the playlist ruler.
- **Ctrl + mouse wheel** zooms around the cursor position.
- **+ / = / -** keys zoom when the playlist has keyboard focus.
- The existing View menu and bottom horizontal scroll slider remain available.
- Zoom changes the visible range, not clip positions, lengths, automation or the
  total set duration. Fit shows the complete arrangement again.
- Stacked automation plots follow the same visible range.

The zoomed range is session UI state; the arrangement itself continues to save
normally. The separate large automation editor retains its own zoom controls.

## Validation

The new checks cover native line resolution versus an enlarged low-resolution
image, full-pixel fallback for spatial effects, tone lookup accuracy, real Fields
shortcut opening, real LFO-linked page knobs while video is stopped, stationary
unassigned controls, labels/layout at compact and normal sizes, distinct mixer rows,
and anchored wheel/button zoom without arrangement-length changes. Prior media,
tracing, automation, sigil, export and layer-selection suites are rerun. Windows
builds are cross-compiled; the tests do not replace local FL Studio validation.
