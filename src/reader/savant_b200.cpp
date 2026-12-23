// build: /GS
// Three functions of reader.obj, wpabu.obj and wpautl.obj together. Each part
// declares the shared records as its own object file sees them.
#include "real_constant.h"

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type, 0..11: the size
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

struct tagSYM;
struct tagFUNC;
struct tagTUPSTACK;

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
    union { int field_1c; unsigned operandFlags; };  // +0x1c
    unsigned short line;                            // +0x20
    unsigned short field_22;                        // +0x22
    union { int field_24; tagSYM *sym; };            // +0x24
    union { int field_28; tagSYM *reg; };            // +0x28
    union { int field_2c; tagSYM *indirectSym; };    // +0x2c
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34

    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static __int64 __fastcall MaxValForType(TupleType type);
    static __int64 __fastcall MinValForType(TupleType type);
    static Tuple *__fastcall MakeFloatConst(TupleType type, s_realt *r);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                                         void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static void __fastcall InsertListAfter(Tuple *where, Tuple *list);
    static void __fastcall InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *a);
    static Tuple *__fastcall GetListTail(Tuple *t);
    static Tuple *__fastcall MakeIntrinsic(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                           Tuple *c, Tuple *d, Tuple *e, unsigned short n,
                                           void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
};

// ---------------------------------------------------------------------------
// wpautl.obj: the low/high tuple range implied by a comparison.

// wpautl.obj's tuple types (initializers.cpp: 0x1008, 0x2008 and 0x5008).
extern TupleType g_103f9884, g_103f9888, g_103f988c;

// @ 0x1012d7c0 open 85% frame: 4 bytes of alignment padding (frame align pad), and the profile-ordered blocks and switch dispatch differ
unsigned char __fastcall WpaSetRangeHelper(Tuple *value, Tuple *type, Tuple **low, Tuple **high,
                                           unsigned char *flags, unsigned char *kind)
{
    *kind = 0;
    unsigned delta = 0;
    unsigned isInt = (1 << type->type.BaseType()) & 0x1e;
    if (isInt) {
        if (*flags == 4) {
            *flags = 6;
            delta = 1;
        }
    }
    if (isInt) {
        if (*flags == 3) {
            *flags = 5;
            delta = 1;
        }
    }
    if (*flags == 2) {
        *flags = 1;
        *kind = 1;
    }
    switch (*flags) {
    case 6:
    case 4:
        if ((1 << type->type.BaseType()) & 0x1e) {
            Tuple *lo = Tuple::MakeIntConst(g_103f9884, (__int64)value->field_28 + delta);
            *low = lo;
            Tuple *hi = Tuple::MakeIntConst(g_103f9884, Tuple::MaxValForType(g_103f9884));
            *high = hi;
            if (type->type.bits == g_103f9888.bits) {
                __int64 max = Tuple::MaxValForType(g_103f9888);
                if (*(__int64 *)&lo->field_28 > max)
                    return 0;
                *(__int64 *)&hi->field_28 = max;
            }
        } else if (type->type.BaseType() == 5) {
            s_realt real;
            *low = value;
            *(unsigned long long *)&real.value = 0x7ff0000000000000;
            real.precision = 8;
            *high = Tuple::MakeFloatConst(g_103f988c, &real);
        }
        break;
    case 5:
    case 3:
        if ((1 << type->type.BaseType()) & 0x1e) {
            Tuple *lo = Tuple::MakeIntConst(g_103f9884, Tuple::MinValForType(g_103f9884));
            *low = lo;
            Tuple *hi = Tuple::MakeIntConst(g_103f9884, (__int64)value->field_28 - delta);
            *high = hi;
            if (type->type.bits == g_103f9888.bits) {
                __int64 min = Tuple::MinValForType(g_103f9888);
                if (min > *(__int64 *)&hi->field_28)
                    return 0;
                *(__int64 *)&lo->field_28 = min;
            }
        } else if (type->type.BaseType() == 5) {
            s_realt real;
            *(unsigned long long *)&real.value = 0xfff0000000000000;
            real.precision = 8;
            *low = Tuple::MakeFloatConst(g_103f988c, &real);
            *high = value;
        }
        break;
    default:
        *high = value;
        *low = value;
        break;
    }
    return 1;
}

