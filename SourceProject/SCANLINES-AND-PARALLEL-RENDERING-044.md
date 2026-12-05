# Phosphor 0.44 — scanline size and parallel CPU rendering

## Scanline Size

The main Effects > Color / distortion section now includes **Scanline size**, beside the scanline amount control. It resizes spacing and dark-line width together, retaining their proportion. Values are reference pixels at a 1080-pixel short edge, so the pattern scales with 1080p, 4K and offline output.

Effects > Scanlines includes the same Size control plus separate Spacing and Dark-line width controls. You can adjust the dark/light proportion there, then use Size to scale that edited pattern. Double-click Size for numeric entry. It saves independently per layer and supports undo/redo. It reuses existing scanSpacing/scanWidth project settings: no additional DAW parameter IDs. Scanline amount remains the existing host/LFO/audio modulation target.

## Rendering workers

Canvas > Quality / performance > Rendering workers offers Auto and 1–8 workers. A worker count includes the calling render thread. The actual count is capped by reported hardware concurrency. Auto uses up to four workers while reserving capacity on smaller CPUs. Selecting 1 uses serial processing for comparison.

Parallel stages now include:

- Native effects: warp, RGB split, mirror, glitch and aperture.
- Effect-buffer upscaling, native ink compositing and scanlines.
- Color/glow postprocessing and feedback history pixels.
- RGB layer blending and the generic keyed/masked/transformed layer compositor.

The worker pool persists between frames. Pixel jobs use independent rows, keeping the result deterministic. Shared workers limit thread growth across multiple Phosphor instances. The audio callback does not submit graphics jobs or wait for them. Geometry generation, vector path stroking, some blur passes and video decoding still have serial work; more workers do not guarantee a proportional FPS increase. Workers run software rendering; this does not add a GPU requirement.

Use the worker selector to try 4, 6 or 8 on a capable CPU. Larger counts can hit memory bandwidth limits or leave less capacity for other software. The setting saves with the project. Resolution, effects-buffer quality and the fixed 60-fps export policy are retained.

## 4K layer blending

The previous layer compositor built an extra placement image and converted every pixel through floating-point Colour objects even for aligned, full-frame RGB layers with no mask or key. The new fast path blends those frames directly, without that intermediate placement image. Normal, Add, Screen, Multiply and Difference retain the same semantics; integer rounding can differ by approximately one 8-bit channel level. Transformed, alpha or keyed cases retain the general compositor, now split into independent row jobs.

## Canvas controls take effect

An active stage preset previously overrode the Canvas tab's aspect and dimensions, making those controls appear ineffective. Stage presets now record the underlying Canvas parameter values at selection time. Changing those values releases the preset override, including changes through native host controls. Existing stage presets are migrated on load.

Editing Width or Height in the Canvas tab selects Custom dimensions and releases the stage preset. Selecting a stage preset again deliberately takes control with the new format. Saved custom and stage dimensions retain their mode on recall. Live/output resolution still controls pixel count separately, while following the new canvas aspect ratio.

The main Canvas advanced-quality slider is visibly disabled while a fixed live preset is active. Select Automatic / quality slider in Quality / performance to use it. Choosing 1080p or 4K retains the fixed live pixel resolution; changing canvas dimensions of the same aspect primarily affects native-canvas exports.

## Actual performance vs requested FPS

The main header reports actual FPS. The Performance panel now also reports smoothed **Render work: ms / frame** and the requested frame budget:

- 30 fps: 33.3 ms budget.
- 60 fps: 16.7 ms budget.
- 120 fps: 8.3 ms budget.

Work time measures the render worker's loop before its deliberate frame-rate wait. Display presentation and host scheduling can still affect observed refresh. Raising the requested FPS cannot make a frame that takes 200 ms finish in 8.3 ms.

The supplied screenshot showed 3840 × 2160 at 4.8 actual FPS with two layers enabled. The archived 0.31 source capped preview dimensions at a 1280-pixel long edge; 4K contains nine times as many pixels as 1280 × 720. The new build keeps your selected resolution and distributes eligible work across cores.

FL Studio's CPU meter measures audio-buffer completion time, rather than the visual renderer's total CPU use. Task Manager's total CPU percentage averages across logical processors. Low total usage can coexist with a heavily loaded serial rendering stage. RAM headroom alone does not shorten those stages.

Image-Line reference: https://www.image-line.com/fl-studio-learning-content/fl-studio-online-manual/html/toolbar_panels.htm#panel_cpu

## Installation and validation

Close FL Studio and replace the complete VST3 folder. Confirm **0.44.0** in the Phosphor header. All old 2300 host IDs/order, glyphs and ink assets remain intact.

Native CPU tests and Windows cross-builds validate the implementation; they cannot certify the exact FPS, Windows scheduling or FL Studio project on your machine. Compare the same project, resolution and effects at 1, Auto and higher worker counts using both actual FPS and Render work time.
