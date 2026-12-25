#!/usr/bin/env python3
"""JSON-RPC smoke test for the OpenToonz headless executable."""

from __future__ import annotations

import json
import os
from pathlib import Path
import subprocess
import sys


def read_json_message(process: subprocess.Popen[str]) -> dict:
    """Read the next JSON object while ignoring startup diagnostic lines."""
    assert process.stdout is not None
    diagnostics: list[str] = []

    while True:
        line = process.stdout.readline()
        if not line:
            details = "\n".join(diagnostics)
            stderr = process.stderr.read() if process.stderr else ""
            raise RuntimeError(
                "Headless process ended before returning JSON.\n"
                f"stdout diagnostics:\n{details}\n"
                f"stderr:\n{stderr}"
            )

        stripped = line.strip()
        if not stripped:
            continue

        try:
            message = json.loads(stripped)
        except json.JSONDecodeError:
            diagnostics.append(stripped)
            print(f"[toonz_headless] {stripped}", file=sys.stderr)
            continue

        if isinstance(message, dict):
            return message


def main() -> int:
    if len(sys.argv) != 2:
        print(
            f"Usage: {Path(sys.argv[0]).name} <toonz_headless executable>",
            file=sys.stderr,
        )
        return 2

    binary = Path(sys.argv[1]).resolve()
    if not binary.is_file():
        print(f"Executable not found: {binary}", file=sys.stderr)
        return 2

    env = os.environ.copy()
    env["QT_QPA_PLATFORM"] = "offscreen"

    process = subprocess.Popen(
        [str(binary)],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
        bufsize=1,
        env=env,
    )

    try:
        ready = read_json_message(process)
        assert ready.get("method") == "ready", ready

        requests = [
            {"id": 1, "method": "ping", "params": {}},
            {"id": 2, "method": "eval", "params": {"code": "print(6 * 7)"}},
            {"id": 3, "method": "eval", "params": {"code": "var saved = 40;"}},
            {"id": 4, "method": "eval", "params": {"code": "var = ;"}},
            {"id": 5, "method": "eval", "params": {
                "code": "print('before'); throw new Error('failed');"
            }},
            {"id": 6, "method": "eval", "params": {"code": "throw 'plain';"}},
            {"id": 7, "method": "eval", "params": {"code": "warning('notice')"}},
            {"id": 8, "method": "eval", "params": {"code": "print(saved + 2)"}},
            {"id": 9, "method": "quit", "params": {}},
        ]

        responses: dict[int, dict] = {}
        assert process.stdin is not None
        for request in requests:
            process.stdin.write(json.dumps(request) + "\n")
            process.stdin.flush()
            response = read_json_message(process)
            responses[int(response["id"])] = response

        assert responses[1]["result"] == "pong", responses[1]
        assert responses[2]["result"]["ok"] is True, responses[2]
        assert responses[2]["result"]["output"].strip() == "42", responses[2]
        assert responses[3]["result"]["ok"] is True, responses[3]
        for index in (4, 5, 6):
            result = responses[index]["result"]
            assert result["ok"] is False and result["output"], result
        assert "before" in responses[5]["result"]["output"], responses[5]
        assert "failed" in responses[5]["result"]["output"], responses[5]
        assert "plain" in responses[6]["result"]["output"], responses[6]
        assert responses[7]["result"]["ok"] is True, responses[7]
        assert responses[8]["result"] == {"ok": True, "output": "42"}, responses[8]
        assert responses[9]["result"] == "bye", responses[9]

        return_code = process.wait(timeout=15)
        assert return_code == 0, return_code
        print(f"JSON-RPC smoke test passed: {binary}")
        return 0
    except Exception:
        process.kill()
        stderr = process.stderr.read() if process.stderr else ""
        if stderr:
            print(stderr, file=sys.stderr)
        raise


if __name__ == "__main__":
    raise SystemExit(main())
