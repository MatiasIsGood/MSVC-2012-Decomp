// The managed-code (MSIL) back end, mdmiscw.obj of c2.dll.
//
// Reconstructions from the disassembly of the never-profiled part of the
// compiler.  They are left `open`: the bodies describe the control flow and
// the helper calls, but the exact register and block choices are not yet
// reproduced.
#include "tuple.h"
#include "mdmiscw.h"
#include <string.h>
#include <malloc.h>
#include "accessors.h"

CHECKED_READ(field_1c)
CHECKED_READ(field_14)

CHECKED_READ(line)

// Helpers in other object files, declared with their public names from
// data/functions.csv so that the addresses in the comparison resolve.
// The build uses /Gr, so these plain declarations get __fastcall mangling.
unsigned char SbvTestBit(tagBV *, unsigned);
unsigned char SbvTestAndClrBit(tagBV *, unsigned);
unsigned char SbvTestAndSetBit(tagBV *, unsigned);
void SbvSetBit(tagBV *, unsigned);
void SbvClrBit(tagBV *, unsigned);
void SbvOr(tagBV *, tagBV *);
void SbvAnd(tagBV *, tagBV *);
void SbvCopy(tagBV *, tagBV *);
unsigned char SbvCmp(tagBV *, tagBV *);
unsigned char SbvAnyCommon(tagBV *, tagBV *);
void SbvFree(tagBV *);
void SbvFreeList(tagBV *);
int SbvNextEx(tagBV *, void *);
unsigned SbvCount(tagBV *);
tagBV *BvAllocPbv(int);
tagBV *WvmGetDefLifetime(tagSYM *, unsigned);
void WvmRemoveLifetime(tagSYM *, tagBV *);
void *MakeIntConst(int, long long);
void *MakeDataAddr(int, unsigned, tagSYM *);
void *MakeUnary(unsigned, int, void *, void *, void *);
void *MakeTmpUnary(unsigned, int, void *, void *);
void *MakeTmpBinary(unsigned, int, void *, void *, void *);
void *MakeTmpReg(int);
void *Copy(void *, int);
void InsertBefore(void *, void *);
void InsertAfter(void *, void *);
void ReplaceDst(void *, void *, int);
void ReplaceSrc(void *, void *, int);
void ReplaceDstMemOpt(void *, void *, int);
void Remove(void *, int);
void Unlink(void *);
unsigned MapOpcode(unsigned);
void SymSetSyDef(tagSYM *, void *);
void *FindSrcSym(void *, tagSYM *);
void *FindNext(void *, unsigned char);
tagSYMBOL *GetFeSym(void *);

int WvmTupIsRPCandidate(void *, unsigned *);
tagBV *WvmUndoGetUndoInfo(void *, void *);
void WvmUndoAttemptUndo(tagSYM *, Tuple *, tagWVMUNDOINFO *, int);
int WvmUndoUsedInAddr(void *, void *);
void WvmUndoGetInfo(tagFUNC *);
void WvmFixLocalCorSigsTups(tagFUNC *, tagFUNC *, Tuple *);
void AddrTryToBuildAddr(void *);

int IMetaHasSecurityCheck(tagCILMETASCOPE *, unsigned);
int IMetaHasSecurityCustomAttribute(tagCILMETASCOPE *, unsigned, int);
int IMetaCanInlineSecurity(tagCILMETASCOPE *, unsigned, unsigned);
int IMetaGetClassFromMember(tagCILMETASCOPE *, unsigned);
tagOONODE *ooFindType(tagOOHASH *, unsigned);
bool ooIsAncestorToken(unsigned, unsigned);
int IMetaIsConstructor(tagCILMETASCOPE *, unsigned);
unsigned char IMetaGetMemberFlags(tagCILMETASCOPE *, unsigned);
int IMetaGetInlineeMemberFlags(tagCILMETASCOPE *, unsigned, unsigned);
unsigned IMetaFindTypeFromScope(tagCILMETASCOPE *, unsigned);
int IMetaIsTypeToken(unsigned);
unsigned IMetaGetTokenFromMemberRef(tagCILMETASCOPE *, unsigned);
int WvmIsBaseClassInitialization(tagSYMBOL *, tagSYMBOL *, unsigned, unsigned, unsigned);
int WvmIsKnownPublicMember(tagCILMETASCOPE *, unsigned);
tagSYMBOL *CgFindNode(tagFUNC *);
tagSYMBOL *symlook(unsigned, void *);
int IMetaGetNewCorsigBuilder();
void IMetaEncodeElementType(tagCORSIG *, int);
tagCORSIG *IMetaGetCorsigFromCorsigBuilder(tagCORSIG *, int);
int IMetaCopyCorSigToScope(tagCILMETASCOPE *, int, unsigned, tagCORSIG *);
unsigned IMetaEmitSig(tagCILMETASCOPE *, unsigned char *, unsigned);
tagCORSIG *ModGetCorSig(tagSYMBOL *, int);

tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYM *SymMakeTmpVar(int);
void *newname(unsigned, int, int, int, int, unsigned char);
int to_be_emitted(tagSYMBOL *);
char *getmem(unsigned, unsigned);
void *get_nonimport(void *);
wchar_t *und_namew(tagSYMBOL *, int);
wchar_t *__NMSG_TEXT(int);
void warning(int, unsigned, const wchar_t *, ...);
void error(int, unsigned, const wchar_t *, ...);
void RemoveOrPatchReloc(tagSYMBOL *, unsigned, int, int);
void assert(const char *, unsigned);
void security_check_cookie(unsigned);
void alloca_probe_16(unsigned);
unsigned WvmHashLookupToken(unsigned);
void WvmHashStoreToken(unsigned, unsigned);
int WvmCanInlineManagedTypeMethod(tagSYMBOL *, tagSYMBOL *);

// Data and thread-local state without public names.
extern "C" {
void *g_101f71cc[16];
int g_103fa148;
int g_103fa14c;
int g_1003b308;
int g_100163b1;
const char g_100282ec[] = "";
void *imp__sprintf_s;
int FWvmSafe;
void *CGnodes;
int security_cookie;
}
extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_850;
extern __declspec(thread) int tls_114dc;
extern __declspec(thread) int tls_11534;
extern __declspec(thread) int tls_123ec;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) int tls_dcb4;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dd24;

// Local helpers to read fields at byte offsets where the exact struct is not
// known; this keeps the source readable without inventing field names.
static inline int ld(void *p, unsigned off) { return *(int *)((char *)p + off); }
static inline void st(void *p, unsigned off, int v) { *(int *)((char *)p + off) = v; }
static inline unsigned char ldb(void *p, unsigned off) { return *(unsigned char *)((char *)p + off); }

// @ 0x101f74e0 open 75%
// regalloc: the `(1 << kind) & 6` switch test and the ESP-aligned frame are not reproduced.
void WvmGetRelatedDefs(tagSYM *sym, tagBV *bv, Tuple *arg)
{
    MdTuple *t = (MdTuple *)arg;
    if (t->kind == 0x17)
        return;
    for (MdTuple *s = t->src; s; s = s->next) {
        unsigned char k = s->kind;
        if (((1u << k) & 6u) == 0)
            continue;
        MdTuple *p = (MdTuple *)ld(s, 0x24);
        if (!p || !p->prev)
            continue;
        if ((Read_field_1c(s) & 0x80) && t->opcode == 0x114) {
            WvmGetRelatedDefs(sym, bv, (Tuple *)p->prev);
            continue;
        }
        if (k != 2 || (tagSYM *)ld(s, 0x24) != sym)
            continue;
        MdTuple *d = s->prev;
        if (d) {
            unsigned bit = (unsigned)Read_field_14(d) >> 2;
            if (SbvTestBit(bv, bit))
                continue;
            tagBV *lifetime = WvmGetDefLifetime(sym, bit);
            if (lifetime)
                SbvOr(bv, lifetime);
            else
                SbvSetBit(bv, bit);
            WvmRemoveLifetime(sym, lifetime);
        }
    }
}

// @ 0x101f63a0 open
// regalloc: the bitfield loads and the TLS base adjustment are not reproduced.
int WvmCanInlineEntry(tagSYMBOL *a, tagSYMBOL *b)
{
    if (tls_123ec == 0)
        return 1;
    unsigned f = a->flags;
    if (((f >> 17) & 1) || ((f >> 20) & 1))
        return 0;
    if ((a->flags2 & 0x10000) == 0)
        return 0;
    if ((f >> 10) & 1)
        return 1;
    tagCILMETASCOPE *scope = (tagCILMETASCOPE *)((char *)a + 8 + 0x2f4);
    if (IMetaHasSecurityCheck(scope, a->token))
        return 0;
    void *al = ld(a, 0x54) ? (char *)a + 0x54 : 0;
    int custom = 0;
    if (al) {
        unsigned char c = ldb(al, 0x14);
        if (!(c & 0x80) && c <= 5)
            custom = 1;
    }
    if (IMetaHasSecurityCustomAttribute(scope, a->token, custom))
        return 0;
    if (b) {
        int custom2 = 0;
        void *bl = ld(a, 0x54) ? (char *)a + 0x54 : 0;
        if (bl) {
            unsigned char c = ldb(bl, 0x14);
            if (!(c & 0x80) && c <= 5)
                custom2 = 1;
        }
        tagCILMETASCOPE *bscope = (tagCILMETASCOPE *)((char *)b + 8 + 0x2f4);
        if (IMetaHasSecurityCustomAttribute(bscope, b->token, custom2))
            return 0;
    }
    if (al) {
        unsigned char c = ldb(al, 0x14);
        if (!(c & 0x80) && c <= 5 && b && !WvmCanInlineManagedTypeMethod(a, b))
            return 0;
    }
    return 1;
}