// ---------------------------------------------------------------------------
// reader.obj: a memory copy rebuilt as an intrinsic.

struct tagNODE {
    char field_0[4];
    TupleType type;                                 // +4
    char field_8[4];
    unsigned short field_c;                         // +0xc
    unsigned short field_e;
    char field_10[0xc];
    unsigned char flags;                            // +0x1c
    char field_1d[0x13];
    unsigned char field_30;                         // +0x30
};

// What this function uses of the reader's tuple stack frame.
struct tagTUPSTACK {
    tagTUPSTACK *next;                              // +0
    void *held;                                     // +4
    Tuple *top;                                     // +8
    unsigned short field_c;                         // +0xc
    unsigned short field_e;
    Tuple *field_10;                                // +0x10
    tagTUPSTACK *prelist;                           // +0x14
    tagTUPSTACK *postlist;                          // +0x18
};

// The thread's block: the reader's registers at 0xdca0, 0xdcd0 and 0x108c4.
struct ReaderThreadState {
    char pad_0[0xdca0];
    TupleType field_dca0;
    char pad_dca4[0xdcd0 - 0xdca4];
    tagFUNC *field_dcd0;
    char pad_dcd4[0x108c4 - 0xdcd4];
    TupleType field_108c4;
};

extern int tls_index;                               // __tls_index
extern "C" unsigned long __readfsdword(unsigned long offset);
extern TupleType g_103ea4cc, g_103ea4bc;
Tuple *__fastcall RdrUnextract(tagTUPSTACK *stack, unsigned char *a, unsigned char *b);
Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *stack, int a, TupleType type);
Tuple *__fastcall RdrRegenTupVal(tagTUPSTACK *stack);
void __fastcall RdrTopStackMerge(tagTUPSTACK **stack, Tuple **out, Tuple **outPrev, int flag);
Tuple *__fastcall MscProcessIntrinsic(tagFUNC *func, Tuple *t);
void __fastcall RdrHoistTupStack(tagTUPSTACK *stack);
Tuple *__fastcall RdrExtract(tagTUPSTACK *stack, TupleType type, unsigned long offset,
                            unsigned short bit, unsigned char count);

// Exchanges the first two frames of the chain (savant_b202.cpp has the same one).
static __forceinline void SwapTop(tagTUPSTACK **stack)
{
    tagTUPSTACK *s = *stack;
    *stack = s->next;
    s->next = (*stack)->next;
    (*stack)->next = s;
}

