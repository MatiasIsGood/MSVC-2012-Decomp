#!/usr/bin/env python3
"""Does the comparison notice a wrong byte? Changes every byte of every matched function, one at a time, and lists the
changed versions that still pass. Run it after touching tools/lib/compare.py. Nothing may pass as exact; what passes as
layout is printed for reading (a jump to another copy of the same instructions is right to pass)."""
import os, struct, sys

sys.path[:0] = [os.path.join(os.path.dirname(os.path.abspath(__file__)), p) for p in ("lib", ".")]
import build, check, compare, markers, target

image, tried, passed, wrong, unread = target.Image(), 0, 0, 0, 0


class Changed:
    def __init__(self, code, b):
        self.obj, self.sym, self.name, self.rel, self.bytes = code.obj, code.sym, code.name, code.rel, b


for va, (state, _n, path) in sorted(markers.read()[0].items()):
    if state == "open":
        continue
    f = image.by_va[va]
    code = check.pick(image, build.build(path), f)
    for i in range(len(code.bytes)):
        for x in (1, 2, 8, 0x80):
            b = bytearray(code.bytes)
            b[i] ^= x
            c = Changed(code, bytes(b))
            tried += 1
            if not compare.exact(image, f, c):
                wrong += 1
                print("WRONG: 0x%08x +%x ^%x passes as exact" % (va, i, x))
                continue
            try:
                same = not compare.layout(image, f, c)
            except (struct.error, KeyError):     # the damaged code cannot be read: not a pass
                unread += 1
                continue
            if same:
                passed += 1
                print("0x%08x +%x ^%x passes as layout" % (va, i, x))
print("%d changed versions: %d pass as exact, %d as layout, %d cannot be read" % (tried, wrong, passed, unread))
sys.exit(1 if wrong else 0)
