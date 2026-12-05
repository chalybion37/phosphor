# Phosphor 0.47 — Abnes, Motuba and envelope colors

The PHOSPHOR interface wordmark uses the user-supplied Abnes font. Other application interface text uses the supplied Motuba face: labels, numbers, section/layer tabs, selectors, buttons, menus, plots, hints and editable text. The supplied regular face is used consistently. The fonts are embedded in the VST3 and standalone; neither needs to be installed on Windows. Native operating-system title bars and file dialogs keep their OS typography.

The wordmark fits the available header space at small window sizes. Layout checks cover 900x648, 1116x774 and 1500x1000. The GUI change preserves parameter identities and values, assets, internal routes, playlist clips and automation.

Existing canvas text and uploaded artwork fonts retain their selections. In particular the previously embedded Abres artwork font remains available for older projects; it is separate from the new Abnes GUI wordmark. This prevents an interface branding change from changing the contents of an existing render.

Envelope colors match the four LFO source colors:

| Envelope | Color |
|---|---|
| ENV 1 | Mint |
| ENV 2 | Amber |
| ENV 3 | Lavender |
| ENV 4 | Blue |

These colors are used on envelope drag chips, modulation indicators and envelope meters. They identify envelope numbers consistently across all eight layers. Routing lists retain layer identification to distinguish identically numbered envelopes from different layers. All 32 envelope source IDs remain unchanged.

## Supplied font notices

Both attached font packages describe their fonts as personal-use-only demos. Abnes requires a license for commercial use; Motuba requires a license for promotional or commercial use. The original notices are included in the ZIP and SourceProject/Assets. This build is for the user's private personal use. Commercial release or promotional use needs the appropriate licenses from the font authors.
