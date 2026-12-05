PHOSPHOR SUITE 0.31.0 — LFO NOTIFIERS, DIRECTION & PLAYLIST PARAMETER CUES
Windows x64 experimental VST3 + standalone

INSTALL
Close FL Studio. Replace the entire PhosphorSuite.vst3 folder in
C:\Program Files\Common Files\VST3 with Plugin/PhosphorSuite.vst3.
Preserve Contents/x86_64-win. Reopen/rescan FL Studio.
Standalone/PhosphorSuite.exe and full SourceProject are included.
Audio passes through unchanged. Keep a backup of existing projects.

LFO ASSIGNMENTS ON LAYER KNOBS
Drag an LFO chip onto a knob to assign it and open its assignment editor.
Assigned knobs have colored source-number badges, range arcs and a moving dot.
Click the badge, or right-click > Edit LFO assignments, to edit each route.
Up only travels from the base value toward higher values; Down only travels
from the base toward lower values; Both directions travels above and below it.
Amount sets the distance from the base, clipped at the parameter's limits.
Each assignment has its own mode/amount. Zero-amount routes retain their badge.
Multiple sources show separate colored arcs/numbers. Remove deletes a route.
The LFOs matrix also has explicit direction choices. Signed legacy routes and
existing host depth automation retain their saved behavior. 16 routes total.
Right-click retains FL Studio / host mapping in its submenu.

PLAYLIST PARAMETER CUES
Playlist > Parameter cues opens a saved event editor. Select Global/main or
Layer 1-4, select a parameter, enter At bar and Set value, then Add cue.
For feedback after four full bars: Layer 1 > Feedback On > At bar 5 > On.
At bar 4 means the START of the fourth bar (three full bars elapsed).
Add another cue with Off at a later bar to turn it off again.
Cues hold values until the next cue on that target. Before the first cue,
the base value captured when creating that target's cues is used. Backward
seeking and looping re-evaluate the timeline instead of leaving stale switches.
Cues override the final value of the targeted parameter while Arrange is on,
including LFO modulation on that same target; other routes continue normally.
Base knobs and host automation are not written during playback.
The list lets you select/update/delete a cue. New starts another event.
Amber flags in the playlist cue strip open their events. Click an empty area
of the cue strip to open the editor. Right-click a parameter > Cue this
parameter in playlist opens the editor with that target selected.
Cues save in .phosphor and support Undo/Redo. Timing follows project tempo and
meter. Preview, host playback and MP4 with Use playlist arrangement apply them.
Continuous export with arrangement disabled bypasses cues. There are 128 cues.
They are step events, not a drawn automation curve or live gesture recording.
Example/Parameter-Cue-Test.mp4 shows a layer switching on at one second.

DRAWING REVEAL IN EXPORTED VIDEO
Export MP4 > Drawing reveal defaults to Trace from start - fit video. The drawing
reveals over 90 percent of the video, leaving the final tenth fully revealed.
Trace from start - current speed uses each layer's existing tracing rate.
Keep current trace state preserves the saved reveal settings instead.
Restart modes clear Freeze only in the export copy and restart each layer's
tracing, including captured clip looks. Original project settings stay unchanged.
Hold motion holds depth movement while drawing can continue to trace.
Offline export advances the playlist even when preview uses a manual seek clock.
Trace drawing also releases Freeze so the live reveal can actually run.
Previews/Phosphor-Rendered-Trace-Progress.png shows decoded start/middle/end frames
from Example/Tracing-Render-Test.mp4, a real vertical 1080p multilayer render.

OUROBOROS
Sigils > select Ring 1-5 > shape dropdown > Ouroboros adds a snake eating its tail.
Its outlined body, head, eye and tapered tail turn with the band's symbols,
sections, inner connections and 3D pole. Band gap adjusts body thickness.
The body is continuous and has its own two boundaries; Double border is disabled.
Depth / 3D > Geometry library > Ouroboros ring also adds it as world geometry.

EXPLICIT MP4 EXPORT / OPTIONAL SOUNDTRACK
The top button is now Export MP4. Choose landscape 1920x1080 or vertical
1080x1920, set 1-60 seconds, then click Export MP4... and save a NEW .mp4 file.
A WAV is OPTIONAL: Add WAV soundtrack opens an INPUT picker for music; it is
never the video output format. Leave it empty for a silent video. An optional
soundtrack is trimmed or padded with silence to the selected video duration.
Use playlist arrangement renders arranged clips, including intentional gaps.
Turn it off for continuous enabled layers. Live DAW automation/knob moves are
not recorded; this exports the current setup and internal animations.
Frames retains the old lossless PNG/WAV-input workflow and is separate from MP4.
If you still see the old WAV-only workflow, check that the plugin HEADER says
0.31.0. Close FL Studio before replacing the complete VST3 folder from this ZIP;
multiple installed copies can leave the host loading an older binary.