// @ 0x101f9470 open 68%
// regalloc: the type-bit tests and the TLS write are not reproduced.
void WvmUndoRecalcs(tagFUNC *fn)
{
    MdTuple *t = (MdTuple *)ld(fn, 8);
    t = (MdTuple *)ld(t, 0x30);
    if (!t)
        return;
    MdTuple *s = (MdTuple *)ld(t, 0x1c);
    if (!s)
        return;
    if ((s->flags & 1) == 0 || s->opcode == 0x529)
        return;
    MdTuple *d = (MdTuple *)ld(s, 0x34);
    if (!d || (d->type & 0xfffffffc) == 0 || d->kind != 2)
        return;
    unsigned mask = (1u << ((d->type >> 12) & 0x1f)) & 0x1e;
    if (mask == 0 || (d->type & 0xfff) != 4)
        return;
    MdTuple *p = (MdTuple *)ld(d, 0x24);
    if (!p || p->kind != 3 || p->prev || ld(p, 0x24))
        return;
    tagWVMUNDOINFO *info = (tagWVMUNDOINFO *)WvmUndoGetUndoInfo(d, p);
    if (info->size >= 2 && (info->flags & 1) == 0 && info->field_14 != info->field_18) {
        tls_dcbc = (unsigned short)Read_line(s);
        if (Read_line(s))
            tls_dcb0 = (unsigned)Read_line(s) + (unsigned long)fn->field_48;
        WvmUndoAttemptUndo((tagSYM *)d, (Tuple *)d, info, 1);
    }
}

// @ 0x101f7f50 open
// regalloc: the bit-vector temporaries and the callback are not reproduced.
unsigned char WvmRPComputeHighWaterMarks(tagFUNC *fn, tagBLK_REGPRES_DATA *data,
                                         void (*cb)(tagBLOCK *, Tuple *, unsigned char), unsigned char initial)
{
    tagBV *bv = BvAllocPbv(0x1d);
    bv->size = 0x1d;
    unsigned high = initial;
    for (tagBLOCK *b = fn->first; b != fn->limit; b = b->next) {
        tagBV *src = (tagBV *)((char *)b + (unsigned)b->regpres * 0x1c + 4);
        SbvCopy(bv, src);
        unsigned n = SbvCount(bv);
        if (n > high)
            high = n;
        for (MdTuple *t = b->first; t; t = t->next) {
            unsigned bit;
            if ((t->flags & 1) && WvmTupIsRPCandidate(t, &bit)) {
                if (SbvTestAndClrBit(bv, bit))
                    --n;
            }
        }
        for (MdTuple *t = (MdTuple *)ld(b, 0x14); t; t = t->next) {
            unsigned bit;
            if ((t->flags & 1) && WvmTupIsRPCandidate(t, &bit)) {
                if (!SbvTestAndSetBit(bv, bit))
                    ++n;
            }
        }
        if (n > high)
            high = n;
        if (cb)
            cb(b, 0, (unsigned char)high);
        b->high = (unsigned char)high;
    }
    return (unsigned char)high;
}

// @ 0x101f7310 open
// regalloc: the nested list walks and the copied-cor-sig locals are not reproduced.
void WvmFixLocalCorSigsTups(tagFUNC *fn, tagFUNC *other, Tuple *arg)
{
    MdTuple *t = (MdTuple *)arg;
    for (; t; t = t->next) {
        if ((t->flags & 1) == 0)
            continue;
        for (MdTuple *s = t->src; s; s = s->next) {
            tagSYMBOL *sym = GetFeSym(s);
            if (!sym || (sym->flags2 & 0x2000000) == 0)
                continue;
            unsigned char kind = ldb(sym, 0x34);
            tagCORSIG *sig = 0;
            if (kind == 1) {
                unsigned char f = ldb(sym, 0x3f);
                if (((f >> 1) & 7) == kind)
                    sig = (tagCORSIG *)(long long)ld(sym, 0x6c);
            }
            if (!sig)
                sig = ModGetCorSig(sym, 0);
            if (sig) {
                tagCILMETASCOPE *dst = (tagCILMETASCOPE *)((char *)other + 8 + 0x2f4);
                IMetaCopyCorSigToScope(dst, 0, 0, sig);
                st(sym, 0x55, (int)(long long)sig);
            }
        }
        if (t->opcode == 0x579 && ld(t, 0x38) && ld((void *)ld(t, 0x38), 0))
            WvmFixLocalCorSigsTups(fn, other, (Tuple *)ld(t, 0x38));
    }
}

