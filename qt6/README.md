# Qt 6 drawing bindings

These optional bindings extend the [OTQt6 host](https://github.com/OpenAnimationLibrary/otqt6/tree/76a361e17893dcf508a911dbf3dc4678c49d624b). The headless fork's Qt 5 console remains the reference. Never load both Qt versions into the same process.

Use a disposable checkout of the pinned OTQt6 revision. The staging script adds sources, Qt meta-object headers, constructor registrations and test cases to that checkout. It checks all expected insertion points before writing. Start fresh for each run.

```powershell
git clone https://github.com/OpenAnimationLibrary/otqt6.git ../drawing-test
git -C ../drawing-test checkout --detach 76a361e17893dcf508a911dbf3dc4678c49d624b
python qt6/stage.py ../drawing-test
```

Configure the staged checkout with its Windows Qt 6.8.3 dependency setup and CMake options. From that checkout run

```powershell
cmake --build toonz/build --config Release --target scriptengine_test --parallel 3
./toonz/build/Release/scriptengine_test.exe
```

Put Qt and the native runtime DLLs on PATH as in the Windows build. The test executable runs each test.toonzscript in the actual ScriptEngine before the standard binding tests. Each example is self-contained and returns true on success. Build the OpenToonz target in the same checkout to use the constructors in the Script Console. The staging step does not add a Qt 6 JSON-RPC server.

## Windows test configuration

The staged checkout limits TOONZLIB_EXPORTS to the DLL target so the test executable imports ScriptEngine metadata. Three existing FilePath and run() assertions use QDir::toNativeSeparators for their expected paths. The filenames, line numbers and error text are still compared. These changes apply to the test checkout only.
