# Scripting compatibility with OTQt6

Source review, 25 December 2026. Compare [headless master](https://github.com/OpenAnimationLibrary/opentoonz-headless/tree/22d4304385831c95d98ec47bb584cbe8422f24df/toonz/sources/toonzlib) with [OTQt6 C++20](https://github.com/OpenAnimationLibrary/otqt6/tree/76a361e17893dcf508a911dbf3dc4678c49d624b/toonz/sources/toonzlib). These counts describe registration in scriptbinding.cpp and declarations in include/toonz/scriptbinding_*.h. Native runtime parity remains unverified.

## Scope

Keep Qt 5 as a reference while testing the same scripts on the Qt 6.8 engine. Separate the JavaScript API, the application objects it controls, and the JSON-RPC transport. OTQt6 can run scripts inside the desktop app. Its command-line script path initializes a project and the main window. That path cannot substitute for a persistent headless session.

Both builds advertise ToonzVersion 7.1, so check capabilities directly. OTQt6 registers all 11 of the following names.

Image, Level, Scene, Transform, ImageBuilder, OutlineVectorizer, CenterlineVectorizer, Rasterizer, ToonzRasterConverter, FilePath, Renderer.

The headless fork registers 22 names in total. The additional 11 classes declare 97 Q_INVOKABLE entries and 28 Q_PROPERTY entries. These counts include overloads and helpers such as toString.

| Porting group | Headless-only constructors | First test |
| --- | --- | --- |
| Drawing | Palette, Stroke, VectorImage | Build one styled stroke, convert it to an Image, then rasterize |
| Raster | RasterCanvas | Compare indexed pixels and palette references |
| Animation | StageObject, Inbetween, PlasticRig | Check keyframe interpolation and mesh results |
| Production | Effect, Cleanupper, Tracker, Audio | Check one effect graph, cleanup, tracking and audio timing separately |

Shared constructors also have gaps. The following 30 headless members are absent from the corresponding OTQt6 declarations.

| Class | Members |
| --- | --- |
| Scene | removeLevel, setColumnOpacity, getColumnOpacity, enableColumnOpacity, getStageObject, connectEffect, chainEffects, connectBlend, disconnectEffect, getColumnEffect, setFrameRate, setCameraSize, getCameraSize, getCamera, exportResources, buildMesh, createSpline |
| Level | saveAs, getDpi, setDpi, setPalette, getPalette, addHook, getHooks, removeHook |
| Image | toVectorImage |
| Renderer | renderToFile, quality, channelWidth, threadCount |

## How to measure progress

Use a fresh session for each build. Submit the complete [probe](qt6-compatibility.toonzscript) as one eval request on headless, or open it using Run Script in OTQt6. The probe prints missing names and PASS, FAIL or SKIP per case. A skipped drawing test indicates a missing prerequisite. Inspect the printed lines because the probe catches individual failures. It does not save files. Record revision, Qt version, OS, and output alongside each run.

For a local headless build, run this Python example from the repository root with the executable path as the first argument. Use a trusted local script only.

```python
import json, os, pathlib, subprocess, sys
code = pathlib.Path("doc/qt6-compatibility.toonzscript").read_text(encoding="utf-8")
requests = [{"jsonrpc": "2.0", "id": 1, "method": "eval", "params": {"code": code}},
            {"jsonrpc": "2.0", "id": 2, "method": "quit"}]
subprocess.run([sys.argv[1]], input="".join(json.dumps(r) + "\n" for r in requests),
               text=True, timeout=30, check=True,
               env=dict(os.environ, QT_QPA_PLATFORM="offscreen"))
```

## Implementation order

1. Preserve the Qt 5 reference output and build an opt-in Qt 6 console around OTQt6's existing ScriptEngine and Host. Keep the transport independent of engine types. Serialize requests and keep the main event loop responsive for callbacks. Check that variables persist and diagnostics reset between requests.
2. Test syntax errors, thrown Error objects, thrown strings, returned Error values, warnings, undefined, interrupts and a successful follow-up. For both direct evaluation and nested run(), use the exception stack argument of [QJSEngine::evaluate](https://doc.qt.io/qt-6.8/qjsengine.html#evaluate). An Error object can be returned normally and JavaScript can throw a primitive. Existing isError checks alone cannot distinguish these cases. Record any intentional change from the legacy behavior.
3. Register classes through the OTQt6 Host. Replace QScriptContext access with explicit arguments and engine error handling. Check chained calls such as Stroke.addPoint returning the same wrapper. Follow [QJSValue](https://doc.qt.io/qt-6.8/qjsvalue.html) for conversion and receiver semantics. Verify [QObject ownership](https://doc.qt.io/qt-6.8/qjsengine.html#ObjectOwnership-enum) for borrowed palettes, copied strokes and wrappers after garbage collection. Keep engine-bound values on their owning thread.
4. Port drawing first. Run the README example with a temporary output path, compare image size, stroke count, palette indices and decoded pixels. Exercise Scene and Level round trips before enabling rendering and more complex effects. Reuse tests for Windows and Linux. Avoid platform-specific paths, isolate linker flags and leave macOS runtime validation open.

Keep project-specific behavior backed by regression cases. Use [Qt's C++ exposure guide](https://doc.qt.io/qt-6.8/qtqml-cppintegration-exposecppattributes.html) for the meta-object interface and the fork's [API reference](../HEADLESS_API.md) for expected user-facing operations.
