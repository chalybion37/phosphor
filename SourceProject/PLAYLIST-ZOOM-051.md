# Phosphor 0.51 — playlist zoom

## Fixes

The clip timeline previously capped its visible range at the arrangement length.
A 16-bar arrangement therefore could not zoom out to a 32- or 64-bar view, even
though the controls offered larger ranges. Visible span is now independent of
playback duration. Minus/plus zoom out/in, including beyond the current end; Fit
shows the arrangement duration. Custom zoom ranges extend from one beat to a
four-hour overview (or the full arrangement if longer). The header reports the
visible bar span separately from total duration.

The 60 Hz UI refresh also rewrote the View and Length selectors every tick.
If a refresh occurred between a dropdown selection and JUCE's asynchronous change
callback, the selected item could be replaced before it was applied. Refresh now
synchronizes these selectors only when their underlying model changes, allowing
pending user selections to complete.

The automation curve editor now offers 32- and 64-bar ranges as well as 4/8/16
and Fit. Those fixed ranges are no longer capped at the arrangement length.

## Use

- View selects visible bars; +/- and Ctrl+wheel provide custom zoom.
- Fit shows the current arrangement from its start.
- Length changes actual playback duration. Use seconds, 1 min or 1 hour for long
  arrangements; Fill to end extends the enabled layers' clips.
- Zooming alone does not resize clips or increase song duration.

## Verification

The --playlist051 native regression exercises hit-tested visible +/-/Fit controls
at laptop/default editor sizes, 16->32->64 and 16->8 bar changes, asynchronous
View/Length selections with a timer refresh before callback delivery, unchanged
clips/duration, one-hour arrangements, sub-bar zoom, and automation 32/64-bar views.
The prior performance changes remain in this build. This release does not claim
the outstanding live FPS issue on the user's hardware is resolved.
