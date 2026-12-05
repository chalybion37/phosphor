> **0.37 update:** Live/Output now have explicit 1080p/4K and selectable fps controls;
> user-facing video/animation/PNG-sequence exports use 60 fps. CPU Net/Ether/Curtain
> sources are in Depth > Fields / flows.... See OUTPUT-AND-FIELDS-GUIDE.md.

> **0.36 update:** For sharper previews and stage layouts, open Canvas > Quality /
> stage... and choose Native 1080p or Native 4K. New defaults use fixed Match canvas;
> older saved performance settings are retained. See LOOK-AND-STAGE-GUIDE.md for
> palettes, asset borders, motion holds and native stage / 8K offline canvas exports.

# Phosphor 0.35 — eight-layer live sets

## Build an hour or longer playlist

1. Open **Playlist** and click **1 hour**. This sets 01:00:00, fits the timeline,
   disables looping, and enables **Wall clock** timing.
2. For a longer set, use **Length: Seconds** and type a timecode into its numeric
   box: `01:30:00`, `02:00:00`, or up to `04:00:00`. Plain seconds also work.
3. Turn on the desired layers, then click **Fill to end**. Each enabled row receives
   a clip reaching the timeline end; the final clip on an existing row is extended.
4. Split your arrangement into scenes by adding/moving/resizing clips. The eight
   rows correspond to the eight layer tabs. The timeline supports 4,096 clips.
5. **View: Fit timeline** shows the entire set. The 4/8/16/32/64-bar views let you
   work closely; use the bottom horizontal slider to move through the arrangement.
   Long time-based views show a timecode ruler instead of overcrowded bar labels.
6. Use **Host** to follow the DAW. For an independent transport, turn off Project
   Grid and use **Play**. **Live** bypasses clip gating; it does not erase the set.

### Wall clock versus beat-based timing

With **Wall clock** enabled, set time follows host seconds when the DAW supplies
that position, or the independent preview's elapsed seconds. Changing BPM does
not stretch a one-hour timeline into a shorter/longer show. The timeline's beat
coordinates use the reference BPM captured when Wall clock is enabled. Existing
beat-oriented arrangements retain their previous timing when this option is off.

If a host supplies no seconds position, the preview clock is used as a fallback.
Host transport and Project Grid control whether manual seeking/preview is available.
A complete tempo-map authoring interface is not included.

## Run visuals behind a set

Insert Phosphor on a mixer route that receives the music you want it to analyze.
Open **Output**, move that separate window to the display/projector you want, and
press **F11** for fullscreen (Escape exits). Keep the plugin editor or standalone
application open; rendering runs on its own thread while you work elsewhere.
Closing the plugin editor also closes its owned Output window.

Use one or two expensive scenes at a time when practical; eight available rows do
not require eight scenes to render simultaneously. Clip gating, layer On/Solo,
opacity and crossfade groups let the set alternate between combinations.
Save the complete composition using the top **Save** action.

## Preview frame rate and resolution

Open **Canvas > Performance...**:

- Preview targets: 15, 24, 30, 50, 60, 90 and 120 fps.
- Automatic resolution uses the existing quality slider. Explicit short-side
  options are 360, 540, 720 and 1080 pixels. 1080 gives a Full HD frame for 16:9/9:16.
- Adaptive resolution reduces the preview size when a scene misses its frame budget.
  Disable it for a fixed requested resolution; the measured fps may then be lower.
- The panel reports measured fps and the actual frame dimensions. Output uses this
  live frame stream; it is separate from offline export settings.

The renderer is CPU based. These are frame-rate targets, not a guarantee that an
arbitrary eight-layer scene will run at 120 fps on every computer. Audio processing
and pass-through remain separate from video rendering.

## Export a long video

**Export MP4** offers 24/25/30/50/60 fps, landscape or vertical Full HD, and duration
up to four hours. Type the duration as timecode. Use the arrangement toggle to
include the playlist's clips/gaps, or disable it for continuous enabled layers.
A WAV soundtrack is optional; it is streamed, analyzed, trimmed/padded to the video.
The Windows encoder streams frames to disk rather than retaining the full set in RAM.
Long Full HD exports can be large and can take longer than real time.

An offline 60 fps export has 60 frames for each second of video even if rendering
those frames takes longer. It does not increase live preview performance. Windows
Media Foundation and FL Studio runtime behavior still need testing on your computer.

## Automation for a set

- **Lanes** displays editable parameter plots below the eight clip rows. Scroll
  vertically to reach them. The **Automation** view and parameter context menus
  retain the larger source-curve editor.
- In that editor, **Clip / Record...** names the lane, configures its clip start,
  duration, source loop and time scale, and arms it for recording.
- In the stacked timeline, drag an automation clip's header to move it; drag its
  edges to resize it. Double-click or right-click it to open the source editor.
- Point transform stretches/moves selected points, or the whole curve if none are
  selected. Repeat source pattern duplicates it along the arrangement.
- Arm lanes, then use **REC** and move their knobs. Armed host parameter changes are
  sampled at 20 Hz, snapped to the selected grid and simplified along straight runs.
  Recording produces absolute project-time curves and disables that lane's clip
  playback wrapper. Stop REC before exporting/reopening a take.
- There are 256 automation lanes and 16,384 points per lane. Reaching the recording
  limit stops the take with a message; existing points remain intact.
- Ring metadata scopes cover all eight layers, including shape/count, radius,
  spin, lotus, pattern, timing and appearance values. Discrete fields use hold
  interpolation. Section-count automation redistributes locked symbol bands.
- Right-click supported ring sliders to create a curve or lock that individual
  property during generation. Existing host LFO controls retain their badges/arcs.

## Remaining technical boundaries

The scoped construction, grouping, satellite, procedural geometry, automation and
asset export tools are implemented as native Phosphor features. They do not embed
Magic Circle Generator or Sigil Loom, and no exact third-party feature parity is
claimed. The complete feature matrix is in AUTOMATION-AND-SIGIL-ROADMAP.md.

Typography uses native installed fonts/metrics/kerning and stores vector outlines;
complex-script shaping depends on the native font/platform. Morphs require matching
segment/ring topology. Light shafts are a screen-space scattering approximation,
not depth-aware volumetric ray marching. Asset animations are limited to ten
seconds/600 frames; use MP4 for long sets. WebM requires an optional FFmpeg executable.