// @ 0x101f70d0 open
// layout: the computed jump table at g_101f71cc and its trailing data are not reproduced.
tagCORSIG *WvmEncodeOmpArg(unsigned char arg)
{
    tagCORSIG *sig = 0;
    tagCORSIG *builder = (tagCORSIG *)IMetaGetNewCorsigBuilder();
    int code = 0;
    switch (arg) {
    case 1:  code = 0x18; break;
    case 2:  code = 4; break;
    case 3:  code = 6; break;
    case 4:  code = 8; break;
    case 5:  code = 0xa; break;
    case 6:  code = 0x19; break;
    case 7:  code = 5; break;
    case 8:  code = 7; break;
    case 9:  code = 9; break;
    case 10: code = 0xb; break;
    case 11: code = 0xc; break;
    case 12: code = 0xd; break;
    case 14: code = 1; break;
    default: code = 0; break;
    }
    if (arg != 15)
        IMetaEncodeElementType(builder, 0xf);
    IMetaEncodeElementType(builder, code);
    return IMetaGetCorsigFromCorsigBuilder(builder, 0);
}

// @ 0x101f8f30 open
// regalloc: the opcode switch and the undo-info fields are not reproduced.
void WvmUndoCanonAssigns(tagFUNC *fn)
{
    MdTuple *t = (MdTuple *)ld((void *)ld(fn, 4), 0x30);
    for (; t; t = t->next) {
        if ((t->flags & 1) == 0)
            continue;
        MdTuple *d = (MdTuple *)ld(t, 0x34);
        if (!d || ((1u << d->kind) & 6u) == 0)
            continue;
        unsigned mask = (1u << ((d->type >> 12) & 0x1f)) & 0x1e;
        if (mask == 0 || (d->type & 0xfff) != 8)
            continue;
        tls_dcbc = (unsigned short)t->line;
        if (t->line)
            tls_dcb0 = (unsigned)t->line + (unsigned long)fn->field_48;
        AddrTryToBuildAddr(t);
        unsigned op = t->opcode;
        if (op == 3) op = 0x530;
        else if (op == 0x117) op = 0x530;
        else if (op == 0x2a) op = 0x52d;
        else if (op == 0x150) op = 0x530;
        else if (op == 0x19) op = 0x510;
        else if (op < 0x4f5) op = MapOpcode(op);
        t->opcode = op;
    }
}

// @ 0x101f8ca0 open
// regalloc: the temporary-building sequence and the LEA undo are not reproduced.
void WvmUndoBreakupLEA(Tuple *arg)
{
    MdTuple *t = (MdTuple *)arg;
    MdTuple *s = (MdTuple *)ld(t, 0x30);
    if (s->kind != 5)
        return;
    MdTuple *d = (MdTuple *)ld(s, 0x34);
    if (d) {
        unsigned n = (unsigned)d->type >> 2;
        if (n) {
            void *c = MakeIntConst(d->type, 1 << n);
            d = (MdTuple *)ld(MakeTmpBinary(0x52e, d->type, d, c, InsertBefore), 0x34);
        }
    }
    MdTuple *a = s->prev;
    if (a)
        d = (MdTuple *)ld(MakeTmpBinary(0x52c, d->type, d, a->next, InsertBefore), 0x34);
    if (ld(s, 0x2c)) {
        void *addr = MakeDataAddr(d->type, (unsigned)ld(s, 0x2c), (tagSYM *)ld(s, 0x24));
        d = (MdTuple *)ld(MakeTmpBinary(0x52c, d->type, d, addr, InsertBefore), 0x34);
    }
    int off = ld(d, 0x38);
    if (off) {
        void *c = MakeIntConst(d->type, off > 0 ? off : -off);
        d = (MdTuple *)ld(MakeTmpBinary(off > 0 ? 0x52c : 0x52d, d->type, d, c, InsertBefore), 0x34);
    }
    if (((1u << d->kind) & 6u) && ld(d, 0x24) && ((MdTuple *)ld(d, 0x24))->prev) {
        MdTuple *def = ((MdTuple *)ld(d, 0x24))->prev;
        ReplaceDst(def, d, 0);
    } else {
        void *u = MakeUnary(0x510, d->type, d, 0, InsertBefore);
        void *def = (void *)ld(u, 0x34);
        if (((1u << ((MdTuple *)def)->kind) & 6u) && ld(def, 0x24) && ((MdTuple *)ld(def, 0x24))->prev)
            ((MdTuple *)ld(def, 0x24))->prev = (MdTuple *)u;
        else
            t->opcode = MapOpcode(0x510);
    }
}