// @ 0x10177970 open 90% regalloc: the stack parameter and the new list head stay in registers in the original, 4 bytes of frame padding
void __fastcall RdrMemcpy(tagTUPSTACK **stack, tagNODE *node)
{
    unsigned char byte0, byte1;
    RdrUnextract(*stack, &byte0, &byte1);
    int mask = (int)(1i64 << (unsigned char)(byte1 - 1));
    Tuple *dst0 = RdrTopStackDst(*stack, 0, g_103ea4cc);
    Tuple *c0 = Tuple::MakeIntConst(g_103ea4bc, mask);
    Tuple *u0 = Tuple::MakeTmpUnary(0x50d, g_103ea4bc, c0, Tuple::InsertListAfter, (*stack)->top);
    Tuple *u0dst = u0->dst;
    (*stack)->top = u0;
    SwapTop(stack);
    Tuple *regen = RdrRegenTupVal(*stack);
    Tuple *dst1 = RdrTopStackDst(*stack, 0, g_103ea4cc);
    int mask1 = (int)(1i64 << (unsigned char)(node->field_30 - 1));
    Tuple *c1 = Tuple::MakeIntConst(g_103ea4bc, mask1);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, g_103ea4bc, c1, Tuple::InsertListAfter, (*stack)->top);
    RdrTopStackMerge(stack, 0, 0, 1);
    ReaderThreadState *thread = (ReaderThreadState *)((void **)__readfsdword(0x2c))[tls_index];
    Tuple *c2 = Tuple::MakeIntConst(g_103ea4bc, thread->field_108c4.bits);
    Tuple *u2 = Tuple::MakeTmpUnary(0x50d, g_103ea4bc, c2, Tuple::InsertListAfter, (*stack)->top);
    (*stack)->top = u2;
    Tuple *u3 = Tuple::MakeTmpUnary(0x50d, dst0->type, dst0, Tuple::InsertListAfter, (*stack)->top);
    (*stack)->top = u3;
    Tuple *u4 = Tuple::MakeTmpUnary(0x50d, dst1->type, dst1, Tuple::InsertListAfter, (*stack)->top);
    (*stack)->top = u4;
    Tuple *intrin = Tuple::MakeIntrinsic(0x553, thread->field_dca0, 0, (*stack)->top->dst,
                                         u3->dst, u2->dst, 0, 0xac, Tuple::InsertListAfter, (*stack)->top);
    Tuple::AppendSrc(intrin, u1->dst);
    Tuple::AppendSrc(intrin, u0dst);
    (*stack)->top = MscProcessIntrinsic(thread->field_dcd0, intrin);
    RdrHoistTupStack(*stack);
    Tuple::InsertListAfter((*stack)->top, regen, 0);
    (*stack)->top = Tuple::GetListTail(regen);
    RdrExtract(*stack, node->type, thread->field_108c4.bits, node->field_c, node->field_30);
    (*stack)->field_c |= 0x20;
}

// ---------------------------------------------------------------------------
// wpabu.obj: the uses of a tuple in the bottom-up restrict analysis.

enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };

struct tagFUNC;

// The WPA symbol: type at 0, the full symbol at +4 through the root link.
struct tagSYMBOL {
    char pad_0[0x34];
    unsigned char kind;                             // +0x34
};
struct tagSYM {
    int type;                                       // +0
    tagSYMBOL *symbol;                              // +4
    unsigned char field_8;                          // +8
    char pad_9[3];
    tagSYM *root;                                   // +0xc
};

// The thread block byte the pass sets while it walks an EH funclet.
struct WpaBUThreadState {
    char pad_0[0x115a8];
    unsigned char field_115a8;
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

int WpaSymCanBeRestrict(tagSYM *sym);
int WpaSymIsGlobal(tagSYM *sym);
int WpaSymIsRestrict(tagSYM *sym, int user);
void WpaSetSymNoRestrict(tagSYM *sym, WPA_PHASE phase);
void __fastcall WpaBottomUpSetSymNoRestrict(tagSYM *sym, Tuple *t, WPA_PHASE phase);
int WpaTupCanConsiderRestrictSym(Tuple *t);
Tuple *WpaBUFindDef(Tuple *use, Tuple *operand);
int WpaBUOpargIsRestrict(Tuple *t, int a, WPA_PHASE phase);
int WpaBUTupUsedInRestrictSafeContextOnly(Tuple *t, int allowCopy, int arithmetic, WPA_PHASE phase);
int WpaIsRestrictByDesignParam(tagFUNC *func, tagSYM *sym);
void WpaBUSetNotRestrictAddrExprChain(Tuple *use, Tuple *operand, WPA_PHASE phase);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *symbol, unsigned value);
Tuple *EhFuncletTuples(Tuple *t);

