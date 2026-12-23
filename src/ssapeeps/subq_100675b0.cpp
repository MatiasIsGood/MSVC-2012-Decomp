// ssapeeps.obj: the x86 "Md" callback of the shared CleanSsa pass: how instruction t changes the
// value-equivalence sets (redundant load / copy removal).
#include "tuple.h"

struct tagSYMBOL;
struct tagSYM {
    unsigned field_0;
    tagSYMBOL *symbol;              // +4
    unsigned char storage;          // +8: SK_REG == 1
    unsigned char field_9;
    unsigned char field_a;
    unsigned char flags;
    tagSYM *base;                   // +0xc
    char field_10[0x10];
    unsigned reg;                   // +0x20: register number
    unsigned field_24;              // +0x24
    long offset;                    // +0x28
};

// The CleanSsa equivalence state, at the thread block's +0x123e0.
struct CleanSsaState {
    unsigned nextId;                // +0x123e0
    Tuple **tuples;                 // +0x123e4
    unsigned *ids;                  // +0x123e8
    unsigned *previous;             // +0x123ec
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) CleanSsaState tls_123e0;
extern __declspec(thread) Tuple **tls_11cd0;     // definition table
extern const unsigned long RegAttrib[];
extern int PogoMasterFlag;

unsigned __fastcall CleanSsaMakeSet(unsigned idx, Tuple *t);
void CleanSsaAddToSet(unsigned a, unsigned b, Tuple *t);
void CleanSsaAddToSetData(unsigned set, Tuple *t);
void CleanSsaMakeSubset(unsigned a, unsigned b, Tuple *t);
int __fastcall MscIsTupCopy(Tuple *t, int mode);

static __forceinline unsigned SsaOrd(Tuple *t)
{
    return (unsigned)t->field_14 >> 2;
}

// A register operand that is not one of the special physical registers.
static __forceinline int CheckRef(Tuple *x)
{
    if (x->kind == 1 && x->reg && x->reg->storage == 1 && (RegAttrib[x->reg->reg] & 4))
        return 0;
    return 1;
}

// A leaf whose kind carries an SSA word: register, symbol, effective address, indirect.
static __forceinline int HasSsaRef(Tuple *x)
{
    if ((1u << x->kind) & 6)
        return CheckRef(x);
    else if ((1u << x->kind) & 0x60)
        return CheckRef(x);
    return 0;
}

// A register-to-register copy: dst joins src's definition set (the union is
// written out here, as the original does).
static __forceinline void CopyRegToReg(Tuple *t)
{
    Tuple *dst = t->dst;
    Tuple *src = t->src;
    if (!HasSsaRef(dst) || !dst->ud_link)
        return;
    if (!HasSsaRef(src) || !src->ud_link)
        return;
    unsigned a = SsaOrd((Tuple *)src->ud_link);
    unsigned b = SsaOrd(dst);
    unsigned id = tls_123e0.ids[a];
    if (!id) {
        id = tls_123e0.nextId++;
        tls_123e0.ids[a] = id;
    }
    tls_123e0.ids[b] = id;
}

// The constant leaf becomes dst's set.
static __forceinline void ConstSet(Tuple *dst, Tuple *src)
{
    if (HasSsaRef(dst) && dst->ud_link)
        CleanSsaMakeSet(SsaOrd(dst), src);
}

