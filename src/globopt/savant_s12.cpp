// globlopt functions reconstructed from 17.00.61030: LoptCalcBinary, LoptFinishLoopCount,
// LoptGenAddressModeExpression, LoptCanonInductionVariables.
//
// The layouts are the offsets read off the disassembly; each class declares only what the
// functions of this file touch.

enum tagMEMPOOL { MP_HEAP = 0 };

enum TyBaseType { TB_2 = 2, TB_6 = 6 };
enum TyFEAlign { ALIGN_FFF = 0xfff };

struct tagSYM;
struct tagBLOCK;
struct tagLOOP;
struct tagBV;
struct LoptSymUse;

class TupleType {
public:
    unsigned bits;                                              // 0x00
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align)
    {
        Init(base, size, align);
    }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    int IsCompatibleWith(TupleType other) const;
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

class Tuple;

typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;                       // 0x00
    Tuple *next;                        // 0x04
    int opcode;                         // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;                // 0x0d
    unsigned char field_e;              // 0x0e
    unsigned char condition;            // 0x0f
    TupleType type;                     // 0x10
    int field_14;                       // 0x14
    union { Tuple *prev; void *field_18; };  // 0x18
    union { void *field_1c; unsigned operandFlags; }; // 0x1c
    unsigned short line;                // 0x20
    unsigned short field_22;            // 0x22
    union { tagSYM *sym; int field_24; };    // 0x24
    union {
        struct { unsigned field_28; unsigned field_2c; };
        unsigned __int64 val64;         // 0x28
    };
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34

    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                          InsertFn insert, Tuple *where);
    static void __fastcall RemoveSrc(Tuple *t, Tuple *src);
    static tagBLOCK *__fastcall FindBlock(Tuple *t);
    static void __fastcall SwapSrcs(Tuple *t);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *__fastcall MakeHshBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                          InsertFn insert, Tuple *where);
    static Tuple *__fastcall MakeHshUnary(unsigned long opcode, TupleType type, Tuple *a,
                                         InsertFn insert, Tuple *where);
    static int __fastcall HasVolatile(Tuple *t);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *__fastcall Volatilize(Tuple *t, int a);
};

struct LoptSymUse {
    int field_0;                        // 0x00
    Tuple *add;                         // 0x04
};

struct tagSYM {
    unsigned bits;                      // 0x00
    void *field_4;                      // 0x04
    unsigned short field_8;             // 0x08
    unsigned char field_a;              // 0x0a
    unsigned char field_b;              // 0x0b
    union { tagSYM *field_c; void *ptr_c; }; // 0x0c
    union { int field_10; tagSYM *link_10; }; // 0x10
    void *field_14;                     // 0x14
    union { int field_18; void *ptr_18; };   // 0x18
    char field_1c[4];                   // 0x1c
    unsigned field_20;                  // 0x20
    union { tagSYM *field_24; unsigned u24; }; // 0x24
    int field_28;                       // 0x28
    char field_2c[0x30];                // 0x2c..0x5b
    union { LoptSymUse *uses; void *field_5c; }; // 0x5c
};

struct tagBVNode {
    unsigned key;                       // 0x00
    unsigned __int64 words;             // 0x04
    tagBVNode *next;                    // 0x0c
};

struct tagBV {
    tagBVNode *root;                    // 0x00
};

struct tagBLOCK {
    tagBLOCK *next;                     // 0x00
    void *field_4;                      // 0x04
    void *field_8;                      // 0x08
    void *field_c;                      // 0x0c
    void *field_10;                     // 0x10
    void *field_14;                     // 0x14
    void *field_18;                     // 0x18
    Tuple *first;                       // 0x1c
    Tuple *last;                        // 0x20
    char field_24[0x78];                 // 0x24..0x9b
    tagBV *field_9c;                    // 0x9c
    char field_a0[0xc];                 // 0xa0..0xab
    tagLOOP *owner;                     // 0xac
    char field_b0[8];                   // 0xb0..0xb7
    unsigned long field_b8;             // 0xb8
};

struct tagLOOP {
    char pad_0[0x14];                   // 0x00
    union { tagBLOCK *firstBlock; void *field_14; }; // 0x14
    union { tagBLOCK *lastBlock; tagBLOCK **endBlock; }; // 0x18
};

