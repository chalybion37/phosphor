> **0.37 update:** Live/Output now have explicit 1080p/4K and selectable fps controls;
> user-facing video/animation/PNG-sequence exports use 60 fps. CPU Net/Ether/Curtain
> sources are in Depth > Fields / flows.... See OUTPUT-AND-FIELDS-GUIDE.md.

# Version 0.36 additions

See LOOK-AND-STAGE-GUIDE.md for local 3–5 RGB palettes (sigils and depth), asset-built
borders, center spin lock, ring/layer holds and hold automation, animated LFO pointers,
fixed-resolution preview controls, stage aspect presets and native stage MP4 export.
The 2300 host IDs/order remain unchanged. 8K canvas sizing is supported offline;
8K encoder support and live 4K throughput depend on the machine and are not certified.

The retained 0.35 construction/automation expansion audit follows.

# Phosphor expansion status — 0.35.0

0.35 implements the remaining practical construction, automation and asset-export
work from the agreed expansion, plus eight layers and long-set playback. The table
below describes the actual native implementation and its boundaries. It is not a
claim that third-party applications have been embedded or reproduced feature for feature.

| Area | Implemented |
| --- | --- |
| Layers | Eight independent layer banks, tabs, mixer controls, playlist rows, media slots, render histories and linkable orbits. Original 1,328 host IDs/order retained; 972 append for a total of 2,300. |
| Long sets | Timecode entry and timelines up to four hours, one-hour action, wall-clock option, 4,096 clips, fit/zoom/scroll and indexed clip lookup. Host and independent preview clocks. |
| Preview / output | 15–120 fps targets; measured fps/dimensions; automatic or explicit live frame sizes up to Full HD; adaptive resolution. Offline MP4 at 24/25/30/50/60 fps up to four hours. |
| Symbols | Existing Egyptian, alchemical, planetary, zodiac, Elven, Sanskrit and geometry sets retained. All 64 vector hexagrams, 24 caption-free Reiki reference stamps and 25 cuneiform reference stamps. 932 catalogue entries, unchanged original ink/IDs. |
| Ring construction | 16 bands, circle/square/triangle/Ouroboros/lotus, paired borders, spacing, sections/dividers, locked symbol counts, inner polygons/stars and nine decoration families. |
| Generation | Seeds, four style algorithms, mutation strength, all/selected-ring scope, whole-ring/category locks and individual generated-property locks from supported slider menus. |
| Symbol workflows | Search, all-pack/favorite filters, mixed picks, saved mixes, cycle/random/every-selected-once fills, one-of-each Fill 64. |
| Glyph editing | Import/raster trace/freehand, reusable saved glyphs, library import/export, joined-node dragging, node insertion/deletion and path extension. Existing placements retain embedded copies. |
| Inscriptions | Font selection, native advances/kerning, character outlines, size/spacing/direction/orientation; project embeds the outlines. Native shaping limitations below. |
| Ring/group management | Duplicate, reorder, hide/delete; eight ring groups with shared parent position/scale/spin and group generation locks. |
| Presets | Named whole-sigil, ring and group presets; in-project browser and file import/export. Group apply preserves unrelated rings; complete compositions use existing top-level Save/Load. |
| Timing | Independent start/draw/hold/fade/phase/loop, stroke/fade/grow/sweep, smooth loop seams, animated lotus opening, together/sequential reveal actions. |
| Procedural geometry | Interlaced knots with underpass gaps, guilloche, rosettes, spirals, branches, node constellations, number-grid paths, stepped mandala frames, real-Z armillary rings and animated tendrils. |
| Nested designs | Embedded snapshots with 1–16 children, independent scale/spin/orbit, alternate reflection, attach/unlink parent rings, embedded ring motion/style; compatible-topology morph targets. |
| Appearance | Per-ring color, opacity, stroke and emission; directional offset engraving/shadow, crescent clipping and animated coordinate noise. Optional screen-space light shafts. |
| Automation plots | Linear/smooth/hold, handles, numeric points, multi-select, copy/paste/invert, expanded presets, zoom/scroll, relative mode, bypass and unchanged base values. |
| Automation arrangement | Stacked editable plots below clips, named/searchable targets, movable/resizable/loopable automation clips, point time stretching, pattern repetition and armed-parameter recording/simplification. |
| Ring automation | Virtual metadata targets for all eight layers; continuous and discrete fields; compiled sampling; locked-count redistribution. These do not add host IDs. |
| Still / vector export | Transparent whole/band PNG up to 8K, fitted static SVG with color/alpha, isolated ring/group PNG batches with common registration. Existing composited PNG and full-canvas frames remain. |
| Animation assets | Transparent PNG sequence, spritesheet PNG + JSON rectangles/times, built-in looping GIF, optional FFmpeg VP9 WebM, sampled animated SVG and progressive luminance reveal masks. |
| Compatibility | Original glyphs, host ID prefix, imported media, LFOs, audio pass-through, undo/redo, project recall and earlier tracing/MP4 workflows retained. |