// @ 0x101f75d0 open
// frame: the security cookie, alloca probe and hash-table layout are not reproduced.
tagSYMBOL *WvmGetTypeSigHash(char *sig, unsigned len)
{
    unsigned h = 0;
    if (sig) {
        for (unsigned i = 0; i < len; ++i) {
            unsigned c = (unsigned)(signed char)sig[i + 1];
            unsigned char b = (unsigned char)sig[i];
            h = (h >> 7 | b << 1) ^ c;
        }
    }
    h &= 0x3f;
    tagBV *ctx = *(tagBV **)((char *)tls_850);
    if (!ctx->field_0)
        st(ctx, 0x340, (int)getmem(4, 0x100));
    tagBV **bucket = (tagBV **)((char *)ctx + 0x340) + h;
    tagBV *node = *bucket;
    while (node) {
        if (node->size == len && !memcmp((char *)node + 0xc, sig + 1, len))
            return (tagSYMBOL *)((char *)node + 0xc);
        node = (tagBV *)node->field_0;
    }
    unsigned n = len + 1;
    char *buf = (char *)alloca(n);
    buf[0] = 6;
    memcpy(buf + 1, sig, len);
    unsigned tok = IMetaEmitSig((tagCILMETASCOPE *)((char *)ctx + 0x2f4), (unsigned char *)buf, n);
    tagSYMBOL *name = (tagSYMBOL *)WvmHashLookupToken(tok);
    if (!name) {
        name = (tagSYMBOL *)newname(0x1200000, 1, 4, 2, 4, 3);
        st(name, 0x4d, (int)tok);
        st(name, 4, g_100163b1);
        to_be_emitted(name);
        WvmHashStoreToken(tok, (unsigned)name);
    }
    tagBV *fresh = (tagBV *)getmem(len + 0xc, 8);
    fresh->field_0 = (int)node;
    fresh->size = len;
    st(fresh, 4, (int)name);
    memcpy((char *)fresh + 0xc, sig + 1, len);
    *bucket = fresh;
    return name;
}

// @ 0x101f8640 open
// type: the big type-code switch and the two globals are not reproduced.
Tuple *WvmRetypeSingleFloatAsDouble(Tuple *arg)
{
    MdTuple *t = (MdTuple *)arg;
    unsigned short type = (unsigned short)t->type;
    unsigned short newsig;
    if (type == 0x7e) newsig = 0x7f;
    else if (type == 0x68) newsig = 0x69;
    else if (type == 0x6a) newsig = 0x6b;
    else if (type == 0x10) newsig = 0x11;
    else if (type == 0x17) newsig = 0x18;
    else if (type == 0x60) newsig = 0x61;
    else if (type >= 0x80 && type < 0x86) newsig = type + 3;
    else newsig = 0xae;
    *(unsigned short *)((char *)t + 0x48) = newsig;
    t->type = g_103fa148;
    MdTuple *p = (MdTuple *)ld(t, 0x18);
    MdTuple *src = p->prev;
    void *u = MakeTmpUnary(0x514, src->type, src, InsertBefore);
    ReplaceSrc(src, (void *)ld(u, 0x34), 0);
    src->next->type = g_103fa148;
    src->type = g_103fa148;
    p->type = g_103fa148;
    st(p, 0, g_103fa148);
    st(p, 0x24, 8);
    for (p = (MdTuple *)p->next; p; p = (MdTuple *)p->next) {
        void *reg = MakeTmpReg(t->type);
        void *c = MakeUnary(0x514, t->type, t, reg, InsertBefore);
        Unlink(c);
        if (!t->next) {
            t->next = (MdTuple *)c;
            ((MdTuple *)c)->prev = t;
        } else {
            InsertAfter(t, c);
        }
        if (((1u << p->kind) & 6u) && ld(p, 0x24) && ((MdTuple *)ld(p, 0x24))->prev) {
            ((MdTuple *)ld(p, 0x24))->prev = (MdTuple *)c;
            SymSetSyDef((tagSYM *)p, c);
        }
        ReplaceDst(p, c, 0);
        ((MdTuple *)ld(c, 0x34))->prev = t;
        break;
    }
    return arg;
}

