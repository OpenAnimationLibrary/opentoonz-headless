# Running scripts in OT-Headless

Extract the entire Windows x64 artifact to a writable folder. Double-click **Run-Tests.cmd**. The four editable examples under **examples** run in independent processes. Look for four PASS lines in **results/test-log.txt** and a purple and gold **results/SpacingChart.png**. Each run replaces the log, and the chart example replaces its previous PNG. No Python installation is needed.

Drag one trusted .js or .toonzscript file onto Run-Tests.cmd to run it by itself. Relative outputs from the launcher go in results. Scripts can access files with your permissions. For a first edit, change the frame count in 04-SpacingChart.toonzscript from 13 to 9 and run it again.

## Render a vector drawing on Windows

Use **Quick-Test.cmd** for a single OpenGL render or **Render-Teddy.cmd** for a three-second animation. The results folder opens when the test passes. Open **Play.html** there to watch the new frames. To preview the build's own output, open **reference/teddy/Play.html**. The **TEDDY.md** guide explains the editable vector level, renderer diagnostics and optional offscreen test.

## Command line

From the extracted folder in PowerShell, run

```powershell
.\toonz_headless.exe --script ".\examples\03-VectorImage.toonzscript"
$LASTEXITCODE
```

On Linux run `./toonz_headless --script path/to/file.js`. The direct command keeps your current working directory. It runs one UTF-8 QtScript file, prints output and returns 0 on normal completion, 1 on an unhandled script exception and 2 for incorrect usage or a missing input. To signal a failed assertion use `throw new Error("description")`. A false value alone is a valid expression result.

This executable uses Qt 5.15 and the original headless API. Use var and ordinary functions for portable examples. It does not require the experimental Qt 6 staging project. Run the executable without arguments for the persistent JSON-RPC interface described in HEADLESS_API.md.
