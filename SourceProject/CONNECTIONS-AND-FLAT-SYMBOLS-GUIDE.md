# Phosphor 0.40 — connection designs and flat Platonic symbols

## Decorated connections

Open **3D > Connection design...** next to the orbit-link buttons.
Choose Plain lines, Dashed, Diamond chain, Beads, Zigzag, Braided or Star charms.
Connections controls brightness using the same existing parameter as the 3D page;
raise it to see the links. Repeats ranges from 1 to 8. Motif width sets the lateral
size of decorations. The panel includes a flat pattern swatch.

Patterns connect neighboring depth copies in world space. Camera/orbit movement
projects them with the rings. At least two depth copies and full trace reveal
are needed, as with the existing connectors. A sigil needs Depth copies enabled
to connect its repeated design. This feature decorates existing connections;
it does not place arbitrary uploaded images or glyph-library assets on them.

Plain lines is the default, preserving old projects. Pattern/repeats/width are
per-layer project settings with undo/redo and save/recall. Connections retains
host automation and LFO support. Pattern/repeats/width have no new host/LFO IDs.
Decoration detail has a fixed 4,096-segment budget per portal render; remaining
connections fall back to plain lines. Increasing decoration detail can cost fps.

## Flat Platonic geometry

In **Depth > Geometry library**, or the same selector on **3D**, select one of:
Tetrahedron / 2D symbol, Cube / 2D symbol, Octahedron / 2D symbol,
Dodecahedron / 2D symbol, or Icosahedron / 2D symbol.
These are fixed wireframe projections with zero internal Z depth. They can still
be moved as flat planes by the scene camera. The original five choices now say
/ 3D; their saved indices and actual 3D meshes remain unchanged. Ouroboros and the
reference casting circle keep their previous indices. Existing flat glyph/ink
symbols in the sigil browser are unchanged.

## What 360p effects means

Sharp-vector live rendering draws fresh vector cores at the selected native
canvas resolution. Glow/trails use the separately selected effect buffer, which
is enlarged for display. At 360p those soft effects can look noticeably soft.
The selector now explicitly says **glow / trails**, with speed/detail labels.
Use **Canvas > Quality / stage... > 720p or 1080p glow / trails** for more detail.
Higher effects resolution costs CPU time and may reduce actual fps. Existing
quality settings are retained. Offline MP4/PNG keeps the full-pixel geometry
pipeline and fixed 60-fps video timing. Full-pixel and sharp-live looks can differ.

## Validation

Checks cover seven bounded patterns, unchanged plain behavior, budget fallback,
actual decorated compositor pixels, deterministic paused rendering, per-layer
metadata recall, 13 geometry choices, flat zero-Z topology and retained solids.
The prior 24 native suites are also rerun. Windows x64 VST3 and standalone are
cross-built; local FL Studio checks remain necessary. No new GPU requirement.