ONE-MINUTE PLAYLIST
In Playlist, click 60 seconds. This selects Length: Seconds, disables looping,
fits the full minute in view and extends clips that ended at the old timeline end.
Click Fill to end to extend the final clip in each enabled lane to the new end;
an empty enabled lane receives a full-length clip. Earlier clips/gaps stay intact.
Length: Seconds accepts 1-60 seconds. Length: Bars retains the original bar-based
mode for old projects. View: Fit timeline shows the whole length; View: 16 bars
only zooms the viewport and does not limit the run to 16 bars.
Seconds mode follows project tempo/meter and retains real duration when tempo
changes. Length/view changes save/recall and support Undo/Redo.
With Loop off, standalone playlist preview stops and holds at the end. Host mode
follows the DAW transport. Start the host at the intended beginning of the clips.

LINK / UNLINK ALL ORBITS
Camera and 3D now have Link all orbits and Unlink all buttons.
Link all makes the 3D layers follow the selected layer's current orbit source,
sharing pitch, yaw, roll, spin and orbit phase even at different layer speeds.
Link all also enables each layer's own 3D camera.
Unlink all copies the current orientation and preserves each layer's phase at
that moment; subsequent motion is independent again. Undo/Redo is supported.
Orbit follows still permits individual per-layer links. Own XYZ position,
dolly/FOV and geometry remain per-layer. Video layers are flat 2D layers and
use the Mixer placement controls; they are not orbiting 3D planes.

IMPORT VIDEO AS A LAYER
Select a layer tab, click Media, then Import / relink video... . Choose a local
MP4, MOV, AVI or M4V (H.264 MP4 is the most portable choice). It becomes the
selected layer's source. Other layers and the selected layer's saved geometry
settings are retained. Remove video restores its geometry. Import/removal can
be undone. Loop, speed, trim start/end, Cover/Contain/Stretch and opacity are
in Media; blend/order/mask/position/scale remain in Mixer/Layout.
Video appears in live preview, PNG, frame export and MP4. With clip retriggering,
playback starts from the clip start. Video files stay LINKED, not embedded; keep
them at their saved location or relink them in Media. Their audio is ignored;
use the optional Export MP4 soundtrack for music.
Example/Video-Layer-Test.mp4 is a small synthetic clip you can import to test.

BAND SHAPES AND INNER CONNECTIONS
In Sigils, select Ring 1-5 in the right-hand inspector. The adjacent dropdown
chooses Circle, Square, Triangle or Ouroboros. Borders, section dividers and attached
symbols follow the selected perimeter. Square/triangle glyphs follow the edges.
Click Shape / pole... above the canvas. In Shapes, select an inner connection
count from 3 to 9. Step 1 connects neighboring points into a polygon; larger
steps create stars or interlocking polygons, with exactly that many lines.
Inner start angle moves the connection points around the selected perimeter.
The border, inner lines and inscriptions belong to the same band and turn
as one object. One symbol / section keeps one glyph in each section.
Changing Sections redistributes a locked band. Drops replace a locked section;
unlock before freely moving/deleting individual ring symbols.

ROTATION POLES
Shape / pole... > Rotation pole selects Z (face spin), X, Y or Custom tilt.
Custom axis azimuth/elevation set a tilted pole. Pivot X/Y/Z move its origin.
Pole start tilt sets a static starting pose, including when spin is stopped.
Each band retains its own pole and pivot. Reset pole restores centered Z spin.
Band spins still use the existing project-bar spin controls/host automation.
Sync all ring spins shares Ring 1's phase/rate while retaining each band's own
axis/pivot/starting pose. Turn sync off for separate speeds and directions.
The canvas shows a front projection and a cyan editing guide for tilted/moved
poles. Output shows the actual 3D camera projection. Near edge-on poles can make
a band look like a line; use Pole start tilt or Reset pole to face it forward.
Locked symbols remain centered. Attached free glyphs can be dragged along the
perimeter except when its front projection is exactly edge-on.
SVG stores the front projection; use a preset/MP4 to retain or show true 3D motion.

