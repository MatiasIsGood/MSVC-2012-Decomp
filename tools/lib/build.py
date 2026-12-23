"""Compile a source file with cl 17.00.61030 (under wine, or natively on Windows) and hand back its functions.

Every file is compiled with BASE. `// build:` lines at the top of the file add to it:

  // build: ltcg        compile with /GL and link the file by itself with /LTCG. c2.dll was built that way: the compiler
                        then sees callers and callees together, drops arguments nobody reads, and calls imported
                        functions directly. Names the file only declares are given empty stand-ins for the link.
  // build: /O2 ...     more compiler options, from the list in OPTIONS

Nothing that comes out is ever run. Objects go to work/obj, keyed by the contents of everything they depend on.
"""
import hashlib, os, re, struct, subprocess, tempfile

import coff
from target import ROOT

WORK = os.path.join(ROOT, "work")
CL, LINK = (os.path.join(WORK, "vc11", "bin", x) for x in ("cl.exe", "link.exe"))
BASE = ["/nologo", "/c", "/O1", "/Oy-", "/Gy", "/Gr", "/GS-", "/MD", "/EHsc", "/arch:IA32", "/W1", "/wd4530",
        "/Isrc\\include", "/Iwork\\vc11\\include", "/X"]
OPTIONS = re.compile(r"/(O[12xdst]|Ob[012]|Oy-?|Oi-?|GS-?|GF-?|GR-?|EHsc|EHs-c-|arch:(IA32|SSE2?)|fp:(precise|strict|fast)|"
                     r"D[A-Za-z_]\w*(=\w*)?|T[CP]|G[rdz]|J|Zp(1|2|4|8|16)|Zc:wchar_t-?)")
TIMEOUT = 180


class BuildError(Exception):
    pass


NATIVE = os.name == "nt"      # on Windows the compiler runs as it is; elsewhere under wine


def env():
    return dict(os.environ, WINEPREFIX=os.path.join(WORK, "wineprefix"), WINEDEBUG="-all",
                WINEDLLOVERRIDES="mscoree,mshtml=")


def run(args, cwd=ROOT, timeout=TIMEOUT):
    # into a file, not a pipe: a helper process wine leaves behind keeps a pipe open for half a minute
    with tempfile.TemporaryFile() as log:
        try:
            r = subprocess.run(([] if NATIVE else ["wine"]) + args, cwd=cwd, env=None if NATIVE else env(),
                               stdin=subprocess.DEVNULL, stdout=log,
                               stderr=subprocess.STDOUT, timeout=timeout)
        except subprocess.TimeoutExpired:
            raise BuildError("no answer from %s within %d seconds" % (os.path.basename(args[0]), timeout))
        log.seek(0)
        return r.returncode, log.read().decode("latin1").replace("\r", "")


def settings(text):
    """(ltcg, options) from the `// build:` lines."""
    ltcg, opts = False, []
    for m in re.finditer(r"^//\s*build:\s*(.*)$", text, re.M):
        for w in m.group(1).split():
            if w == "ltcg":
                ltcg = True
            elif OPTIONS.fullmatch(w):
                opts.append(w)
            else:
                raise BuildError("`// build:` does not take %r (tools/lib/build.py lists what it takes)" % w)
    return ltcg, opts


_headers = {}


def headers_digest(root):
    if root not in _headers:
        h = hashlib.sha256(open(__file__, "rb").read())
        for d, s, fs in os.walk(os.path.join(root, "src", "include")):
            s.sort()
            for f in sorted(fs):
                h.update(f.encode()); h.update(open(os.path.join(d, f), "rb").read())
        _headers[root] = h.hexdigest()
    return _headers[root]


def win(p):
    return p.replace("/", "\\")


def preprocess(path):
    """The file as the compiler sees it after macros and includes."""
    text = open(os.path.join(ROOT, path), encoding="utf-8", errors="replace").read()
    _l, opts = settings(text)
    rc, out = run([CL] + [o for o in BASE if o != "/c"] + opts + ["/E", win(path)])
    if rc:
        raise BuildError(out)
    return out


