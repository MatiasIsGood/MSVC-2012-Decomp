#!/usr/bin/env python3
"""Hints for open functions: which one choice of the compiler, when forced, brings our source closest to the original.

  python3 tools/hints.py 0x10192be0 ...         work them out now, with the source as it is
  python3 tools/hints.py --shard 2/8 --out F    every open function of shard 2 of 8 (the Hints workflow)
  options: --c2scope DIR (default ../c2scope, set up as AGENTS.md says), --jobs N (3)

Each function is compiled as it stands and then once per line of TRIES, with c2scope's forced compiler; then c2scope's
derive17.py looks for the registers (ordinary files only, not `// build: ltcg`). The measure is the number of
instructions that differ from the original's, as tools/check.py shows them. A hint says where to look. It proves
nothing: a proof is tools/prove_layout.py's, and goes into the marker.

`task.py ADDRESS` prints the published hints (the `hints` branch), with a warning when the source has changed since.
"""
import argparse, concurrent.futures as cf, difflib, functools, hashlib, json, os, re, shutil, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
# lines a marker may carry (docs/acceptance.md), in the order they are to be preferred when they do equally well
TRIES = (("frame:align=pad", "frame", "align pad"), ("shrinkwrap:off", "shrinkwrap", "off"), ("speed:off", "speed", "off"),
         ("speed:on", "speed", "on"))


def digest(path):
    """What a hint was worked out from: the function's source file."""
    return hashlib.sha256(open(os.path.join(ROOT, path), "rb").read()).hexdigest()[:12]


def load(c2scope):
    global prove, check, markers, target, build
    sys.path.insert(0, os.path.join(c2scope, "tools"))
    import prove_layout as prove
    prove.load(ROOT)
    import build, check, markers, target


def differing(image, f, code):
    """(instructions that differ, the first difference)"""
    a = check.lines(image, image.bytes(f.va, f.size), f.va)
    for va, n in f.cold:
        a += check.lines(image, image.bytes(va, n), va)
    b = check.lines(image, code.bytes, f.va, code.rel, [p[2] for p in getattr(code, "pieces", [])])
    key = lambda l: [re.sub(r"0x1[0-9a-f]{7}|  ;.*", "", x) for x in l]
    n, first = 0, ""
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, key(a), key(b), autojunk=False).get_opcodes():
        if tag != "equal":
            n += max(i2 - i1, j2 - j1)
            squeeze = lambda l: re.sub(r"\s+", " ", l[0]) if l else "nothing"
            first = first or "`%s` in the original, `%s` in ours" % (squeeze(a[i1:i2]), squeeze(b[j1:j2]))
    return n, first


def registers(c2scope, va, keep):
    """The `reg` lines derive17.py finds, as --force arguments."""
    out = os.path.join(keep, "reg.txt")
    try:
        subprocess.run([sys.executable, os.path.join(c2scope, "tools", "derive17.py"), "--repo", ROOT, "0x%08x" % va,
                        "--max-compiles", "12", "--write", out, "--keep", os.path.join(keep, "d")],
                       capture_output=True, timeout=240)
        return [l.split()[2:4] for l in open(out) if l.startswith("reg ")]
    except (OSError, subprocess.TimeoutExpired):
        return []


@functools.lru_cache(None)
def image_():
    return target.Image()


def work(c2scope, va, path):
    """One function's hint: a dict, `error` in it when there is none."""
    image, keep = image_(), tempfile.mkdtemp(prefix="hint_")
    f, r = image.by_va[va], {"va": "0x%08x" % va, "file": path, "source": digest(path)}
    try:
        def trial(lines, name):
            """(state, differing instructions, first difference), or None when the line did not apply"""
            log, objs = prove.compile_(ROOT, path, lines, os.path.join(keep, name))
            if lines and not re.search(r"\bapplied\b", log):
                return None
            code = check.pick(image, objs, f)
            return (check.judge(image, f, code)[0],) + differing(image, f, code) if code else None
        base = check.pick(image, prove.compile_(ROOT, path, [], os.path.join(keep, "base"))[1], f)
        if not base:
            return dict(r, error="the file compiles no function that stands for it")
        r.update(zip(("state", "differ", "first"), (check.judge(image, f, base)[0],) + differing(image, f, base)))
        tries = {}
        for k, (arg, kind, rest) in enumerate(TRIES):
            t = trial(["%s %s %s" % (kind, base.name, rest)], "t%d" % k)
            if t:
                tries[arg] = t[:2]
        if not build.settings(open(os.path.join(ROOT, path), errors="replace").read())[0]:
            regs = registers(c2scope, va, keep)
            t = regs and trial(["reg %s %s %s" % (base.name, v, e) for v, e in regs], "regs")
            if t:
                tries[" ".join("reg:%s=%s" % (v, e) for v, e in regs)] = t[:2]
        r["tries"] = tries
        return r
    except (Exception, SystemExit) as e:
        return dict(r, error=re.sub(r"\s+", " ", str(e))[:200] or type(e).__name__)
    finally:
        shutil.rmtree(keep, ignore_errors=True)


