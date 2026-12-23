// GoptRangeCmpFold: two compares of one value against the same label fold into a range check (globopt.obj).
// Follows the 2005 source of the same function (MSVC-2005-Decomp/c2/globopt.c) with the 2012 names and the
// 2012 additions: the type is rebuilt with Init, the operands are swapped with SwapSrcs, and the profile
// counts of the second branch are read through the pointer at +0x28.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;                             // 0x34
    char field_35[2];
    class Tuple *label;                             // 0x37
};
#pragma pack(pop)

struct tagSYM {
    char field_0[0x18];
    class Tuple *def;                               // 0x18
};

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type, 0..11: the size
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned Size() const { return bits & 0xfff; }
};

struct tagBLOCK;
struct tagFUNC;

enum {
    TK_ICONST = 7,
    TK_BRANCH = 0x11,
    OPCMP = 0x53d,
    OPSUB = 0x52d,
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned long opcode;                           // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char cc : 5;                           // 0x0f: the condition code of a branch
    unsigned char ccUnsigned : 1;
    unsigned char field_f : 2;
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    int field_20;                                   // 0x20
    union {
        tagSYM *sym;                                // 0x24
        tagSYMBOL *symbol;
    };
    union {
        __int64 value;                              // 0x28: an integer constant's value
        void *pogo;                                 //         a branch's profile counts
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
    static Tuple *FindUse(Tuple *t, Tuple **out);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *nw);
    static void SwapSrcs(Tuple *t);
    static void Remove(Tuple *t);
    static void RemoveBranch(Tuple *t);
    static tagBLOCK *FindBlock(Tuple *t);
    static Tuple *FindNextLabelOrInstr(Tuple *t);
    static unsigned char IsOpcodeAssertion(unsigned long opcode);
};

// The global optimiser's thread state: the fold mode is what this function reads.
struct GoptThreadState {
    char field_0[0x1073c];
    int foldMode;                                   // 0x1073c: 1 no folding, 2 profile-guided
};
extern __declspec(thread) GoptThreadState tls_0;
extern const unsigned char TupCCReverse[];

void __fastcall GoptDeleteFlowArc(tagBLOCK *src, tagBLOCK *dst, tagFUNC *func, int flag);
void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char a, unsigned char b, unsigned char c, unsigned char d);
void __fastcall PogoFixCBranch(Tuple *t, int n);
void __fastcall Init(TupleType *out, unsigned base, unsigned size);
void __fastcall InsertBefore(Tuple *where, Tuple *t);
int ItfKilledInRange(Tuple *first, Tuple *last, Tuple *value);

// regalloc: the 2005 algorithm is all present; the build saves ecx to ebx before the pushes and keeps the
// profile/`lo`/`hi` values in other registers than the original; block order is the profiled one.
// @ 0x10155b40 open 86% regalloc: prologue order and register roles differ, profile-driven block order
int __fastcall GoptRangeCmpFold(Tuple *cmp, tagFUNC *f)
{
    int pogo = tls_0.foldMode;
    Tuple *s, *x, *k, *br1, *br2, *cmp2, *sub, *lab1, *lab2;
    __int64 c1, c2, lo, hi;
    int swapped, swapped2;
    unsigned char cc1, cc2;
    void *counts;

    if (pogo == 1)
        return 0;
    if (cmp->opcode != OPCMP)
        return 0;
    if (!cmp->dst || !(((1 << cmp->dst->kind) & 6)) || !cmp->dst->sym->def)
        return 0;
    s = cmp->src;
    if (s->kind == TK_ICONST) {
        c1 = s->value;
        k = s;
        x = s->next;
        swapped = 1;
    } else {
        if (s->next->kind != TK_ICONST)
            return 0;
        c1 = s->next->value;
        k = s->next;
        x = s;
        swapped = 0;
    }
    br1 = Tuple::FindUseSym(cmp, cmp->dst->sym, 0);
    if (!br1 || br1->kind != TK_BRANCH)
        return 0;
    if (pogo == 2) {
        counts = *(void **)((char *)br1 + 0x28);
        if (*(__int64 *)((char *)counts + 0x20) > *(__int64 *)((char *)counts + 0x28))
            return 0;
    }
    cc1 = swapped ? TupCCReverse[br1->cc] : (unsigned char)br1->cc;
    lab1 = br1->src->symbol->label;
    if (!lab1)
        return 0;
    cmp2 = br1;
    do {
        cmp2 = Tuple::FindNextLabelOrInstr(cmp2);
        if (!cmp2)
            return 0;
    } while (Tuple::IsOpcodeAssertion(cmp2->opcode));
    if (cmp2->opcode != OPCMP)
        return 0;
    if (cmp->type.bits != cmp2->type.bits)
        return 0;
    if (!cmp2->dst || !(((1 << cmp2->dst->kind) & 6)) || !cmp2->dst->sym->def)
        return 0;
    s = cmp2->src;
    if (s->kind == TK_ICONST) {
        if (Tuple::CmpLeafs(s->next, x))
            return 0;
        c2 = s->value;
        swapped2 = 1;
    } else {
        if (s->next->kind != TK_ICONST)
            return 0;
        if (Tuple::CmpLeafs(s, x))
            return 0;
        c2 = s->next->value;
        swapped2 = 0;
    }
    if (ItfKilledInRange(cmp, cmp2, x))
        return 0;
    br2 = Tuple::FindUseSym(cmp2, cmp2->dst->sym, 0);
    if (!br2 || br2->kind != TK_BRANCH)
        return 0;
    cc2 = swapped2 ? TupCCReverse[br2->cc] : (unsigned char)br2->cc;
    lab2 = br2->src->symbol->label;
    if (!lab2 || lab1 != lab2)
        return 0;
    switch (cc1) {
    case 3:                                     // CC_LE
        c1++;
    case 4:                                     // CC_LT
        if (cc2 != 6) {                         // CC_GT
            if (cc2 != 5)                       // CC_GE
                return 0;
            c2--;
        }
        lo = c1;
        hi = c2;
        break;
    case 5:                                     // CC_GE
        c1--;
    case 6:                                     // CC_GT
        if (cc2 != 4) {                         // CC_LT
            if (cc2 != 3)                       // CC_LE
                return 0;
            c2++;
        }
        lo = c2;
        hi = c1;
        break;
    default:
        return 0;
    }
    if (lo > hi)
        return 0;
    sub = Tuple::MakeTmpBinary(OPSUB, x->type, x, Tuple::MakeIntConst(x->type, lo), InsertBefore, cmp);
    Tuple::ReplaceSrc(cmp, x, sub->dst);
    k->value = hi - lo;
    if (swapped)
        Tuple::SwapSrcs(cmp);
    if (pogo == 2) {
        char *c = (char *)br2->pogo;
        *(__int64 *)((char *)counts + 0x20) += *(__int64 *)(c + 0x20);
        *(__int64 *)((char *)counts + 0x28) = *(__int64 *)(c + 0x28);
        PogoFixCBranch(br1, 4);
    }
    Init(&cmp->type, 2, cmp->type.Size());
    br1->cc = 6;                                // CC_GT
    GoptDeleteFlowArc(Tuple::FindBlock(br2), Tuple::FindBlock(lab2), f, 0);
    Tuple::Remove(cmp2);
    Tuple::RemoveBranch(br2);
    GoptRehashLexicalHelper(cmp, 0, 0, 0, 0);
    GoptRehashLexicalHelper(sub, 0, 0, 0, 0);
    return 1;
}
