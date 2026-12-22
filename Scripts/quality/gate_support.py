#!/usr/bin/env python3
"""Shared helpers for Program-Changer trial quality gates."""

from __future__ import annotations

import json
import subprocess
from pathlib import Path

CPP_SUFFIXES = {".h", ".hpp", ".hh", ".cpp", ".cc", ".cxx"}
DEFAULT_SCOPES = ("Source/", "Tests/")


def load_config(root: Path) -> dict:
    path = root / "quality-gate.json"
    if not path.is_file():
        return {}
    return json.loads(path.read_text(encoding="utf-8"))


def trial_mode(root: Path) -> str:
    mode = str(load_config(root).get("trial_gates_mode", "report")).lower()
    return mode if mode in {"report", "block"} else "report"


def git_lines(root: Path, command: list[str]) -> list[str]:
    try:
        out = subprocess.check_output(
            command, cwd=root, text=True, stderr=subprocess.DEVNULL
        ).strip()
    except (subprocess.CalledProcessError, FileNotFoundError):
        return []
    return [line for line in out.splitlines() if line]


def collect_scope_files(root: Path, scopes: tuple[str, ...] = DEFAULT_SCOPES) -> list[str]:
    tracked = git_lines(root, ["git", "ls-files"])
    untracked = git_lines(root, ["git", "ls-files", "--others", "--exclude-standard"])
    names = tracked + untracked
    found: list[str] = []
    if names:
        for rel in names:
            norm = rel.replace("\\", "/")
            if any(norm.startswith(scope) for scope in scopes) and Path(norm).suffix.lower() in CPP_SUFFIXES:
                if (root / norm).is_file():
                    found.append(norm)
        return sorted(set(found))
    for scope in scopes:
        folder = root / scope.rstrip("/")
        if not folder.exists():
            continue
        for path in folder.rglob("*"):
            if path.is_file() and path.suffix.lower() in CPP_SUFFIXES:
                found.append(str(path.relative_to(root)).replace("\\", "/"))
    return sorted(set(found))


def strip_comments_and_strings(text: str) -> str:
    out: list[str] = []
    i = 0
    n = len(text)
    while i < n:
        if text.startswith("//", i):
            while i < n and text[i] != "\n":
                out.append(" ")
                i += 1
            continue
        if text.startswith("/*", i):
            out.extend("  ")
            i += 2
            while i < n and not text.startswith("*/", i):
                out.append("\n" if text[i] == "\n" else " ")
                i += 1
            if i < n:
                out.extend("  ")
                i += 2
            continue
        if text[i] in {'"', "'"}:
            quote = text[i]
            out.append(" ")
            i += 1
            while i < n:
                if text[i] == "\\":
                    out.extend("  ")
                    i += 2
                    continue
                char = text[i]
                out.append("\n" if char == "\n" else " ")
                i += 1
                if char == quote:
                    break
            continue
        out.append(text[i])
        i += 1
    return "".join(out)


def report_findings(title: str, findings: list[str], mode: str) -> int:
    print(f"{title} — {len(findings)} finding(s)")
    for item in findings:
        print(f"  {item}")
    if not findings:
        print(f"{title} OK.")
        return 0
    if mode == "report":
        print(f"{title} REPORT ONLY — findings do not fail the command.")
        return 0
    print(f"{title} FAILED.", flush=True)
    return 1