def say(r):
    """The hint in words, as lines."""
    if "error" in r:
        return ["none: " + r["error"]]
    n, out = r["differ"], []
    if r["state"] == "exact":
        return ["the source is byte-exact as it stands: run `python3 tools/check.py %s --record`" % r["va"]]
    if r["state"] == "layout":
        return ["only the block order differs: c2scope's `tools/prove_layout.py %s --record` may prove it" % r["va"]]
    force = lambda arg: " ".join("--force " + x for x in arg.split())
    order = [t[0] for t in TRIES]
    rank = lambda x: ({"exact": 0, "layout": 1}.get(x[1][0], 2), x[1][1], order.index(x[0]) if x[0] in order else 9)
    best = sorted(r["tries"].items(), key=rank)
    out.append("%d instructions differ; the first: %s" % (n, r["first"]))
    better = [(a, t) for a, t in best if t[0] != "differs" or t[1] < n]
    for a, (state, k) in better[:3]:
        out.append("with `%s` %s" % (force(a), {"exact": "it is byte-exact: add --record in prove_layout.py", "layout":
                   "only the block order differs"}.get(state, "%d differ" % k)))
        if state == "layout":
            out[-1] += "; try prove_layout.py %s %s --record" % (r["va"], " ".join("--with " + x for x in a.split()))
    if not better:
        out.append("no line that was tried brings it closer (%s): what is left is the block order, the source, or a choice "
                   "not tried here" % (", ".join(a if a in order else "registers" for a, _t in best) or "none applied"))
    elif better[0][1][0] == "differs" and better[0][1][1] * 2 > n:
        out.append("more than half of the difference stays: the block order, the source, or a choice not tried here")
    return out


def published():
    """({address: hint}, where they come from) from origin's `hints` branch, quietly empty when there is none."""
    g = lambda *a: subprocess.run(["git", "-C", ROOT, *a], capture_output=True, text=True, timeout=30)
    try:
        g("fetch", "-q", "origin", "+hints:refs/remotes/origin/hints")
        t = g("show", "refs/remotes/origin/hints:hints.jsonl").stdout
    except (OSError, subprocess.TimeoutExpired):
        return {}
    return {int(r["va"], 16): r for r in map(json.loads, t.splitlines())}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("va", nargs="*")
    ap.add_argument("--c2scope", default=os.path.join(ROOT, "..", "c2scope"))
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--shard", help="N/M: every M-th open function, from the N-th (1 to M)")
    ap.add_argument("--out", help="write the hints there, one JSON object per line")
    a = ap.parse_args()
    a.c2scope = os.path.abspath(a.c2scope)
    if not os.path.isfile(os.path.join(a.c2scope, "tools", "prove_layout.py")):
        sys.exit("no c2scope in %s: AGENTS.md, *Forcing*, says how to set it up (or give --c2scope DIR)" % a.c2scope)
    if bool(a.va) == bool(a.shard):
        sys.exit("give addresses, or --shard N/M")
    load(a.c2scope)
    marks = markers.read()[0]
    if a.shard:
        n, m = map(int, a.shard.split("/"))
        todo = sorted(v for v, x in marks.items() if x[0] == "open")[n - 1::m]
    else:
        todo = [int(x, 16) for x in a.va]
        for v in todo:
            if v not in marks:
                sys.exit("0x%08x has no marker in src/: a hint needs source to compile" % v)
    out = open(a.out, "w") if a.out else None
    with cf.ProcessPoolExecutor(a.jobs, initializer=load, initargs=(a.c2scope,)) as ex:
        for k, r in enumerate(ex.map(work, [a.c2scope] * len(todo), todo, [marks[v][2] for v in todo])):
            if out:
                out.write(json.dumps(r) + "\n"); out.flush()
                if k % 20 == 19:
                    print("%d of %d" % (k + 1, len(todo)), flush=True)
            else:
                print(r["va"] + "\n  " + "\n  ".join(say(r)), flush=True)


if __name__ == "__main__":
    main()