// @ 0x101f7c10 open
// layout: the message-code switch and the TLS error path are not reproduced.
void WvmMessage(int flags, int code, tagSYMBOL *sym)
{
    unsigned mask = (unsigned)code & 0xffffcfff;
    while (mask) {
        unsigned bit = mask & -mask;
        mask ^= bit;
        unsigned msg = 0xdd;
        if (bit == 0x400) {
            if ((sym->flags >> 10) & 1) msg = 0xe2;
            else msg = 0xe3;
        } else if (bit == 0x200) msg = 0xe0;
        else if (bit == 0x100) msg = 0xe8;
        else if (bit == 0x80) msg = 0xdf;
        else if (bit == 0x40) msg = 0xe6;
        else if (bit == 0x20) msg = 0xe1;
        else if (bit == 0x800) msg = 0xea;
        else if (bit == 0x4000) msg = 0xe7;
        else if (bit == 0x8000) msg = 0xf4;
        else if (bit == 0x10000) msg = 0xf6;
        else if (bit == 0x20000) msg = 0xed;
        wchar_t *text = __NMSG_TEXT(msg);
        if (flags)
            warning(flags, 0x319, text, 0);
        else
            error(0x15d, 0x15a, text, 0);
    }
    void *ctx = (void *)tls_dd24;
    st(ctx, 0x36, ldb(ctx, 0x36) & 0xfe);
    st(ctx, 0x5c, ld(ctx, 0x5c) & 0xffffffdf);
    st(ctx, 0x5c, ld(ctx, 0x5c) | 0x1000000);
    RemoveOrPatchReloc(sym, 0, 0, 0);
}

// @ 0x101f6eb0 open
// regalloc: the lifetime-symbol creation and the imported sprintf_s call are not reproduced.
tagSYM **WvmCreateLifetimeSyms(tagFUNC *fn)
{
    tagSYM **result = 0;
    tagBV *bv = BvAllocPbv(8);
    bv->size = 8;
    for (MdTuple *t = fn->first->first; t; t = t->next) {
        if (t->kind == 0x17)
            continue;
        MdTuple *d = (MdTuple *)ld(t, 0x24);
        if (d && ld(d, 0x38))
            SbvSetBit(bv, (unsigned)t->field_14 >> 2);
    }
    int count = ld((void *)tls_index, 0x114dc);
    tagSYM **syms = (tagSYM **)getmem((count + 1) * 4, 8);
    tagSYM **list = (tagSYM **)((char *)tls_index + 0x11534);
    tagSYM **end = (tagSYM **)((char *)list + ld(list, 0x10));
    for (tagSYM **p = list; p < end; ++p) {
        tagSYM *s = *p;
        if (!s || s->field_c == 0x10 || !ld(s, 0x38) || !ld((void *)ld(s, 0x38), 0))
            continue;
        if (s->field_c == 5 && SbvAnyCommon(bv, (tagBV *)s->next))
            continue;
        if (s->field_c != 5 && !ld((void *)ld(s, 0x38), 0)) {
            tagSYM *tmp = SymMakeTmpVar(s->field_14);
            SymSetSyDef(tmp, (void *)s);
            int idx = SbvNextEx(bv, 0);
            if (idx != -1)
                syms[idx] = tmp;
            continue;
        }
        tagSYMBOL *fe = (tagSYMBOL *)ld((void *)ld(s, 0x38), 0);
        unsigned char *name = (unsigned char *)getmem(0xb, 4);
        ((int (__stdcall *)(char *, unsigned, const char *, ...))imp__sprintf_s)(
            (char *)name, 0xb, g_100282ec, ld(s, 4));
        tagSYM *v = SymMakeUserVar(fe);
        st(v, 0x4d, (int)ModGetCorSig(fe, 0));
        st(v, 4, (int)name);
        int idx = SbvNextEx(bv, 0);
        if (idx != -1)
            syms[idx] = v;
    }
    return syms;
}

