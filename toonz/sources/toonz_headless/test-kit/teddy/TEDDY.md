# Teddy’s wave

This Windows x64 example draws a three-second loop with the Qt 5 headless scripting engine. Each pose is a new vector drawing. You can inspect the PNGs, play them locally or load the editable level into OpenToonz.

## Run the packaged example

Download the **toonz_headless-Windows-x64** artifact from the Windows build and extract it to a writable folder. Keep the executable, DLLs, platform plugins and scripts together. You can preview the build’s output immediately by opening **reference/teddy/Play.html**.

| Double-click | Result |
| --- | --- |
| Quick-Test.cmd | Render and check the first pose. |
| Render-Teddy.cmd | Render and check all 36 drawings with Qt’s Windows platform. |
| Test-Offscreen.cmd | Repeat the sequence with Qt’s offscreen platform for comparison. |

Each run creates a fresh `results/run-*` folder. On success, Explorer opens it. Look for **PASS** in `test-log.txt`. Run the full sequence and open **Play.html** in the new folder to view your own render. Use Space to pause and the arrow keys to step. Frame 25 is the blink. Keep the player next to the PNGs.

The sequence runs at 12 fps. For the same timing at 24 fps, expose each drawing twice. Load `vector/Teddy.pli` as a level in OpenToonz with a 7.2-inch square camera to match the framing. The quick test saves a single drawing. Each mark has its own group, which keeps overlapping strokes separate during region detection. The PLI format rounds coordinates and widths, so fine edges can vary slightly after reopening.

## What the check measures

The [script](scripts/Teddy.toonzscript) uses Palette, Stroke and VectorImage. Setting `Rasterizer.colorMapped = false` selects the full-color OpenGL path. The script saves 768 × 768 PNGs and writes the original vectors to a PLI level. It never reads the reference images.

The launchers set `OT_HEADLESS_GL_TRACE=1` for the process. The rasterizer reports the active OpenGL vendor, renderer and version to stderr once per context. This script creates one context per pose. Microsoft GDI Generic indicates software OpenGL. A passing test confirms the render path worked, even on a machine without GPU acceleration.

Windows PowerShell and System.Drawing check the renderer exit code, trace count, PNG format and dimensions, sampled colors in six regions, distinct poses and the presence of the level. The Windows build also opens all 36 saved drawings in a second process. Playback uses a local browser. No Python or FFmpeg installation is needed to run the kit.

## Troubleshooting and editing

- If Qt prints `createPlatformOpenGLContext` warnings, compare the Windows and offscreen logs. The Qt platform and the native vector renderer create their contexts separately. Check the OpenGL records and the PNG results.
- Keep the run’s `test-log.txt` and PNGs if a check fails. PowerShell must be allowed to run the bundled validator. If local policy blocks it, the renderer’s output and exit code are still in the run folder.
- Try changing the angle in `head()` or the timing in `wave()`. Adjust the [validator](scripts/Validate-Teddy.ps1) if you change the expected palette, framing or number of drawings. Run only scripts you trust.

## Run the drawing directly

From the extracted package, use a fresh folder with a `vector` subfolder. This command renders the loop without the Windows launcher, validator or player.

```powershell
$run = New-Item -ItemType Directory -Path ("teddy-" + [guid]::NewGuid())
Push-Location $run
try {
    New-Item -ItemType Directory -Path vector | Out-Null
    ..\toonz_headless.exe --script ..\scripts\Teddy.toonzscript
} finally {
    Pop-Location
}
```