def build(path, ltcg=None, extra=()):
    """The compiled functions of src/... as an object with `.functions` {symbol: code}. Raises BuildError."""
    full = os.path.join(ROOT, path)
    text = open(full, encoding="utf-8", errors="replace").read()
    want, opts = settings(text)
    ltcg = want if ltcg is None else ltcg
    opts = opts + list(extra)
    near = hashlib.sha256()
    for f in sorted(os.listdir(os.path.dirname(full))):             # files it may include from its own folder
        if f.endswith((".h", ".inl", ".hpp")):
            near.update(open(os.path.join(os.path.dirname(full), f), "rb").read())
    key = hashlib.sha256("\0".join([path, text, headers_digest(ROOT), near.hexdigest(), repr(opts), repr(ltcg and STUBS)]).encode()).hexdigest()[:24]
    d = os.path.join(WORK, "obj", key)
    obj = os.path.join(d, "a.obj")
    done = os.path.join(d, "ok")
    if not os.path.exists(done):
        os.makedirs(d, exist_ok=True)
        rc, out = run([CL] + BASE + opts + (["/GL"] if ltcg else []) + ["/Fowork\\obj\\%s\\a.obj" % key, win(path)])
        if rc or not os.path.exists(obj):
            raise BuildError(out.strip() or "cl failed without a message")
        if ltcg:
            _link(d)
        open(done, "w").close()
    if ltcg:
        import linked
        return linked.Image(os.path.join(d, "a.dll"), os.path.join(d, "a.map"))
    return coff.Object(obj)


STUBS = 2                            # part of the cache key: change it with what _stub() writes


def _stub(path, names):
    """An object that defines each name as 16 bytes of its own, so that a link with missing pieces still says which
    name every reference meant. An array (`extern T name[]`) gets 256 bytes behind all the others, so that its later
    entries are not taken for the next name; the others stay where they are, as thread-local offsets count on it."""
    arrays = [n for n in names if re.match(r"\?(?!tls_)\w+@@3[PQ][AB]", n)]
    place = {n: 16 * i for i, n in enumerate(names)}
    place.update({n: 16 * len(names) + 256 * i for i, n in enumerate(arrays)})
    data = (b"\xc3" + b"\xcc" * 15) * (len(names) + 16 * len(arrays))
    strings, syms = b"", b""
    for n in names:
        syms += struct.pack("<IIIhHBB", 0, 4 + len(strings), place[n], 1, 0x20, 2, 0)
        strings += n.encode("latin1") + b"\0"
    head = struct.pack("<HHIIIHH", 0x14C, 1, 0, 60 + len(data), len(names), 0, 0)
    sec = b".stub\0\0\0" + struct.pack("<IIIIIIHHI", 0, 0, len(data), 60, 0, 0, 0, 0, 0x60500020)
    with open(path, "wb") as f:
        f.write(head + sec + data + syms + struct.pack("<I", 4 + len(strings)) + strings)


def _link(d):
    names = []
    for _try in range(6):
        _stub(os.path.join(d, "stub.obj"), names or ["_nothing"])
        rc, out = run([LINK, "/nologo", "/LTCG", "/DLL", "/NOENTRY", "/NODEFAULTLIB", "/FORCE:MULTIPLE",
                       "/OPT:NOREF,NOICF", "/BASE:0x20000000", "/INCREMENTAL:NO", "/MAP:a.map", "/OUT:a.dll", "a.obj",
                       "stub.obj"], cwd=d)
        new = set(re.findall(r'unresolved external symbol (?:"[^"]*" \()?([^\s()]+)\)?', out)) - set(names)
        if not new:
            break
        names = sorted(set(names) | new)
    if not os.path.exists(os.path.join(d, "a.dll")) or not os.path.exists(os.path.join(d, "a.map")):
        raise BuildError("the link failed:\n" + out.strip())
