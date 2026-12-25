"""Run the file interface against an actual built headless binary."""
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

exe = Path(sys.argv[1]).resolve()
examples = Path(sys.argv[2]).resolve()


def run(*args, status=0):
    proc = subprocess.run([exe, *args], cwd=folder, capture_output=True,
                          timeout=45, env=dict(os.environ, QT_QPA_PLATFORM="offscreen"))
    print(proc.stdout.decode("utf-8", errors="replace"), end="")
    if proc.returncode != status:
        raise RuntimeError(f"{args} returned {proc.returncode}, expected {status}: "
                           f"{proc.stderr!r}")
    if b'"jsonrpc"' in proc.stdout:
        raise RuntimeError("Unexpected RPC output in file mode")
    return proc


with tempfile.TemporaryDirectory(prefix="OT headless ") as folder:
    here = Path(folder)
    run("--help")
    run("--script", status=2)
    run("--script", "missing.js", status=2)
    source = here / "test with spaces.js"
    source.write_text('print("first line");\nthrow new Error("expected error");\n',
                      encoding="utf-8")
    bad = run("--script", source.name, status=1)
    if b"expected error" not in bad.stderr or b"first line" not in bad.stdout:
        raise RuntimeError(f"Missing output or error: {bad!r}")
    source.write_text("var = ;", encoding="utf-8")
    run("--script", source, status=1)
    source.write_text('print("file test passed");', encoding="utf-8")
    if b"file test passed" not in run("--script", source).stdout:
        raise RuntimeError("Missing successful script output")

    scripts = sorted(examples.glob("*.toonzscript"))
    if not scripts:
        raise RuntimeError("Missing test scripts")
    for script in scripts:
        print(script.name)
        run("--script", script)
    png = (here / "SpacingChart.png").read_bytes()
    if png[:8] != b"\x89PNG\r\n\x1a\n" or struct.unpack(">II", png[16:24]) != (800, 320):
        raise RuntimeError("Expected an 800 by 320 PNG")
    print("File and example tests passed")
