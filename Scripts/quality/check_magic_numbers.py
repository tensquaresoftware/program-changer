#!/usr/bin/env python3
"""Flag program-bound literals 0/127 and a bare MIDI channel argument.

Usage:
  python3 check_magic_numbers.py --root .
  python3 check_magic_numbers.py --self-test
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

from gate_support import collect_scope_files, report_findings, strip_comments_and_strings, trial_mode

BOUND_127_RE = re.compile(r"(?<![\w.])127(?:\.0+)?(?![\w.])")
BOUND_ZERO_RE = re.compile(
    r"setRange\s*\(\s*0(?:\.0+)?\b"
    r"|(?:currentProgram|programNumber|program)\s*(?:==|!=|<=|>=|<|>)\s*0\b"
    r"|>\s*0\b"
)
CHANNEL_RE = re.compile(r"programChange\s*\(\s*(\d+)\s*,")
KMAX_DEF_RE = re.compile(r"\bkMax\s*=")
KMIN_DEF_RE = re.compile(r"\bkMin\s*=")
NAMED_BOUND_RE = re.compile(r"\bkMin\b|\bkMax\b")


def findings_for_text(rel: str, text: str) -> list[str]:
    findings: list[str] = []
    cleaned = strip_comments_and_strings(text)
    for idx, line in enumerate(cleaned.splitlines(), start=1):
        if KMAX_DEF_RE.search(line) or KMIN_DEF_RE.search(line):
            continue
        if BOUND_127_RE.search(line) and not NAMED_BOUND_RE.search(line):
            findings.append(f"{rel}:{idx}: literal 127 should use ProgramNumber::kMax")
        if BOUND_ZERO_RE.search(line) and not NAMED_BOUND_RE.search(line):
            findings.append(f"{rel}:{idx}: program bound 0 should use ProgramNumber::kMin")
        channel = CHANNEL_RE.search(line)
        if channel and channel.group(1).isdigit():
            findings.append(f"{rel}:{idx}: MIDI channel literal should be a named constant")
    return findings


def scan_root(root: Path) -> list[str]:
    findings: list[str] = []
    for rel in collect_scope_files(root):
        text = (root / rel).read_text(encoding="utf-8", errors="replace")
        findings.extend(findings_for_text(rel, text))
    return findings


def self_test() -> int:
    bad = "slider.setRange(0.0, 127.0, 1.0);\nMidiMessage::programChange(1, 4);\n"
    good = (
        "static constexpr int kMax = 127;\n"
        "slider.setRange(ProgramNumber::kMin, ProgramNumber::kMax, 1.0);\n"
        "MidiMessage::programChange(kMidiChannel, program);\n"
    )
    if not findings_for_text("Source/Bad.cpp", bad):
        print("self-test failed: expected findings on 0/127 and channel 1")
        return 1
    if findings_for_text("Source/Good.cpp", good):
        print("self-test failed: named bounds and channel should pass")
        return 1
    print("check_magic_numbers self-test OK.")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description="Named program bounds and MIDI channel")
    parser.add_argument("--root", default=".")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args()
    if args.self_test:
        return self_test()
    root = Path(args.root).resolve()
    files = collect_scope_files(root)
    print(f"Magic-number gate — {len(files)} file(s)")
    return report_findings("Magic-number gate", scan_root(root), trial_mode(root))


if __name__ == "__main__":
    sys.exit(main())