// @ 0x101f89b0 open
// regalloc: the four-argument undo logic and its stack layout are not reproduced.
void WvmUndoAttemptUndo(tagSYM *sym, Tuple *arg, tagWVMUNDOINFO *info, int flag)
{
    MdTuple *t = (MdTuple *)arg;
    unsigned op = t->opcode;
    if (op != 0x114 && op != 0x418 && op != 0x115)
        return;
    MdTuple *s = (MdTuple *)ld(t, 0x30);
    if (!flag && s && (ldb(s, 0x1c) & 0xf))
        return;
    tagBV *bv = WvmUndoGetUndoInfo(s, t);
    (void)bv;
    tls_dcb4 = 0;
    for (MdTuple *p = s ? s->next : 0; p; p = p->next) {
        tagSYM *def = (tagSYM *)ld(p, 0x18);
        if (def) {
            MdTuple *d = (MdTuple *)ld(def, 0x18);
            if (d)
                WvmUndoGetInfo((tagFUNC *)def);
        }
    }
    if (sym)
        Remove(sym, 0);
}

// @ 0x101f6560 open
// regalloc: the long chain of metadata queries is not reproduced.
int WvmCanInlineManagedTypeMethod(tagSYMBOL *a, tagSYMBOL *b)
{
    tagCILMETASCOPE *scopeA = (tagCILMETASCOPE *)((char *)a + 8 + 0x2f4);
    tagCILMETASCOPE *scopeB = (tagCILMETASCOPE *)((char *)b + 8 + 0x2f4);
    if (!IMetaCanInlineSecurity(scopeA, a->token, b->token))
        return 0;
    unsigned ca = IMetaGetClassFromMember(scopeA, a->token);
    unsigned cb = IMetaGetClassFromMember(scopeB, b->token);
    tagOONODE *node = ooFindType((tagOOHASH *)((char *)a + 8 + 0x328), cb);
    if (node->field_34 & 8)
        return 0;
    if (ca == 0x2000000)
        return 0;
    if (scopeA == scopeB && ca == cb)
        return 1;
    if (WvmIsBaseClassInitialization(a, b, a->token, b->token, ca))
        return 0;
    if (FWvmSafe) {
        unsigned flags = IMetaGetMemberFlags(scopeA, a->token);
        if (flags & 0x10)
            return 0;
        if (ca == 0x2000000)
            return 1;
    }
    tagSYMBOL *node2 = CgFindNode((tagFUNC *)a);
    if (!node2 || !ld(node2, 0x14))
        return 1;
    unsigned flags = IMetaGetInlineeMemberFlags(scopeA, a->token, ca);
    if ((flags & 6) != 6 && (flags & 3) != 3)
        return 0;
    return 0;
}

// @ 0x101f90c0 open
// regalloc: the two undo-info walks and their field updates are not reproduced.
void WvmUndoGetInfo(tagFUNC *fn)
{
    for (MdTuple *t = fn->first->first; t; t = t->next) {
        if (t->flags & 1)
            continue;
        if (t->kind == 0x19 && ld(t, 0x28)) {
            t = (MdTuple *)ld(t, 0x28);
            continue;
        }
        if (t->kind == 0x17 && ld(t, 0x30)) {
            MdTuple *d = (MdTuple *)ld(t, 0x30);
            unsigned mask = (1u << ((d->type >> 12) & 0x1f)) & 0x1e;
            if (mask && !(d->flags & 2) && !ld(d, 0x24)) {
                tagWVMUNDOINFO *info = (tagWVMUNDOINFO *)WvmUndoGetUndoInfo(d, t);
                if (!info)
                    continue;
                tagWVMUNDOINFO *chain = (tagWVMUNDOINFO *)getmem(0xc, 8);
                chain->field_0 = (int)info;
                chain->field_8 = (int)t;
                info->field_14 = (int)chain;
            }
        }
    }
}

// This pass indexes a table of seven sets by the block number at +0xb8.
// Its graph and sets are separate from the high-water mark scratch data above.
struct RPBlock;
struct RPArc {
    RPArc *nextSuccessor, *nextPredecessor;
    RPBlock *source, *target;
};
struct RPBlock {
    RPBlock *next, *prev;
    RPArc *predecessors, *successors;
    char field_10[0xc];
    Tuple *begin, *end;
    char field_24[0xb8 - 0x24];
    unsigned number;
};
struct RPGraph { RPBlock *first, *last; };
struct RPSets {
    tagBV *liveIn, *liveOut;
    tagBV *use, *kill, *defined;
    tagBV *reachingIn, *reachingOut;
};

enum tagMEMPOOL { RegPresPool = 0x1d };
tagBV *BvAllocPbv(tagMEMPOOL);
int WvmTupIsRPCandidate(Tuple *, unsigned long *);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvUnionMinus(tagBV *, tagBV *, tagBV *, tagBV *);