## Boundaries and conditions

- **Live performance:** CPU rendering; selected preview fps is a target. Adaptive
  resolution can lower frame size. High-resolution offline video is independent.
  Rendering eight complex Full HD scenes at 120 fps is not guaranteed.
- **Long-set validation:** sampled seeks/frames across four hours, late clip lookup,
  state recall and real 60 fps MP4 decoding/probing. This is not a four-hour physical
  performance soak in FL Studio. Windows native encoding/device behavior remains local.
- **Timing:** wall-clock mode captures a reference tempo for timeline coordinates and
  follows host seconds or preview elapsed seconds. Beat mode retains earlier behavior.
  There is no complete tempo-map authoring editor.
- **Typography:** native font advances/kerning and outlines are used. Advanced
  contextual shaping/ligatures depend on the native font/platform; a separate
  cross-platform shaping engine is not bundled. Symbols remain visual-only.
- **Morphing:** snapshots need matching segment/ring topology. Arbitrary unrelated
  glyphs/meshes are not automatically correspondence-matched.
- **Light/shadow:** engraving is a local offset dark stroke; emission feeds the layer
  bloom. Light shafts are quarter-resolution screen-space scattering and lack a
  true volumetric/depth buffer or physically correct occlusion.
- **Construction budgets:** 512 placed items and 64,000 visible segments per design;
  16 bands; eight nested snapshots with up to 16 children each. Budgeted complex
  designs can be truncated. Every-once ring fills support at most 64 picks.
- **Automation budgets:** 256 lanes, 16,384 points each. The recorder runs at 20 Hz
  and simplifies straight runs. It stops/preserves the take if a lane fills.
- **Asset budgets:** ten seconds/600 frames, 64–1024-pixel asset frames; GIF up to
  50 fps; spritesheets up to 8192 square; animated SVG up to 12,000 visible segments
  per frame and 64 MB. Long shows use MP4. Whole/band still PNG reaches 8K separately.
- **Optional encoder:** WebM needs an FFmpeg executable with VP9 support. PNG, GIF,
  SVG, spritesheets and Windows MP4 do not require it. It is not bundled.
- **Flat exports:** sigil asset exports preserve evaluated vector geometry/style;
  they do not capture other scene layers, perspective, feedback or composition bloom.
  Use the composited PNG/Frames/MP4 workflow for the complete scene.
- **Old normalized choice automation:** expanding stack-order/orbit-follow choices
  from four to eight preserves IDs and saved raw values; existing DAW automation
  using normalized choice positions may need review. New layers default Off.

## Earlier deliveries retained

0.32: parameter automation plots and cue migration. 0.33: new symbol packs, static
lotus and decorations. 0.34: generation, 16 bands, text/glyph library, ring motion,
static PNG and fitted SVG. 0.35 completes the practical expansion above and adds
long-form live-set controls. See LIVE-SET-GUIDE.md for setup and navigation.
