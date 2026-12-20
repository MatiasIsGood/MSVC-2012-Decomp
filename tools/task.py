#!/usr/bin/env python3
"""Find a function to work on, or read what is known about one.

  python3 tools/task.py                       the list: register coloring first, then the other decisions, then the rest
  python3 tools/task.py --first               only the decision functions (data/first.csv)
  python3 tools/task.py --group scheduling    one group (data/priority.csv)     --groups lists them
  python3 tools/task.py --object ncolor.obj   one object file
  python3 tools/task.py --max-size 64         small ones; --min-size N
  python3 tools/task.py --easy                only functions never run while the compiler was profiled (see docs/PLAN.md)
  python3 tools/task.py --open                ones somebody started: the notes say what still differs
  python3 tools/task.py --library             instantiations of the C++ library (the source is in the headers)
  python3 tools/task.py 0x100e4df0            one function: object file, profile, state, its disassembly,
                                              similar finished functions, and a c2scope hint for an open one

In the list: the functions of data/first.csv before all others, by tier: the coloring the 2005 and 2008 compilers use, the
new coloring, then scheduling, shared values, addresses, loops and inlining. After them the groups of data/priority.csv,
each with functions the 2005 or 2008 compiler has too (marked 05, 08) first, then size band, then those a byte-exact match
is most likely for (never run, then run without a cold piece, then split). Among equals the order is new on every run (--seed S repeats one), so people and agents starting together, even
under one name on one machine, pick different ones. Functions claimed in an open pull
request are hidden (they are on the `claims` branch).
"""
import argparse, csv, os, random, subprocess, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "lib"))
import markers, target
from target import ROOT


def groups():
    with open(os.path.join(ROOT, "data", "priority.csv"), newline="") as f:
        rows = list(csv.DictReader(f))
    return rows, {o + ".obj": r for r in rows for o in r["objects"].split()}


def first():
    """{va: (tier, group)} of the functions that decide something: handed out before all others."""
    with open(os.path.join(ROOT, "data", "first.csv"), newline="") as f:
        return {int(r["va"], 16): (int(r["tier"]), r["group"]) for r in csv.DictReader(f)}


def claims():
    """{va: pull request number} from origin's `claims` branch, quietly empty when there is none."""
    g = lambda *a: subprocess.run(["git", "-C", ROOT, *a], capture_output=True, text=True, timeout=30)
    try:
        if g("remote", "get-url", "origin").returncode:
            return {}
        g("fetch", "-q", "origin", "+claims:refs/remotes/origin/claims")
        out = g("show", "refs/remotes/origin/claims:claims.txt").stdout
    except (OSError, subprocess.TimeoutExpired):
        return {}
    r = {}
    for l in out.splitlines():
        p = l.split()
        if len(p) >= 2 and not l.startswith("#"):
            r[int(p[0], 16)] = p[1]
    return r


def kind(f):
    return "never run" if not f.trained else "split" if f.cold else "run"


def seed():
    return os.urandom(16).hex()


def band(n):
    return next(i for i, b in enumerate((32, 64, 128, 256, 512, 1024, 1 << 30)) if n <= b)


def one(what):
    import check, compare
    im = target.Image()
    f = im.find(what)
    g, d = groups()[1].get(f.object), first().get(f.va)
    print("0x%08x  %s" % (f.va, f.name))
    for n in f.names[1:9]:
        print("            also %s" % n)
    print("object file %s%s" % (f.object, " (%s: %s)" % (g["group"], g["why"]) if g else ""))
    if d:
        print("first       %s (data/first.csv, tier %d)" % (d[1], d[0]))
    print("size        %d bytes%s" % (f.total, " (%d of them in the cold area)" % (f.total - f.size) if f.cold else ""))
    print("profile     " + {"never run": "never run while the compiler was profiled: compiled for size, so a byte-exact match is likely with the right source",
                            "run": "run while the compiler was profiled: the order of its blocks may follow the profile",
                            "split": "run while the compiler was profiled, and its rare blocks were moved away: it needs its block placement proven (docs/acceptance.md)"}[kind(f)])
    if f.older:
        print("also in     the %s compiler, by name" % " and ".join(f.older))
    m = markers.read()[0].get(f.va)
    if m:
        print("state       %s in %s  %s" % (m[0], m[2], m[1]))
    else:
        o = f.object.split(":")[-1].replace(".obj", "")
        print("state       not started: put it in src/%s/<topic>.cpp under the line `// @ 0x%08x open`" % (o, f.va))
    c = claims().get(f.va)
    if c:
        print("claimed     in pull request #%s" % c)
    print()
    for l in check.lines(im, im.bytes(f.va, f.size), f.va):
        print("  " + l)
    for va, n in f.cold:
        print("  -- cold piece at %08x" % va)
        for l in check.lines(im, im.bytes(va, n), va):
            print("  " + l)
    near(im, f)