// The thread block, seen from offset 8 (the `add eax, 8` in the original).
struct LoptTls {
    char pad_0[0xdd84];                 // 0x00..0xdd83
    tagBV *bv_dd84;                     // 0xdd84 (tls 0xdd8c)
    char pad_dd88[0xdde0 - 0xdd88];     // 0xdd88..0xdddf
    Tuple *calcList;                    // 0xdde0 (tls 0xdde8)
};
extern __declspec(thread) LoptTls tls_8;

extern const unsigned __int64 BIT_masks[];  // ?BIT_masks@@3QB_KB
extern const unsigned short g_10027c60[];

void __fastcall LoptCalcClear();
void __fastcall LoptChangeLeafType(Tuple *t, TupleType type);
Tuple *__fastcall SduReplicatePureTree(tagSYM *sym, Tuple **a, Tuple **b);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *t);
Tuple *__fastcall OptInstrExpr(Tuple *t);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long off);
unsigned long __fastcall MapOpcode(unsigned long opcode);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall LoptIsInductionVariable(Tuple *t);
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
unsigned char __fastcall GoptInstrDominates(Tuple *a, Tuple *b);
Tuple *__fastcall LoptGetInitValue(Tuple *t, tagLOOP *loop);
void __fastcall LoptCalcDirectionAndStep(unsigned char *dir, unsigned char *step,
                                         Tuple **out, Tuple *a, Tuple *b, tagLOOP *loop);
int __fastcall LoptOverflowIV(Tuple *a, Tuple *b, Tuple *c, tagLOOP *loop,
                             unsigned char dir, unsigned char step, Tuple *out);
Tuple *__fastcall LoptCalcLoopLength(tagLOOP *loop, Tuple *a, Tuple *b, Tuple *c,
                                     unsigned char d, Tuple *e);
void __fastcall assert(const unsigned short *file, int line);
Tuple *__fastcall LoptGenAddressModeExpressionCommon(Tuple *a, Tuple *b, TupleType type);
void __fastcall LoptUpdateUseInAddressMode(Tuple *a, Tuple *b, Tuple *c);
void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char a, unsigned char b,
                                        unsigned char c, unsigned char d);

// @ 0x10160c60 open 88% regalloc: cb is spilled and reloaded where the original keeps it in ebx, the type-fix calls and the stack slots are assigned differently, and the profile block order differs
Tuple *__fastcall LoptCalcBinary(Tuple *a, Tuple *b, unsigned long op)
{
    LoptCalcClear();
    LoptTls *tls = &tls_8;
    __assume(tls != 0);
    Tuple *calc = tls->calcList;
    Tuple *ca = Tuple::Copy(a, MP_HEAP);
    Tuple *cb = Tuple::Copy(b, MP_HEAP);
    TupleType type = ca->type;
    if (type.BaseType() == 6 || type.BaseType() == 7) {
        type = cb->type;
        if (type.BaseType() == 6 || type.BaseType() == 7) {
            type = TupleType((TyBaseType)2, (unsigned short)(ca->type.bits & 0xfff), (TyFEAlign)0xfff);
            LoptChangeLeafType(ca, type);
            LoptChangeLeafType(cb, type);
        } else {
            LoptChangeLeafType(ca, type);
        }
    } else {
        LoptChangeLeafType(cb, type);
    }
    TupleType leafType = ca->type;
    Tuple *t = Tuple::MakeTmpBinary(op, leafType, ca, cb, Tuple::InsertBefore, calc);
    Tuple *list;
    SduReplicatePureTree(t->dst->sym, &list, &cb);
    LoptCalcClear();
    for (Tuple *p = list->next; p; p = p->next)
        Tuple::InsertBefore(calc, p);
    Tuple *block = calc->prev;
    Tuple *leaf = block->src;
    while (leaf) {
        LoptChangeLeafType(leaf, leafType);
        leaf = leaf->next;
    }
    if (block->dst->sym->field_c->field_10)
        SymSetSyDef(block->dst->sym, 0);
    else
        block->dst->sym->field_18 = 0;
    OptInstrExpr(block);
    Tuple *result = calc->prev;
    if (result->opcode != 0x52d)
        return result;
    Tuple *src = result->src;
    if (src->kind != 7)
        return result;
    if (src->next->kind != 3)
        return result;
    __int64 v = src->next->sym->field_28;
    if (v < result->val64)
        return result;
    __int64 delta = v - result->val64;
    if (delta != (__int64)(int)delta)
        return result;
    TupleType tt((TyBaseType)6, 0, (TyFEAlign)((unsigned __int64)delta >> 32));
    tagSYM *equiv = SymMakeEquiv(src->next->sym->field_c, tt, 0, (long)delta);
    Tuple::RemoveSrc(result, result->src);
    result->opcode = MapOpcode(0x516);
    result->src->sym = equiv;
    return result;
}

