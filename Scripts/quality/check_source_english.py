#!/usr/bin/env python3
"""Require ASCII in Source/ and Tests/. Non-ASCII is treated as a language risk.

Usage:
  python3 check_source_english.py --root .
  python3 check_source_english.py --self-test
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

from gate_support import collect_scope_files, report_findings, trial_mode


def findings_for_text(rel: str, text: str) -> list[str]:
    findings: list[str] = []
    for idx, line in enumerate(text.splitlines(), start=1):
        if any(ord(char) > 127 for char in line):
            findings.append(f"{rel}:{idx}: non-ASCII character in product source")
    return findings


def scan_root(root: Path) -> list[str]:
    findings: list[str] = []
    for rel in collect_scope_files(root):
        text = (root / rel).read_text(encoding="utf-8", errors="replace")
        findings.extend(findings_for_text(rel, text))
    return findings


def self_test() -> int:
    bad = 'label.setText("Numero", juce::dontSendNotification); // café\n'
    good = 'label.setText("Number", juce::dontSendNotification);\n'
    if not findings_for_text("Source/Bad.cpp", bad):
        print("self-test failed: expected a non-ASCII finding")
        return 1
    if findings_for_text("Source/Good.cpp", good):
        print("self-test failed: ASCII source should pass")
        return 1
    print("check_source_english self-test OK.")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description="ASCII-only product sources")
    parser.add_argument("--root", default=".")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args()
    if args.self_test:
        return self_test()
    root = Path(args.root).resolve()
    files = collect_scope_files(root)
    print(f"English gate — {len(files)} file(s)")
    return report_findings("English gate", scan_root(root), trial_mode(root))


if __name__ == "__main__":
    sys.exit(main())
