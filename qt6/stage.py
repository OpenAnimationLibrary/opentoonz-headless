"""Stage optional bindings in a clean, disposable OTQt6 checkout before CMake."""
from pathlib import Path
import sys

root = Path(__file__).resolve().parent
src = Path(sys.argv[1]).resolve() / "toonz/sources"
lib = src / "toonzlib"
cmake = lib / "CMakeLists.txt"
host = lib / "scriptbinding.cpp"
test = lib / "tests/scriptengine_test.cpp"
changes = {p: p.read_text(encoding="utf-8") for p in (cmake, host, test)}


def insert(path, anchor, block):
    if changes[path].count(anchor) != 1:
        raise SystemExit(f"Unexpected OTQt6 layout in {path}: {anchor}")
    changes[path] = changes[path].replace(anchor, block + "\n" + anchor)


if "QJSEngine" not in changes[host] or "qt6_wrap_cpp" not in changes[cmake]:
    raise SystemExit("Expected a clean OTQt6 source tree")

# The pinned build exports ScriptEngine from both the DLL and its test
# consumer on MSVC. Only toonzlib should define its staticMetaObject.
exports = "add_definitions(\n    -DTOONZLIB_EXPORTS\n)"
if changes[cmake].count(exports) == 1:
    changes[cmake] = changes[cmake].replace(
        exports, "target_compile_definitions(toonzlib PRIVATE TOONZLIB_EXPORTS)"
    )

# TFilePath emits native separators. Keep exact comparisons for the full
# filenames, diagnostic text and line number in the pinned suite.
for prefix, expression in [
    ("", r'"\"/tmp/a.tif\""'),
    ('"at line 3 of " + ', "badPath"),
    ('"can\'t read file " + ', "missing"),
]:
    anchor = prefix + expression + ");"
    if changes[test].count(anchor) != 1:
        raise SystemExit(f"Expected one path assertion for {expression}")
    changes[test] = changes[test].replace(
        anchor, f"{prefix}QDir::toNativeSeparators({expression}));"
    )

for folder in sorted(root.iterdir()):
    if not folder.is_dir() or not (folder / "test.toonzscript").exists():
        continue
    name = folder.name
    stem = "scriptbinding_" + name.lower()
    for file, dest in (("binding.h", src / "include/toonz" / (stem + ".h")),
                       ("binding.cpp", lib / (stem + ".cpp"))):
        if dest.exists():
            raise SystemExit(f"Refusing to overwrite {dest}. Use a fresh checkout.")
        changes[dest] = (folder / file).read_text(encoding="utf-8")
    insert(cmake, "    ../include/toonz/scriptbinding_image.h",
           f"    ../include/toonz/{stem}.h")
    insert(cmake, "    scriptbinding_image.cpp", f"    {stem}.cpp")
    insert(host, '#include "toonz/scriptbinding_image.h"',
           f'#include "toonz/{stem}.h"')
    insert(host, '      classInfo<Image>("Image"),',
           f'      classInfo<{name}>("{name}"),')
    script = (folder / "test.toonzscript").read_text(encoding="utf-8")
    insert(test, "    testBindings(console);",
           f'    std::cout << "Testing {name}" << std::endl;\n'
           f'    expect(console, R"OTJS({script})OTJS", ScriptEngine::EvaluationResult, "true");')
    print("Staging", name)

for path, content in changes.items():
    path.write_text(content, encoding="utf-8")