EGYPTIAN REFERENCE SET
The supplied 14-by-14 reference replaces the Egyptian palette with 196 stamps.
Source fills, stroke weight, holes and proportions are retained; white background
is removed. Names use reference row/column positions, not invented translations.
Existing 36 Egyptian catalog slots retain their IDs; 160 additional slots append.
Other symbol families/catalog identities and 1328 host parameter IDs are retained.
Source crops and their reference-position manifest are in SourceProject/Assets.
The extraction helper is in SourceProject/tools. Contact sheet is in Previews.

GEOMETRY LIBRARY
Depth or 3D > Geometry library adds Reference casting circle, Tetrahedron, Cube,
Octahedron, Dodecahedron, Icosahedron and Ouroboros ring. The circle preserves the supplied
reference as source-ink geometry, including its lettering; it is not re-typeset
or reinterpreted. It is a flat design that can be rotated/placed in 3D.
All five solids are actual 3D vertices/edges, not flat raster illustrations.
Use camera pitch/yaw/orbit, geometry radius, depth layers and spacing as usual.
Library selection is independent per layer and does not create/erase a sigil.
Depth geometry inside Sigils keeps that layer's world geometry alongside its
sigil. Depth copies repeats the sigil itself through depth. Both can coexist.
Choose Built-in geometry to return to the original geometry list. Changing the
original Geometry dropdown also returns to built-in shapes.
Shape/pole/library choices save in the preset; existing host parameter IDs/order
stay unchanged. New shape/pole/library choices do not add host automation IDs.

VISIBLE IMAGE IMPORT / OUTLINE TRACING
Sigils > Import image / SVG is now at the top left. Choose PNG, JPG/JPEG, BMP or
SVG. No scrolling is needed for import, image tracing mode, background tolerance,
Retrace image, Trace drawing or Show all at laptop/default window sizes.
Raster imports default to Trace: Outline. Centerline thins into stroke paths;
Original ink keeps the source envelope. This choice is separate from the design's
Original ink / Fine line / brush style and does not change the symbol brush.
Switching tracing modes retraces a selected raster without adding a duplicate.
After changing Background tolerance, click Retrace image. The original image
remains embedded for later retracing; imports do not edit source files.
Trace drawing starts the animated reveal. Show all displays the complete design.
This is contrast/transparency-based vector tracing, not semantic photo cutout.
High-contrast logos, line drawings and transparent PNGs are the easiest inputs.
SVG imports retain vector paths. Clear sigil clears only this layer's design;
Undo restores it. Other layers and world geometry stay independent.

SLOW TRACING AND DIRECT 1080p VIDEO
Trace speed spans 1 second to 10 minutes per pass at base speed. Turn it LEFT to
slow down; hover for seconds per pass. Layer speed/project clock affect timing.
Click Export MP4 for direct H.264/AAC video using Windows Media Foundation.
The native Windows export requires no FFmpeg script or separate installation.
Existing output filenames are preserved; cancellation removes partial files.
The selected 1-60 second duration determines length. Internal animation, tracing,
LFOs, layers and optional video sources are rendered with captured tempo/meter.
The optional WAV is resampled to stereo 48k AAC. Export is 30fps/20Mbps H.264
with 192kbps AAC; frame orientation preserves canvas aspect with bars if needed.

VALIDATION / LIMITS
Windows x64 VST3/standalone cross-builds passed. Native --depth021, --studio022,
--ink023, --rings024, --rings025, --video026, --image027, --rings028, --export029, --video-layer029, --trace030 and --cues031 passed. The trace test exports an actual
30-frame 1080x1920 MP4 and compares decoded first/middle/final frame contents.
Checks cover old audio/IDs, drawing/dragging/undo, outline import and source
preservation, reference crops, exact polygon edges and connection counts, true
3D pole/pivot transforms, Z-aware trace/tiling caches, real 3D rendering, solid
edge topology/camera response, save/recall, compact UI and full-HD video/audio.
The video harness uses FFmpeg. Windows Media Foundation encoding, native Windows
file dialogs, FL Studio host menus, hardware and performance need local checks.
Standalone renderer checks also passed. See validation.txt and build logs.
Historical smoke-test names/descriptions are retained for continuity; the current
Egyptian collection is the new 196-stamp reference set described above.
Fonts/dependencies retain their licenses. Abres includes supplied noncommercial
terms. See Licenses before redistribution.