// @ 0x10159870 open 90% regalloc: loop stays in edi and a in [ebp-0xc] where the original has loop in [ebp-4] and a in [ebp-8]; the assert block stands inline instead of in the cold area
Tuple *__fastcall LoptFinishLoopCount(tagLOOP *loop, Tuple *a, Tuple *b, Tuple *c, Tuple *d, unsigned char *e)
{
    LoptSymUse *use = a->sym->uses;
    if (!use || use->field_0)
        return 0;
    Tuple *add = use->add;
    tagBLOCK *block = Tuple::FindBlock(add);
    if (block->owner != loop)
        assert(g_10027c60, 0x1a09);
    if (!FbvTestBit(loop->lastBlock->field_9c, block->field_b8))
        return 0;
    Tuple *cand = add->prev;
    if (cand->opcode != 0x52c && cand->opcode != 0x52d)
        return 0;
    Tuple *src = cand->src;
    if (!LoptIsInductionVariable(src) || !LoptIsRegionConstant(src->next)) {
        if (cand->opcode != 0x52c)
            return 0;
        if (!LoptIsRegionConstant(src))
            return 0;
        if (!LoptIsInductionVariable(src->next))
            return 0;
        Tuple::SwapSrcs(cand);
    }
    bool dominates = GoptInstrDominates(b, cand) != 0;
    if (Tuple::CmpLeafs(cand->dst, add->src) || Tuple::CmpLeafs(add->dst, cand->src))
        return 0;
    Tuple *leaf = Tuple::Copy(cand->src->next, MP_HEAP);
    if (leaf->kind != 7)
        return 0;
    Tuple *leaf2 = Tuple::Copy(leaf, MP_HEAP);
    if (cand->opcode == 0x52d)
        leaf->val64 = -leaf->val64;
    Tuple *init = LoptGetInitValue(a, loop);
    if (!init)
        return 0;
    if (!((1 << init->type.BaseType()) & 0x1e))
        return 0;
    if (!init->type.IsCompatibleWith(c->type))
        return 0;
    if ((init->type.bits & 0xfff) > 8 || (c->type.bits & 0xfff) > 8 || (leaf->type.bits & 0xfff) > 8)
        return 0;
    unsigned char dir, step;
    LoptCalcDirectionAndStep(&dir, &step, &leaf2, leaf2, cand, loop);
    int overflow = LoptOverflowIV(b, a, c, loop, dir, step, leaf2);
    *e = (unsigned char)overflow;
    return LoptCalcLoopLength((tagLOOP *)e, init, c, leaf, dominates, d);
}

