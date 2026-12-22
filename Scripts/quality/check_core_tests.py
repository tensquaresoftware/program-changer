#!/usr/bin/env python3
"""Require a JUCE-free Core header to be included by a test translation unit.

Usage:
  python3 check_core_tests.py --root .
  python3 check_core_tests.py --self-test
"""

from __future__ import annotations

import argparse
import sys
import tempfile
from pathlib import Path

from gate_support import report_findings, trial_mode

JUCE_INCLUDE_MARKERS = ("juce_", "juce_audio", "PluginEditor.h")


def header_needs_test(path: Path) -> bool:
    text = path.read_text(encoding="utf-8", errors="replace")
    return not any(marker in text for marker in JUCE_INCLUDE_MARKERS)


def scan_root(root: Path) -> list[str]:
    source = root / "Source"
    tests = root / "Tests"
    if not source.is_dir():
        return []
    test_text = ""
    if tests.is_dir():
        chunks = [
            path.read_text(encoding="utf-8", errors="replace")
            for path in sorted(tests.glob("*.cpp"))
        ]
        test_text = "\n".join(chunks)
    findings: list[str] = []
    for header in sorted(source.glob("*.h")):
        if not header_needs_test(header):
            continue
        needle = header.name
        if needle not in test_text:
            findings.append(f"Source/{header.name}: no Tests/*.cpp includes this Core header")
    cmake = root / "CMakeLists.txt"
    if cmake.is_file():
        cmake_text = cmake.read_text(encoding="utf-8", errors="replace")
        if "Program-ChangerTests" not in cmake_text:
            findings.append("CMakeLists.txt: Program-ChangerTests target missing")
        if "juce_add_plugin" in cmake_text and "Program-ChangerTests" in cmake_text:
            tests_block = cmake_text.split("Program-ChangerTests", 1)[1]
            if "juce_" in tests_block.split("add_test", 1)[0]:
                findings.append("CMakeLists.txt: Core tests should stay free of JUCE linkage")
    return findings


def self_test() -> int:
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        (root / "Source").mkdir()
        (root / "Tests").mkdir()
        (root / "Source" / "Tone.h").write_text("#pragma once\nclass Tone {};\n", encoding="utf-8")
        (root / "CMakeLists.txt").write_text("add_executable(Program-ChangerTests)\n", encoding="utf-8")
        if not scan_root(root):
            print("self-test failed: missing test include should be reported")
            return 1
        (root / "Tests" / "TestTone.cpp").write_text('#include "Tone.h"\n', encoding="utf-8")
        leftover = [item for item in scan_root(root) if "Tone.h" in item]
        if leftover:
            print("self-test failed: included Core header should pass")
            return 1
    print("check_core_tests self-test OK.")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description="Core headers without GUI need tests")
    parser.add_argument("--root", default=".")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args()
    if args.self_test:
        return self_test()
    root = Path(args.root).resolve()
    print("Core-test gate — JUCE-free headers")
    return report_findings("Core-test gate", scan_root(root), trial_mode(root))


if __name__ == "__main__":
    sys.exit(main())
