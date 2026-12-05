# Phosphor 0.45 — envelopes, mixer inputs, color and glamour

## Four envelopes per layer

Each of the eight layers now has **ENV 1–4**, for 32 envelopes total. The blue drag chips are numbered 1–4 and follow the selected layer. Click a chip to open that envelope on the Audio page; drag it onto a supported parameter to create an assignment. The Audio panel also has a 1–4 selector.

Every envelope has its own input, low/high frequency range, sensitivity, attack and release. Use the main input or one of eight stereo sidechain feeds. These are analysis filters; they do not EQ or add sound to the output. Selecting an inactive sidechain gives silence rather than falling back to the master mix.

Enable **Use for built-in layer response** for envelopes that should drive the layer's existing response behavior. If several are enabled, the largest current envelope level drives that response. Response amount is shared by the layer. Individual parameter assignments retain their own amounts and Up/Down/Both direction settings.

The four LFOs and 32 envelope sources share the existing 16 assignment slots. Existing saved audio assignments remain ENV 1 of their original layer, with source IDs unchanged. The other three envelopes are appended sources. Configuration and assignments save/undo with the project. A global routing list includes the layer name to disambiguate identically numbered envelopes.

## FL Studio mixer-track routing

A VST3 receives the audio streams routed into its inputs. It does not discover an FL mixer track by name/number automatically. Phosphor now exposes a main input plus **Sidechain 1–8**. Eight feeds can be reused by any of the 32 envelope detectors.

1. Load Phosphor on a dedicated Mixer insert receiving the analysis sends. Keep the source tracks’ normal audible Master routing enabled.
2. Select the desired source Mixer track. Right-click the send switch on the Phosphor track and choose **Sidechain to this track**.
3. Open Phosphor's wrapper settings, then **Processing > Connections**. Assign the sidechain sends to Phosphor's Sidechain 1–8 input pairs. Keep the main input mapped to the desired main signal. Manual assignment avoids ambiguity about which send reaches which input; Auto map can also be used followed by verification.
4. In Phosphor, choose a layer and ENV 1–4, then select that sidechain in Input.
5. Watch the envelope meter. Enable it for built-in response or drag the numbered chip onto a parameter.

Refresh/rescan the VST3 after upgrading so FL sees the additional inputs. Mapping and enabled buses are controlled by the host. Sidechain feeds are analyzed only; Phosphor passes the main audio through and does not sum the auxiliary feeds into it. Standalone audio-device configurations may not provide these extra buses.

Internal MP4/Frames rendering currently takes one optional WAV for the main input. It cannot reconstruct separate live mixer-track sidechain streams. Envelopes configured to sidechains therefore receive silence in that offline path. Use Main input plus the WAV for reproducible internal audio-driven exports, or record the live visual output for independently routed live sidechains.

Image-Line routing reference: https://www.image-line.com/fl-studio-learning/fl-studio-online-manual/html/plugins/wrapper.htm#wrapper_processing

## Color > Tone / grading

The original Hue / light section retains its existing host/LFO/audio controls. Tone / grading adds per-layer Brightness, Contrast, Gamma, Shadows, Highlights, Temperature, Tint and Saturation. These also affect image/video layers. Neutral values are 1 for Contrast/Gamma/Saturation and 0 for the others. A neutral grade bypasses processing.

The new grading controls use project settings without new host parameter IDs. They support typed values, per-layer saving and undo. They are not additional DAW/LFO targets. The original brightness, exposure, hue and saturation parameters remain modulation targets.

## Effects > Global glamour

Glamour diffusion adds soft focus, a highlight halo and optional warmth to the complete picture. It includes the final mix and legacy text/image overlays. Amount 0 bypasses it; Soft focus, Highlight halo and Warmth shape the 1980s glamour-shot look.

The live renderer finishes the picture once and shares it with Preview and Output. The export worker uses the same finish for MP4/Frames; native PNG capture also applies it when enabled. The broad blur uses a bounded, reduced-size working image and parallel full-canvas compositing. It still adds CPU work; higher diffusion does not create unbounded frame history. Existing per-layer glow and frame-decay effects remain independent.

These global controls save/undo with the project and support numeric entry. They are not newly registered DAW parameters.

## LFOs through 64 bars

Each LFO card now has a cycle selector in its waveform header: Rate knob, 8 bars, 16 bars, 32 bars or 64 bars. In SYNC mode, a long-cycle selection replaces the Rate knob's timing. The Rate knob is visibly disabled while overridden. Choosing Rate knob restores the existing divisions and value. Free Hz ignores the long-cycle setting.

Cycles use the project's meter: 64 bars is 256 quarter-note beats in 4/4, or 192 in 3/4. Phase offset and existing restart behavior remain available. The selector saves as a project setting; it does not remap saved Rate parameter values or add a host ID.

## One tracing controller

Depth > Tracing and the Trace tab now show the same dedicated panel and selected layer state. The source selector makes ownership explicit: **Follow playlist / ring timing** preserves clip retriggers and per-ring drawing offsets, while **Global tracing controls** uses the shared drawing progress and speed. Progress edits, Replay drawing and Show all take global control. Switching tabs does not restart the drawing.

Replay clears the previous image/feedback history for that layer and starts the drawing again. Hold motion freezes geometry motion independently of drawing progress. Symbol/logo scenes also follow the shared global trace controls. Switching back to Follow restores the saved clip and ring timings; it does not delete them. A separate Hold layer still freezes the layer output.

## Layers 5–8 and stacking

Enabling a layer does not create a clip under Arrange. The layer strip now shows when a layer is off, muted by another solo, at zero opacity or missing an active clip. The adjacent action enables it, adds its first full-length clip, or opens its existing playlist row as appropriate.

Playlist Play now fills newly enabled empty rows even when other clips exist. Existing clips and deliberate gaps remain unchanged. With Project Grid on, the same button can fill empty rows while playback continues to follow the host. Fill to end remains the explicit option for extending existing material.

Layer tabs run **back to front, left to right**. Their tooltips show the stack position. Real drag/drop is checked against overlapping opaque image layers in Normal mode. Screen and Add are commutative: swapping two such layers can look identical even though their render order changes. Dragging retains each layer's original ID, assets, clips, envelopes and automation.

## Performance and compatibility

The optimized CPU line-raster function uses compiler optimization without fast-math or a new instruction-set/GPU requirement. The previous parallel worker controls remain available. Exact FPS depends on geometry, active layers, resolution and enabled effects. Low FL audio CPU readings are not a graphics performance measurement.

All existing 2300 host parameter IDs/order and glyph/ink assets are retained. The added inputs change the plugin's available bus layout, so refresh the host's plugin properties after installation. Native tests exercise audio isolation, bus activation and actual pixels; Windows cross-builds cannot certify every FL routing/device configuration. Validate the sidechain mappings on your machine.