// @ 0x1019fbe0 open 90% regalloc: the switch cases are placed and allocated differently (argument reservation is push/push against the original sub esp,0xc)
Tuple *__fastcall LoptGenAddressModeExpression(Tuple *a, Tuple *b)
{
    switch (b->opcode) {
    case 0x4fe: {
        Tuple *src = b->src;
        TupleType type = src->type;
        Tuple *t = LoptGenAddressModeExpressionCommon(a, b, type);
        if (t) {
            Tuple *r = Tuple::MakeHshBinary(0x52c, type, src, t, Tuple::InsertBefore, a);
            LoptUpdateUseInAddressMode(a, r, src);
            if (src->operandFlags & 0x100)
                Tuple::Volatilize(r, 0);
            src = r->dst;
        }
        return Tuple::Copy(src, MP_HEAP);
    }
    case 0x4ff: {
        Tuple *left = b->src;
        Tuple *right = b->dst;
        TupleType type = right->type;
        Tuple *t = LoptGenAddressModeExpressionCommon(a, b, type);
        if (t) {
            Tuple *r = Tuple::MakeHshBinary(0x52c, type, right, t, Tuple::InsertBefore, a);
            LoptUpdateUseInAddressMode(a, r, right);
            if (right->operandFlags & 0x100)
                Tuple::Volatilize(r, 0);
            left = r->dst;
        }
        unsigned n = b->operandFlags & 0xf;
        if (n) {
            Tuple *k = Tuple::MakeIntConst(type, (__int64)1 << n);
            Tuple *r = Tuple::MakeHshBinary(0x52e, type, right, k, Tuple::InsertBefore, a);
            LoptUpdateUseInAddressMode(a, r, right);
            if (Tuple::HasVolatile(right))
                Tuple::Volatilize(r, 0);
            right = r->dst;
        }
        Tuple *r = Tuple::MakeHshBinary(0x52c, type, left, right, Tuple::InsertBefore, a);
        LoptUpdateUseInAddressMode(a, r, right);
        LoptUpdateUseInAddressMode(a, r, left);
        return Tuple::Copy(r->dst, MP_HEAP);
    }
    case 0x501: {
        Tuple *dst = b->dst;
        TupleType type = dst->type;
        Tuple *t = LoptGenAddressModeExpressionCommon(a, b, type);
        Tuple *r = 0;
        unsigned n = b->operandFlags & 0xf;
        if (n) {
            Tuple *k = Tuple::MakeIntConst(type, (__int64)1 << n);
            r = Tuple::MakeHshBinary(0x52e, type, dst, k, Tuple::InsertBefore, a);
            LoptUpdateUseInAddressMode(a, r, dst);
            if (dst->operandFlags & 0x100)
                Tuple::Volatilize(r, 0);
            dst = r->dst;
        }
        if (t) {
            r = Tuple::MakeHshBinary(0x52c, type, dst, t, Tuple::InsertBefore, a);
            LoptUpdateUseInAddressMode(a, r, dst);
        }
        return Tuple::Copy(r->dst, MP_HEAP);
    }
    default:
        assert(g_10027c60, 0x3121);
        return 0;
    }
}

// @ 0x1017cd40 open 89% regalloc: the block and leaf cursors and the saved slots are assigned differently; 515 bytes against the original 473 in the hot part
unsigned char __fastcall LoptCanonInductionVariables(tagLOOP *loop)
{
    unsigned char changed = 0;
    for (tagBLOCK *block = loop->firstBlock; block != *loop->endBlock; block = block->next) {
        for (Tuple *instr = block->first->next; instr != block->last; instr = instr->next) {
            if (!(instr->flags & 1))
                continue;
            unsigned char flag = 0;
            for (Tuple *leaf = instr->src; leaf; leaf = leaf->next) {
                if (leaf->kind != 2)
                    continue;
                tagSYM *sym = leaf->sym;
                if (!sym)
                    continue;
                tagSYM *other = sym->field_c;
                if (!other)
                    continue;
                int off = sym->field_28;
                while (other) {
                    if (other->field_28 > off) {
                        other = other->link_10;
                        continue;
                    }
                    if ((unsigned)(other->u24 + other->field_28) < (unsigned)(sym->u24 + off)) {
                        other = other->link_10;
                        continue;
                    }
                    unsigned key = other->field_20;
                    unsigned masked = key & 0xffffffc0;
                    tagBVNode *node = tls_8.bv_dd84->root;
                    while (node && node->key < masked)
                        node = node->next;
                    if (!node || node->key != masked) {
                        other = other->link_10;
                        continue;
                    }
                    if (!(node->words & BIT_masks[key & 0x3f])) {
                        other = other->link_10;
                        continue;
                    }
                    if (sym == other) {
                        off = sym->field_28;
                        other = other->link_10;
                        continue;
                    }
                    Tuple *t = Tuple::Copy(leaf, MP_HEAP);
                    TupleType type;
                    type.bits = other->bits;
                    Tuple::ChangeLeafType(t, type);
                    unsigned v = other->u24;
                    if (sym->u24 == v) {
                        // nothing to make equivalent
                    } else if (type.BaseType() == 6 || type.BaseType() == 7) {
                        TupleType tt((TyBaseType)2, (unsigned short)(unsigned short)v, (TyFEAlign)0xfff);
                        t->sym = SymMakeEquiv(t->sym, tt, v, 0);
                        Tuple::ChangeLeafType(t, tt);
                    }
                    Tuple *u = Tuple::MakeHshUnary(0x514, leaf->type, t, Tuple::InsertBefore, instr);
                    leaf->sym = u->dst->sym;
                    u->line = instr->line;
                    flag = 1;
                    break;
                }
            }
            if (flag) {
                GoptRehashLexicalHelper(instr, 0, 0, 0, 0);
                changed = 1;
            }
        }
    }
    return changed;
}
