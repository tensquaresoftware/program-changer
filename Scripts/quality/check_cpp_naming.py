#!/usr/bin/env python3
"""Check private members end with '_' in Source/ and Tests/.

Does not judge JUCE headers or framework override names.

Usage:
  python3 check_cpp_naming.py --root .
  python3 check_cpp_naming.py --self-test
"""

from __future__ import annotations

import argparse
import re
import sys
import tempfile
from pathlib import Path

from gate_support import collect_scope_files, report_findings, strip_comments_and_strings, trial_mode

MEMBER_RE = re.compile(
    r"^(?!\s*(?:static|using|typedef|return)\b)"
    r"\s*.+?\b([A-Za-z_]\w*)\s*(?:=[^;]*)?;\s*$"
)
ACCESS_RE = re.compile(r"^\s*(public|private|protected)\s*:")
CLASS_RE = re.compile(r"^\s*(class|struct)\s+([A-Za-z_]\w*)")
SKIP_LINE_RE = re.compile(r"JUCE_DECLARE_|^\s*#|^\s*friend\b")


def findings_for_text(rel: str, text: str) -> list[str]:
    findings: list[str] = []
    cleaned = strip_comments_and_strings(text)
    access = "private"
    brace_depth = 0
    class_depth: int | None = None
    class_opened = False
    for idx, raw in enumerate(cleaned.splitlines(), start=1):
        if CLASS_RE.match(raw):
            access = "private" if raw.lstrip().startswith("class") else "public"
            class_depth = brace_depth
            class_opened = False
        access_match = ACCESS_RE.match(raw)
        if access_match:
            access = access_match.group(1)
        if (
            class_opened
            and access == "private"
            and "(" not in raw
            and not SKIP_LINE_RE.search(raw)
        ):
            match = MEMBER_RE.match(raw)
            if match:
                name = match.group(1)
                if name not in {"public", "private", "protected"} and not name.endswith("_"):
                    findings.append(f"{rel}:{idx}: private member '{name}' needs trailing '_'")
        brace_depth += raw.count("{") - raw.count("}")
        if class_depth is not None and brace_depth > class_depth:
            class_opened = True
        if class_opened and class_depth is not None and brace_depth <= class_depth:
            class_depth = None
            class_opened = False
            access = "private"
    return findings


def scan_root(root: Path) -> list[str]:
    findings: list[str] = []
    for rel in collect_scope_files(root):
        text = (root / rel).read_text(encoding="utf-8", errors="replace")
        findings.extend(findings_for_text(rel, text))
    return findings


def self_test() -> int:
    bad = "class Sample {\nprivate:\n    int count;\n};\n"
    good = "class Sample {\nprivate:\n    int count_;\n};\n"
    override = (
        "class Sample {\npublic:\n"
        "    void paint(int) override;\nprivate:\n    int count_;\n};\n"
    )
    static_constant = (
        "class Sample {\nprivate:\n"
        "    static constexpr int kMidiChannel = 1;\n"
        "    int count_;\n};\n"
    )
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        (root / "Source").mkdir()
        (root / "Source" / "Bad.h").write_text(bad, encoding="utf-8")
        split = (
            "class Sample : public Base,\n"
            "               public Other\n"
            "{\n"
            "private:\n"
            "    int count;\n"
            "};\n"
        )
        if not findings_for_text("Source/Bad.h", bad):
            print("self-test failed: expected a finding on a private member without '_'")
            return 1
        if not findings_for_text("Source/Split.h", split):
            print("self-test failed: expected a finding when the class brace is on the next line")
            return 1
        if findings_for_text("Source/Good.h", good):
            print("self-test failed: trailing '_' should pass")
            return 1
        if findings_for_text("Source/Override.h", override):
            print("self-test failed: framework override should be ignored")
            return 1
        if findings_for_text("Source/Static.h", static_constant):
            print("self-test failed: indented static constant should be ignored")
            return 1
    print("check_cpp_naming self-test OK.")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description="Private members use trailing '_'")
    parser.add_argument("--root", default=".")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args()
    if args.self_test:
        return self_test()
    root = Path(args.root).resolve()
    files = collect_scope_files(root)
    print(f"Naming gate — {len(files)} file(s)")
    return report_findings("Naming gate", scan_root(root), trial_mode(root))


if __name__ == "__main__":
    sys.exit(main())
