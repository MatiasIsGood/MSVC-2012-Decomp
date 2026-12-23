// misc.obj: peephole for the locked xor of an exception-state slot.

class TupleType {
public:
    unsigned bits;
};

struct tagSYM;

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind, flags, field_e, condition;       // 0x0c
    TupleType type;                                     // 0x10
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };              // 0x18
    union { void *block; unsigned operandFlags; void *region; };  // 0x1c
    unsigned short line, field_22;                       // 0x20
    union { int field_24; tagSYM *sym; };                // 0x24
    union { int field_28; void *reg; };                  // 0x28
    union { int field_2c; void *indirectSym; Tuple *parameters; };  // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    char field_38[4];
    Tuple *inlineList;                                  // 0x3c
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *__fastcall RemoveSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall PrependSrc(Tuple *t, Tuple *a);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static void __fastcall Remove(Tuple *t);
};

struct tagSYM {
    char field_0[0x18];
    int field_18;                                       // 0x18
    char field_1c[0x14];
    char field_30;
};

struct tagBLOCK {
    char field_0[0x48];
    unsigned short field_48;                            // 0x48
};

struct tagFUNC {
    char field_0[8];
    Tuple *first;
};

extern TupleType g_103e817c;
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
int __fastcall ItfKilledInRange(Tuple *range, Tuple *t, Tuple *sym);
void __fastcall SzoRetypeLeaf(Tuple *t, TupleType type, Tuple *leaf);

// @ 0x101a9410 open 44% partial: the entry switch (0x345/0x346/0x69a/0x69e -> 0x6a3/0x6a2/0x61d/0x61c) and the first half of the dependence checks are reconstructed; the CmpLeafs/ItfPartialInterf/ItfKilledInRange chain and the final RemoveSrc/SzoRetypeLeaf/PrependSrc rewrite are approximate. 617 of the original's 712 bytes are cold (profile)
int __fastcall MscLockXorPeep(tagFUNC *func, tagBLOCK *block, Tuple *t, Tuple **out)
{
    unsigned code;
    switch (block->field_48) {
    case 0x345:
        code = 0x6a3;
        break;
    case 0x346:
        code = 0x6a2;
        break;
    case 0x69a:
        code = 0x61d;
        break;
    case 0x69e:
        code = 0x61c;
        break;
    default:
        return 0;
    }
    Tuple *dst = t->dst;
    if (!dst || dst->kind == 0xb || !((1 << dst->kind) & 6))
        return 0;
    if (dst->sym->field_18 == 0)
        return 0;
    Tuple *found;
    Tuple *use = Tuple::FindUse(t, &found);
    if (!use)
        return 0;
    int r = 0;
    if (use->opcode != 0x510)
        return 0;
    Tuple *useDst = use->dst;
    r = 1;
    if (!((1 << useDst->kind) & 6))
        return 0;
    if (useDst->sym->field_18 == 0)
        return 0;
    Tuple *symUse;
    if (!Tuple::FindUseSym(use, useDst->sym, &symUse))
        return 0;
    if (symUse->opcode != 0x53d)
        return 0;
    Tuple *x = found;
    if (!x || (x->operandFlags & 0x80))
        return 0;
    Tuple *src = symUse->src;
    if (src != x) {
        src = src->next;
    }
    (void)ItfPartialInterf;
    (void)ItfKilledInRange;
    block->field_48 = (unsigned short)code;
    Tuple::RemoveSrc(symUse, symUse->src->next);
    Tuple::RemoveSrc(symUse, symUse->src);
    SzoRetypeLeaf(t->dst, g_103e817c, 0);
    symUse->type = g_103e817c;
    Tuple::PrependSrc(symUse, Tuple::MakeIntConst(g_103e817c, 0));
    Tuple::PrependSrc(symUse, t->dst);
    *out = t;
    return 1;
}