// A copy whose source is not a plain register.
static __forceinline void CopyOther(Tuple *t)
{
    Tuple *dst = t->dst;
    Tuple *src = t->src;
    unsigned sk = src->kind;

    if (MscIsTupCopy(t, 0) && dst->kind == 1 && (sk == 2 || sk == 6)) {
        if (HasSsaRef(src) && src->ud_link) {
            if (HasSsaRef(dst) && dst->ud_link) {
                unsigned ord = SsaOrd(src->ud_link);
                Tuple *d = tls_11cd0[ord];
                if (d && ((tagSYM *)d->sym)->field_24 &&
                    ((tagSYM *)((tagSYM *)d->sym)->field_24)->offset ==
                        ((tagSYM *)((tagSYM *)src->sym)->field_24)->offset)
                    CleanSsaAddToSet(ord, SsaOrd(dst), src->ud_link);
            }
            return;
        }
        ConstSet(dst, src);
        return;
    }
    if (MscIsTupCopy(t, 0) && sk == 1 && dst->kind == 2) {
        if (HasSsaRef(dst) && dst->ud_link) {
            if (!HasSsaRef(src) || !src->ud_link)
                return;
            CleanSsaAddToSet(SsaOrd(src->ud_link), SsaOrd(dst), 0);
            return;
        }
        if (!HasSsaRef(src) || !src->ud_link)
            return;
        unsigned ord = SsaOrd(src->ud_link);
        unsigned set = tls_123e0.ids[ord];
        if (set == 0)
            CleanSsaMakeSet(SsaOrd(dst), src);
        else
            CleanSsaAddToSetData(set, dst);
        return;
    }
    if (sk != 7)
        return;
    ConstSet(dst, src);
}

// @ 0x100675b0 open 74% layout: profiled build, so the cold piece (0x102ce808) holds the rare paths and some code shared with neighbouring functions (the EquivType chain is dead here); the kind-mask tests come out `and eax, mask` in the original and `test al, mask` here (13 in the hot part), and the second opcode dispatch is a jump table in the original but a comparison tree here. Structure decoded from the 2012 listing and the 2005 ssapeeps.c.
void __fastcall CleanSsaMdUpdateSets(Tuple *t)
{
    Tuple *dst = t->dst;
    Tuple *src;
    if (!dst)
        return;
    unsigned op = t->opcode;
    switch (op) {
    case 0x2b5: {
        // xor r,r: the register becomes the constant 0
        if (!HasSsaRef(dst) || !dst->ud_link)
            return;
        Tuple *s = t->src;
        if (s->kind != 1)
            return;
        if (!s->reg || s->reg->storage != 1 || (RegAttrib[s->reg->reg] & 4))
            return;
        if (s->reg != s->next->reg)
            return;
        TupleType ty(dst->type);
        ty.bits = (ty.bits & 0xfff) | 0x2000;
        CleanSsaMakeSet(SsaOrd(dst), Tuple::MakeIntConst(ty, 0));
        return;
    }
    case 0x53f: {
        // dst set follows src (or the constant's definition)
        if (!HasSsaRef(dst) || !dst->ud_link)
            return;
        src = t->src;
        if (src->kind == 7) {
            Tuple *n = src->next;
            CleanSsaMakeSubset(SsaOrd(n->ud_link), SsaOrd(dst), src);
            return;
        }
        if (!HasSsaRef(src) || !src->ud_link)
            return;
        CleanSsaMakeSubset(SsaOrd(src->ud_link), SsaOrd(dst), 0);
        return;
    }
    case 0x540: {
        // dst set follows the definition of src's first operand
        if (!HasSsaRef(dst) || !dst->ud_link)
            return;
        src = t->src->next;
        CleanSsaMakeSubset(SsaOrd(src->ud_link), SsaOrd(dst), 0);
        return;
    }
    case 0x13b:
    case 0x154:
    case 0x159:
    case 0x33e:
    case 0x342:
        break;
    default:
        return;
    }
    src = t->src;
    if (HasSsaRef(src) && src->ud_link) {
        if (src->kind == 1) {
            if (src->reg->offset != ((Tuple *)src->ud_link)->reg->offset)
                return;
        } else if (src->kind == 2) {
            if (src->sym->offset != ((Tuple *)src->ud_link)->sym->offset)
                return;
        }
    }
    switch (op) {
    case 0x13b:
    case 0x13c:
    case 0x13d:
    case 0x142:
    case 0x143:
    case 0x15e:
    case 0x15f:
    case 0x326:
    case 0x327:
    case 0x32a:
    case 0x32b:
        if (dst->kind == 1 && src->kind == 1)
            CopyRegToReg(t);
        else
            CopyOther(t);
        break;
    case 0x153:
    case 0x158:
    case 0x33e:
    case 0x342:
        if ((dst->type.bits & 0xfff) < 0x10 && dst->kind == 1 && src->kind == 1)
            CopyRegToReg(t);
        else
            CopyOther(t);
        break;
    default:
        CopyOther(t);
        break;
    }
}

