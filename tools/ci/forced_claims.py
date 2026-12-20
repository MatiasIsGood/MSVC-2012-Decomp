#!/usr/bin/env python3
"""The forced markers a pull request has to prove: forced_claims.py BASE.json [CHANGED.txt]
BASE.json: main's markers (gate.py --list). CHANGED.txt: the source files the pull request changes (pr_files.py).
One address per line: the markers it adds or changes, and every forced function its changes can reach: those of a changed
source file, or all of them when it changes a header. With --all every forced marker of the tree. The check proves them
with c2scope's tools/prove_layout.py (docs/acceptance.md)."""
import json, os, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "lib"))
import markers


def claims(base=None, changed=()):
    marks = markers.read()[0]
    full = {int(k, 16): v for k, v in json.load(open(base)).items()} if base else {}
    every = base is None or any(p.endswith((".h", ".hpp", ".inl", ".inc")) for p in changed)
    return [va for va, m in sorted(marks.items()) if m[0] == "forced" and (
        every or m[2] in changed or full.get(va) != "forced " + m[1])]


if __name__ == "__main__":
    changed = open(sys.argv[2], encoding="utf-8").read().splitlines() if len(sys.argv) > 2 else ()
    for va in claims(None if sys.argv[1] == "--all" else sys.argv[1], set(changed)):
        print("0x%08x" % va)