static __forceinline tagBV *newPressureSet()
{
    tagBV *set = BvAllocPbv(RegPresPool);
    // Only the low byte of the shared header's size member holds the pool.
    *(unsigned char *)&set->size = RegPresPool;
    return set;
}

// @ 0x101f80a0 exact
void WvmRPComputeLocalLiveness(tagFUNC *fn, tagBLK_REGPRES_DATA *data)
{
    RPSets *sets = (RPSets *)data;
    tagBV *tmp = newPressureSet();
    tagBV *params = newPressureSet();
    // The pointer at +8 (named limit in mdmiscw.h) is the flow graph in this pass.
    RPBlock *first = ((RPGraph *)fn->limit)->first;
    RPBlock *last = ((RPGraph *)fn->limit)->last;
    // Restrict the address-taken bit index to this scan. The forward walk reuses its slot.
    {
        unsigned long bit;
        Tuple *entry = Tuple::FindNext(((RPGraph *)fn->limit)->first->begin, 0x17);
        if (entry) {
            for (Tuple *p = entry->parameters; p; p = p->next)
                if (WvmTupIsRPCandidate(p, &bit))
                    SbvSetBit(params, bit);
        }

        for (RPBlock *b = first; b; b = b->next) {
            sets[b->number].liveIn = newPressureSet();
            sets[b->number].liveOut = newPressureSet();
            sets[b->number].reachingIn = newPressureSet();
            sets[b->number].reachingOut = newPressureSet();
            sets[b->number].use = newPressureSet();
            sets[b->number].defined = newPressureSet();
            sets[b->number].kill = newPressureSet();
            if (b == ((RPGraph *)fn->limit)->first) {
                SbvCopy(sets[b->number].liveIn, params);
                SbvCopy(sets[b->number].defined, params);
            }
            for (Tuple *t = b->begin->next; t != b->end; t = t->next) {
                if (!(t->flags & TUPLE_IS_INSTR))
                    continue;
                for (Tuple *src = t->src; src; src = src->next) {
                    if (WvmTupIsRPCandidate(src, &bit)) {
                        unsigned index = b->number;
                        if (!SbvTestBit(sets[index].kill, bit))
                            SbvSetBit(sets[index].use, bit);
                    }
                }
                for (Tuple *dst = t->dst; dst; dst = dst->next) {
                    if (WvmTupIsRPCandidate(dst, &bit)) {
                        tagBV *defined = sets[b->number].defined;
                        if (!SbvTestBit(defined, bit)) {
                            SbvSetBit(defined, bit);
                            unsigned index = b->number;
                            if (!SbvTestBit(sets[index].use, bit))
                                SbvSetBit(sets[index].kill, bit);
                        }
                    }
                }
            }
            SbvCopy(sets[b->number].liveIn, sets[b->number].use);
            SbvCopy(sets[b->number].reachingOut, sets[b->number].defined);
        }
    }

    // Backward liveness: liveIn = (liveOut - kill) | use.
    unsigned char changed;
    do {
        changed = 0;
        for (RPBlock *b = last; b; b = b->prev) {
            SbvFreeList(tmp);
            for (RPArc *a = b->successors; a; a = a->nextSuccessor)
                SbvOr(tmp, sets[a->target->number].liveIn);
            tagBV *out = sets[b->number].liveOut;
            if (!SbvCmp(tmp, out)) {
                changed = 1;
                SbvCopy(out, tmp);
                unsigned index = b->number;
                SbvUnionMinus(sets[index].liveIn, sets[index].liveOut, sets[index].kill, sets[index].use);
            }
        }
    } while (changed);

    // Forward definitions: a local may reach this block along any incoming edge.
    do {
        changed = 0;
        for (RPBlock *b = first; b; b = b->next) {
            SbvFreeList(tmp);
            for (RPArc *a = b->predecessors; a; a = a->nextPredecessor)
                SbvOr(tmp, sets[a->source->number].reachingOut);
            tagBV *in = sets[b->number].reachingIn;
            if (!SbvCmp(tmp, in)) {
                changed = 1;
                SbvCopy(in, tmp);
                unsigned index = b->number;
                tagBV *out = sets[index].reachingOut;
                tagBV *defined = sets[index].defined;
                SbvCopy(out, sets[index].reachingIn);
                SbvOr(out, defined);
            }
        }
    } while (changed);

    for (RPBlock *b = first; b; b = b->next) {
        SbvAnd(sets[b->number].liveIn, sets[b->number].reachingIn);
        SbvAnd(sets[b->number].liveOut, sets[b->number].reachingOut);
    }
    SbvFree(tmp);
    SbvFree(params);
}
