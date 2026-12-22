#!/usr/bin/env python3
"""Format gate: tabs, trailing whitespace, NULL, optional clang-format.

Usage:
  python3 check_cpp_format.py --root .
  python3 check_cpp_format.py --self-test
"""

from __future__ import annotations

import argparse
import re
import shutil
import subprocess
import sys
from pathlib import Path

from gate_support import collect_scope_files, report_findings, trial_mode

NULL_RE = re.compile(r"\bNULL\b")


def find_clang_format() -> str | None:
    found = shutil.which("clang-format")
    if found:
        return found
    try:
        out = subprocess.check_output(
            ["xcrun", "--find", "clang-format"],
            text=True,
            stderr=subprocess.DEVNULL,
        ).strip()
    except (subprocess.CalledProcessError, FileNotFoundError):
        return None
    return out if out and Path(out).is_file() else None


def text_findings(rel: str, text: str) -> list[str]:
    findings: list[str] = []
    if "\t" in text:
        findings.append(f"{rel}: tab character")
    for idx, line in enumerate(text.splitlines(), start=1):
        if line.rstrip("\n") != line.rstrip():
            findings.append(f"{rel}:{idx}: trailing whitespace")
        if NULL_RE.search(line):
            findings.append(f"{rel}:{idx}: use nullptr instead of NULL")
    return findings


def clang_format_findings(root: Path, files: list[str], exe: str) -> list[str]:
    findings: list[str] = []
    style = root / ".clang-format"
    if not style.is_file():
        findings.append(".clang-format missing")
        return findings
    for rel in files:
        result = subprocess.run(
            [exe, "--dry-run", "--Werror", str(root / rel)],
            cwd=root,
            text=True,
            capture_output=True,
        )
        if result.returncode != 0:
            findings.append(f"{rel}: clang-format differs from .clang-format")
    return findings


def scan_root(root: Path) -> tuple[list[str], str]:
    files = collect_scope_files(root)
    findings: list[str] = []
    for rel in files:
        text = (root / rel).read_text(encoding="utf-8", errors="replace")
        findings.extend(text_findings(rel, text))
    exe = find_clang_format()
    note = "clang-format not found; text checks only"
    if exe:
        note = "clang-format available"
        findings.extend(clang_format_findings(root, files, exe))
    return findings, note


def self_test() -> int:
    bad = "int* p = NULL;  \n"
    good = "int* p = nullptr;\n"
    if not text_findings("Source/Bad.cpp", bad):
        print("self-test failed: expected NULL / trailing whitespace findings")
        return 1
    if text_findings("Source/Good.cpp", good):
        print("self-test failed: nullptr without trailing space should pass")
        return 1
    print("check_cpp_format self-test OK.")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description="C++ format checks")
    parser.add_argument("--root", default=".")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args()
    if args.self_test:
        return self_test()
    root = Path(args.root).resolve()
    files = collect_scope_files(root)
    findings, note = scan_root(root)
    print(f"Format gate — {len(files)} file(s); {note}")
    return report_findings("Format gate", findings, trial_mode(root))


if __name__ == "__main__":
    sys.exit(main())
