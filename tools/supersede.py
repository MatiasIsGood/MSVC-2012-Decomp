#!/usr/bin/env python3
"""Delete the older, worse attempts at functions that a better match has replaced.

  python3 tools/supersede.py            delete them, then bring the bookkeeping files up to date (tools/manifests.py)
  python3 tools/supersede.py --dry-run  only say what would go

When two files mark one function, the better marker counts (exact > forced > layout > open; tools/lib/markers.py) and
CI lets the better one merge beside the old one. This removes the old one: its marker, the comment lines right above
it, and its body down to the first `}` at the start of a line (or a one-line body). When the rest of its file still
calls the function, its declaration takes the body's place (a class member needs none); when it cannot find where the body ends, it leaves the copy
and says so. A file left with no
marker at all is deleted. The superseded workflow runs this after every merge into main.
"""
import argparse, os, re, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "lib"))
import markers, target
from target import ROOT


def cut(text, va, declare=False):
    """text without the function marked as va, or None when its extent is unclear. declare: leave the function's
    declaration in its place (the rest of the file calls it)."""
    lines = text.split("\n")
    at = [i for i, l in enumerate(lines) if re.match(r"\s*//\s*@\s*0x%08x\b" % va, l, re.I)]
    if len(at) != 1:
        return None
    i = at[0]
    start = i
    while start > 0 and lines[start - 1].lstrip().startswith("//"):
        start -= 1
    end = next((j for j in range(i + 1, len(lines)) if lines[j] in ("}", "};")), None)
    nxt = next((j for j in range(i + 1, len(lines)) if lines[j].strip() and not lines[j].lstrip().startswith("//")), None)
    if nxt is not None and "{" in lines[nxt] and lines[nxt].rstrip().endswith("}") and \
            lines[nxt].count("{") == lines[nxt].count("}"):
        end = nxt                                         # a one-line body: `int F(int a) { return 0; }`
    if end is None or any(markers.LINE.match(l) for l in lines[i + 1:end]):
        return None
    if start > 0 and end + 1 < len(lines) and not lines[start - 1].strip() and not lines[end + 1].strip():
        end += 1                                          # one of the two blank lines around it goes too
    keep = []
    if declare:
        head = []
        for l in lines[nxt:end + 1]:
            head.append(l.split("{")[0])
            if "{" in l:
                break
        decl = " ".join(x.strip() for x in head).strip()
        if not decl or "(" not in decl:
            return None
        keep = [decl + ";"]
    return "\n".join(lines[:start] + keep + lines[end + 1:])


def code_only(text):
    """text without its comments (a name in a comment calls nothing)."""
    return re.sub(r"//[^\n]*|/\*.*?\*/", "", text, flags=re.S)


def defined_names(text, va):
    """The identifiers the definition under the marker for va declares (`F` in `int __fastcall F(...)`, `C::F` -> F)."""
    lines = text.split("\n")
    at = [i for i, l in enumerate(lines) if re.match(r"\s*//\s*@\s*0x%08x\b" % va, l, re.I)]
    for l in lines[at[0] + 1:at[0] + 6] if at else []:
        if l.strip().startswith("//"):
            continue
        m = re.search(r"([A-Za-z_]\w*)\s*\(", l)
        return [m.group(1)] if m else []
    return []


def is_member(text, va):
    """Whether the definition under the marker for va has a qualified name (`bool C::F(...)`)."""
    lines = text.split("\n")
    at = [i for i, l in enumerate(lines) if re.match(r"\s*//\s*@\s*0x%08x\b" % va, l, re.I)]
    head = " ".join(l for l in lines[at[0] + 1:at[0] + 12] if not l.lstrip().startswith("//")) if at else ""
    return bool(re.search(r"::\s*(~?\w+|operator[^(]*)\s*$", head.split("(")[0]))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args()
    marks, problems = markers.read()
    if problems:
        sys.exit("\n".join(problems))
    names = {f.va: f.name for f in target.functions()}
    changed = 0
    for va, (state, path) in sorted(markers.SUPERSEDED.items()):
        full = os.path.join(ROOT, path)
        text = open(full, encoding="utf-8").read()
        new = cut(text, va)
        name = (names.get(va) or "").split("::")[-1]
        ids = {name} | set(defined_names(text, va))   # the list's name may be decorated (?F@@YI..): the source's too
        used = sorted(n for n in ids if n and new is not None and re.search(r"\b%s\b" % re.escape(n), code_only(new)))
        # called in this file: its declaration stays, but not a member's (`C::F`): its class declares it already, and a
        # second declaration outside the class does not compile
        if used and not is_member(text, va):
            new = cut(text, va, declare=True)
        why = "cannot tell where its body ends" if new is None else ""
        if why:
            print("kept    0x%08x %s in %s: %s" % (va, state, path, why))
            continue
        left = markers.parse(new)[0]
        print("%s 0x%08x %s in %s (now %s in %s)%s" % ("would remove" if a.dry_run else "removed", va, state, path,
              marks[va][0], marks[va][2], "" if left else "; the file is left with no marker and goes"))
        changed += 1
        if not a.dry_run:
            if left:
                open(full, "w", encoding="utf-8").write(new)
            else:
                os.remove(full)
    if changed and not a.dry_run:
        import subprocess
        subprocess.run([sys.executable, os.path.join(ROOT, "tools", "manifests.py")], check=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