def near(im, f):
    """Finished functions that resemble this one, and the published c2scope hint."""
    import hints, similar
    marks = markers.read()[0]
    done = [v for v, m in marks.items() if m[0] in ("exact", "forced")]
    print("\nsimilar     finished functions whose original code is most like this one's (100: the same)")
    found = similar.similar(im, f.va, done)
    for score, v in found:
        print("  %3d  0x%08x %-40s %s" % (score, v, target.base_name(im.by_va[v].name)[:40], marks[v][2]))
    if not found:
        print("  none close enough to help: read the neighbours in src/%s/" % f.object.split(":")[-1].replace(".obj", ""))
    m = marks.get(f.va)
    if not m or m[0] != "open":
        return
    print("\nc2scope     what forcing one choice of the compiler changes (AGENTS.md, *Hints*)")
    h = hints.published().get(f.va)
    if not h:
        print("  no published hint; `python3 tools/hints.py 0x%08x` works one out" % f.va)
        return
    for l in hints.say(h):
        print("  " + l)
    if h["file"] != m[2] or h["source"] != hints.digest(m[2]):
        print("  (for an older version of the source: `python3 tools/hints.py 0x%08x` works it out again)" % f.va)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("what", nargs="?")
    ap.add_argument("--group")
    ap.add_argument("--groups", action="store_true")
    ap.add_argument("--first", action="store_true")
    ap.add_argument("--object")
    ap.add_argument("--min-size", type=int, default=0)
    ap.add_argument("--max-size", type=int, default=1 << 30)
    ap.add_argument("--open", action="store_true")
    ap.add_argument("--easy", action="store_true")
    ap.add_argument("--library", action="store_true")
    ap.add_argument("--all", action="store_true", help="include objects in no group")
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--seed", help="repeat the order of an earlier run (it prints its seed)")
    a = ap.parse_args()
    rows, by_obj = groups()
    if a.groups:
        for r in rows:
            print("%-22s %s\n%22s (%s)" % (r["group"], r["why"], "", r["objects"]))
        return
    if a.what:
        return one(a.what)
    marks, taken, lead = markers.read()[0], claims(), first()
    if a.group and a.group not in {r["group"] for r in rows}:
        sys.exit("no such group; --groups lists them")
    out = []
    for f in target.functions():
        g = by_obj.get(f.object)
        m = marks.get(f.va)
        if not f.names or ":" in f.object or f.va in taken or f.library != a.library:
            continue
        if not a.min_size <= f.total <= a.max_size or (m is not None) != a.open or (m and m[0] != "open"):
            continue
        if a.easy and f.trained:
            continue
        if a.object and f.object != a.object or a.group and (not g or g["group"] != a.group):
            continue
        d = lead.get(f.va)
        if a.first and not d:
            continue
        if not d and not g and not (a.all or a.object or a.library or a.open):
            continue
        out.append((d[0] if d else 100 + int(g["rank"]) if g else 999, 0 if d or f.older else 1, 0 if d else band(f.total), 0 if not f.trained else 1 if not f.cold else 2, f, d, g, m))
    s = a.seed or seed()
    r = random.Random(s)
    r.shuffle(out)
    out.sort(key=lambda x: x[:4])
    print("%d functions%s (--seed %s)" % (len(out), "" if len(out) <= a.limit else ", the first %d" % a.limit, s))
    for _r, _o, _k, _b, f, d, g, m in out[:a.limit]:
        older = " ".join(x[2:] for x in f.older)
        print("0x%08x %6d  %-9s %-5s %-15s %-37s %s%s" % (f.va, f.total, kind(f), older, f.object, d[1] if d else g["group"] if g else "",
              target.base_name(f.name)[:60], "\n             " + m[1] if m and m[1] else ""))


if __name__ == "__main__":
    main()
