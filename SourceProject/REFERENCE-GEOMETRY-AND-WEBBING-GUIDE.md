# Phosphor 0.41 — all reference drawings and webbing amount

## Geometry library

Depth > Geometry library (also available in 3D) now includes all 17 drawings
from the supplied sheets: five flat Platonic diagrams and twelve circular
geometric designs. Their centerline vectors are reconstructed from the reference
art, with fitted straight/curved paths; this is a finite-resolution reconstruction, not an exact source SVG.
Dotted/dashed circles remain disconnected strokes. Captions and surrounding
background are not geometry. All new drawings are flat with zero internal Z.
The camera may still rotate their plane and depth-copy the drawing.

The new entries are Reference tetrahedron/cube/octahedron/dodecahedron/icosahedron
and Circle 01 through Circle 12, ordered left to right, top to bottom in the sheet.
There are 30 geometry-library entries in total. The previous 13 entries keep their
indices; original 3D solids, earlier 2D projections, casting circle and snake remain.
This adds Depth geometry options; the separate sigil glyph catalogue is unchanged.

## Connections is back on Depth

Depth > Form / size now has **Connections / webbing**, in the Structure group.
Depth > Connections groups Webbing amount, Pattern, Repeats, Motif width and
Brightness together inline. The 3D Connection design... shortcut opens this same
Depth section. The same amount host parameter also remains on 3D.
It retains LFO and automation assignments. No host IDs have been added or moved.

The prior code used a nearly fixed attachment count and multiplied connector
brightness by this parameter. It now controls geometry: zero produces no links,
and raising it adds evenly spaced links along the drawing's positive ink paths,
up to 64 attachments per adjacent depth-copy pair. Disconnected pen-up movements
and negative engraved shadow strokes are not attachment paths. As before, links
require neighboring depth copies and full reveal; one ring has nothing to connect.
Increasing depth layers multiplies the number of neighboring pairs.

Use **Depth > Connections > Brightness** to change connection light output
separately. Pattern, repeats, width and brightness save per layer with undo/recall;
these metadata controls do not have host/LFO IDs. Webbing amount retains the old
portalConnect ID. Existing saved amounts now produce density rather than the
previous brightness behavior, so earlier looks can change intentionally.
The seven decorative patterns remain available with their fixed detail budget.

## Dark strokes over glow

The sharp live compositor previously painted positive dim cores opaquely over
existing glow. A weak connection could therefore look like a dark cut before it
became bright enough. Emissive-only native vector layers now use screen light
blending, so adding a positive core cannot darken an existing RGB channel.
Layers containing explicit negative engraving/shadow ink retain their signed-ink
compositor. Connection emission no longer inherits an engraved stroke's negative
opacity. Separate brightness and geometric density also remove the old implicit
fade from the amount knob. Offline full-pixel rendering keeps its additive path.
This corrects a reproduced mechanism; the user's exact project is not included.

## Performance and validation

Native line light blending adds a native-resolution mask/composite pass. More
webbing adds geometry. Choose an amount appropriate to the scene; no universal
frame-rate guarantee is made. The 360p glow/trails setting remains a separate
quality/speed tradeoff, unchanged by this update. Video exports remain 60 fps.

New checks cover all 17 flat drawings, stable library choices and recall, Depth
visibility, monotonic actual emitted connection counts, separate brightness,
positive dim cores preserving underlying glow, and intentional negative shadows.
The prior 25 native suites are rerun. Windows x64 VST3 and standalone are
cross-built; actual FL Studio/Windows driver behavior still needs local checking.
