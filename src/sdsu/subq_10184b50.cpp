// @ 0x10184b50 open 85% regalloc: the original is profile-split (175 hot + 249 cold) and keeps pstk in edi, the constant 1 in ebx and prev joined at [ebp-4]; ours is one hot region with pstk in ebx, no ebp frame, and rematerialises 1. Body follows the 2005 source with the 2012 helpers.
// SduRemoveNoEffectLeaf: removes a leaf used as a statement, keeping its read
// as a side effect marker or a copy into a temp when it has a side effect, sdsu.obj.
#pragma warning(disable: 4091)

class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;                             // +8
    unsigned char pad_9;
    unsigned char pad_a;
    unsigned char flags;
    tagSYM *home;                                   // +0xc
    int field_10;
    int field_14;
    Tuple *def;                                     // +0x18
};

class Tuple {
public:
    void *vtable;                                   // +0
    Tuple *next;                                    // +4
    int opcode;                                     // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;                            // +0xd
    unsigned char field_e;                          // +0xe
    unsigned char condition;                        // +0xf
    TupleType type;                                 // +0x10
    int field_14;                                   // +0x14
    union { Tuple *prev; Tuple *ud_link; };          // +0x18
    union { void *block; unsigned operandFlags; };   // +0x1c
    int line;                                       // +0x20
    union { tagSYM *sym; int field_24; };            // +0x24
    union { tagSYM *reg; int field_28; };            // +0x28
    union { int field_2c; tagSYM *indirectSym; };    // +0x2c
    union { Tuple *src; Tuple *base; };              // +0x30
    union { Tuple *dst; Tuple *index; };             // +0x34

    static Tuple *QuerySideEffectHelper(Tuple *, unsigned char);
    static void Unlink(Tuple *);
    static void Free(Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                              void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                            void (__fastcall *)(Tuple *, Tuple *), Tuple *);
};

Tuple *SduRemoveNoEffectDef(Tuple *);
extern TupleType g_103f336c;

static __forceinline bool IsTree(Tuple *l, int one)
{
    return ((one << l->kind) & 6) && l->sym->def != 0;
}

static __forceinline void SduUnlink(Tuple *t)
{
    if (t->prev) {
        t->prev->next = t->next;
        if (t->next)
            t->next->prev = t->prev;
        t->prev = t->next = 0;
    }
}

Tuple *__fastcall SduRemoveNoEffectLeaf(Tuple *leaf)
{
    Tuple *prev;
    Tuple *b;
    Tuple *idx;
    Tuple *se;
    Tuple *c;
    Tuple *mb;
    Tuple *rl;
    Tuple *tl;
    TupleType ty;
    int one = 1;

    if (!Tuple::QuerySideEffectHelper(leaf, one)) {
        prev = leaf->prev;
        SduUnlink(leaf);
        b = 0;
        idx = 0;
        if (leaf->kind == 6
            && ((b = leaf->base) == 0 || IsTree(b, one))
            && ((idx = leaf->index) == 0 || IsTree(idx, one))
            && b != 0)
            leaf = b;
        if (IsTree(leaf, one)) {
            if (leaf->sym->def == prev) {
                prev = SduRemoveNoEffectDef(leaf);
                Tuple::Free(leaf);
                return prev;
            }
            SduRemoveNoEffectDef(leaf);
        }
        Tuple::Free(leaf);
        return prev;
    }
    prev = leaf->prev;
    ty = leaf->type;
    Tuple::Unlink(leaf);
    if (ty.BaseType() != 6 && ty.BaseType() != 7) {
        tl = Tuple::MakeTmpVar(ty);
        return Tuple::MakeUnary(0x510, leaf->type, tl, leaf, Tuple::InsertListAfter, prev);
    }
    c = Tuple::MakeIntConst(g_103f336c, (int)(ty.bits & 0xfff));
    rl = Tuple::MakeTmpReg(leaf->type);
    mb = Tuple::MakeMbUnary(0x525, leaf->type, rl, leaf, c, Tuple::InsertListAfter, prev);
    se = Tuple::MakeExcept(0x577, leaf->type);
    Tuple::AppendSrc(se, mb->dst);
    mb->dst->sym->def = mb;
    Tuple::InsertListAfter(mb, se, 0);
    return se;
}
