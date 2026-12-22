#!/usr/bin/env python3
"""Run the minimal self-tests of the trial quality gates.

Usage:
  python3 test_trial_gates.py
"""

from __future__ import annotations

import subprocess
import sys
from pathlib import Path

SCRIPTS = (
    "check_cpp_naming.py",
    "check_magic_numbers.py",
    "check_cpp_format.py",
    "check_source_english.py",
    "check_core_tests.py",
)


def main() -> int:
    here = Path(__file__).resolve().parent
    failed = 0
    for name in SCRIPTS:
        result = subprocess.run(
            [sys.executable, str(here / name), "--self-test"],
            cwd=here,
            text=True,
            capture_output=True,
        )
        sys.stdout.write(result.stdout)
        sys.stderr.write(result.stderr)
        if result.returncode != 0:
            print(f"Trial gate self-test FAILED: {name}", file=sys.stderr)
            failed = 1
    if failed:
        return 1
    print("Trial gate self-tests OK.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