// @ 0x1010dbb0 open 82% regalloc: phase is copied to a register for the dead second argument, and the original's jump table is a compare chain here; the frame is 8-aligned through an align(8) local
void __fastcall WpaBUProcessUses(tagFUNC *func, Tuple *t, WPA_PHASE phase, int a)
{
    // The original's frame is 8-aligned (`and esp, -8`); an over-aligned local asks for the same.
    __declspec(align(8)) int checked = 0;
    for (Tuple *use = t->src;; use = use->next) {
        if (!use) {
            int was = checked;
            checked++;
            if (was)
                break;
            use = t->dst;
            if (!use)
                break;
        }
        if (use->kind == 6 && (use->operandFlags & 0x100))
            WpaBUSetNotRestrictAddrExprChain(t, use->src, phase);
    }
    if (a) {
        for (Tuple *use = t->src; use; use = use->next)
            if (WpaTupCanConsiderRestrictSym(use))
                WpaBottomUpSetSymNoRestrict(use->sym, (Tuple *)phase, phase);
        return;
    }
    switch (t->opcode) {
    case 0x50d: {
        Tuple *use = t->src;
        if (use->kind != 2)
            return;
        if (!WpaSymCanBeRestrict(use->sym))
            return;
        if (!(use->operandFlags & 0x100) && WpaBUOpargIsRestrict(t, (int)phase, phase))
            return;
        if (phase == WPAP_BOTTOMUP && WpaSymIsGlobal(use->sym))
            WpaSymIsRestrict(use->sym, 0);
        tagSYM *sym = t->src->sym;
        tagSYMBOL *symbol = sym->root->symbol;
        if (symbol->kind != 1)
            return;
        SSSetIsWpaNoRestrict(symbol, 1);
        return;
    }
    case 0x528: {
        Tuple *use = t->src;
        if (!use)
            return;
        Tuple *def = WpaBUFindDef(t, use);
        if (def)
            use = def;
        if (!WpaTupCanConsiderRestrictSym(use))
            return;
        tagSYM *sym;
        if (!(use->operandFlags & 0x100)) {
            sym = use->sym;
            if (sym->field_8 == 4)
                return;
            if (WpaIsRestrictByDesignParam(func, sym))
                return;
        } else {
            sym = use->sym;
        }
        WpaBottomUpSetSymNoRestrict(sym, (Tuple *)phase, phase);
        return;
    }
    case 0x53d:
    case 0x555:
        return;
    case 0x579: {
        Tuple *eh = EhFuncletTuples(t);
        if (!eh)
            return;
        unsigned idx = tls_index;
        void **base = (void **)__readfsdword(0x2c);
        int noCodeGen = NoCodeGenPass.value;
        for (; eh; eh = eh->next) {
            if (!(eh->flags & 1))
                continue;
            if (!noCodeGen) {
                WpaBUThreadState *thread = (WpaBUThreadState *)base[idx];
                thread->field_115a8 = 1;
            }
            WpaBUProcessUses(func, eh, phase, 1);
            noCodeGen = NoCodeGenPass.value;
            if (!noCodeGen) {
                WpaBUThreadState *thread = (WpaBUThreadState *)base[idx];
                thread->field_115a8 = 0;
            }
        }
        return;
    }
    default: {
        checked = 0;
        int safe = 1;
        for (Tuple *use = t->src; use; use = use->next) {
            unsigned flags = use->operandFlags;
            if (flags & 0x20000)
                continue;
            if (use->kind != 2)
                continue;
            if (!WpaSymCanBeRestrict(use->sym))
                continue;
            if (flags & 0x100) {
                WpaBottomUpSetSymNoRestrict(use->sym, (Tuple *)phase, phase);
                continue;
            }
            if (flags & 0x80)
                continue;
            int r;
            if (!checked) {
                r = WpaBUTupUsedInRestrictSafeContextOnly(t, 1, 0, phase);
                safe = r;
                checked = 1;
            } else {
                r = safe;
            }
            if (r)
                continue;
            tagSYM *sym = use->sym;
            if (phase == WPAP_BOTTOMUP) {
                if (WpaSymIsGlobal(sym)) {
                    WpaSymIsRestrict(sym, 0);
                    WpaSetSymNoRestrict(sym, phase);
                    continue;
                }
            }
            WpaSetSymNoRestrict(sym, phase);
        }
        return;
    }
    }
}
