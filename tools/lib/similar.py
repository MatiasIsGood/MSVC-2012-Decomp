"""Finished functions whose original code resembles another function's: where to look for how something was written.

Every function of c2.dll becomes a set of features taken from its machine code: the instructions in runs of three, with
registers, stack offsets and branch targets left out, and what it calls and which globals and thread-local variables it
uses. A feature counts for more the fewer functions have it. The score is the cosine of the two sets, 0 to 100.

Measured on 179 finished functions (2026-12-20), by how alike the sources are (difflib, 0 to 1): from a score of 20 up, the
best suggestion 0.56 against 0.39 for a finished function of the same object file and about the same size; below 20 hardly
better than that neighbour (0.30 against 0.27), so nothing under 20 is suggested.
"""
import collections, functools, hashlib, json, math, os, re

import compare
from target import FUNCTIONS, GLOBALS, ROOT

CACHE = os.path.join(ROOT, "work", "similar.json")
REG = re.compile(r"\b(?:e?(?:ax|bx|cx|dx|si|di|bp|sp)|[abcd][lh])\b")
STACK = re.compile(r"\[(?:ebp|esp)(?: [+-] \w+)?\]")


def features(image, f):
    """Counter of the features of one function, its cold pieces included."""
    import check
    out = collections.Counter()
    names = compare.Names(image)
    for va, n in [(f.va, f.size)] + f.cold:
        run = []
        for i in check.instructions(image, image.bytes(va, n), va):
            ops, m = i.op_str, i.mnemonic
            for k in range(i.size - 3):
                if i.address + k in image.rel:
                    t = image.dword(i.address + k)
                    ops = ops.replace(hex(t), "ADDR")
                    if not va <= t < va + n:
                        out["ref " + names.at(t)] += 1
            if m == "call" or m == "jmp":
                g = image.by_va.get(int(ops, 16)) if ops.startswith("0x") else None
                if g and g.va != f.va:
                    out["call " + g.name] += 1
                ops = "F" if ops.startswith("0x") else ops
            elif m[0] == "j" or m.startswith("loop"):
                ops = ""
            m = "jcc" if m[0] == "j" and m != "jmp" else m
            # thread-local variables: `mov eax, [ecx + 0x1073c]`, offsets no structure reaches
            for d in re.findall(r"\+ (0x[0-9a-f]{4,5})\]", ops):
                out["tls " + d] += 1
            run.append("%s %s" % (m, REG.sub("r", STACK.sub("[stack]", ops))))
        for a in range(max(len(run) - 2, 1)):
            out["code " + " | ".join(run[a:a + 3])] += 1
    return out


@functools.lru_cache(None)
def index(image):
    """{va: {feature number: weight}} of every function, unit length. Kept in work/; made anew when the tables change."""
    key = hashlib.sha256(b"".join(open(p, "rb").read() for p in (FUNCTIONS, GLOBALS, __file__))).hexdigest()
    try:
        d = json.load(open(CACHE))
        if d["key"] == key:
            return {int(v): dict(zip(*x)) for v, x in d["index"].items()}
    except (OSError, ValueError, KeyError):
        pass
    raw = {f.va: features(image, f) for f in image.functions}
    have = collections.Counter(k for c in raw.values() for k in c)
    num, out = {}, {}
    for va, c in raw.items():
        w = {k: (1 + math.log(n)) * math.log(len(raw) / have[k]) for k, n in c.items()}
        size = math.sqrt(sum(x * x for x in w.values())) or 1
        out[va] = {num.setdefault(k, len(num)): round(x / size, 4) for k, x in w.items() if have[k] > 1}
    with open(CACHE + ".%d" % os.getpid(), "w") as g:
        json.dump({"key": key, "index": {v: [list(x), list(x.values())] for v, x in out.items()}}, g)
    os.replace(g.name, CACHE)
    return out


def similar(image, va, among, limit=5, least=20):
    """[(score, va)] of the functions in `among` most like va, best first."""
    ix = index(image)
    me = ix.get(va, {})
    out = [(round(100 * sum(w * ix[o][k] for k, w in me.items() if k in ix[o])), o) for o in among if o != va and o in ix]
    return sorted((x for x in out if x[0] >= least), key=lambda x: (-x[0], x[1]))[:limit]
