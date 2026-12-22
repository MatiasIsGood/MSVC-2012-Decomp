// Linear function test replacement of a loop's exit compare: the compare of the basic induction variable
// against its bound is rewritten to test each derived induction variable against a transformed bound.
struct tagSYM;
struct tagLOOP;
struct tagFUNC;
struct tagBV;

enum tagMEMPOOL { MEMPOOL_0 = 0 };

class TupleType {
public:
    union {
        unsigned bits;
        struct {
            unsigned size : 12;
            unsigned base : 5;
        };
    };
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned operandFlags;
    unsigned short line;
    unsigned short field_22;
    union {
        tagSYM *sym;
        struct {
            unsigned char field_24;
            unsigned char field_25;
        };
    };
    union {
        struct {
            int low;
            int high;
        };
        __int64 value;                             // of an integer constant
    };
    Tuple *src;
    Tuple *dst;

    TupleType &get_tupleType();
    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static void __fastcall Free(Tuple *t);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall FindSrcSym(Tuple *t, tagSYM *sym);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static void __fastcall ReverseCBranch(Tuple *t);
};

struct DefNode {
    DefNode *next;
    Tuple *instr;
};

struct tagSYM {
    TupleType type;
    char pad_4[0x58];
    DefNode *defs;                                  // 0x5c
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                                   // 0x1c
    Tuple *last;                                    // 0x20
};

struct tagLOOP {
    char pad_0[0x10];
    tagBLOCK *field_10;                             // 0x10
};

// A derived induction variable of the loop.
struct _induct {
    tagSYM *sym;
    Tuple *field_4;                                 // the other term of the linear function
    int field_8;                                    // its opcode
    int field_c;
    _induct *next;                                  // 0x10
};

extern __declspec(thread) tagBV *tls_ddb4;
extern __declspec(thread) tagBV *tls_de08;

void __fastcall LoptCalcClear();
unsigned char __fastcall LoptIsInductionVariable(Tuple *t);
void __fastcall LoptCalcDirectionAndStep(unsigned char *dir, unsigned char *step, Tuple **out,
                                         Tuple *a, Tuple *b, tagLOOP *loop);
int __fastcall LoptOverflowIV(Tuple *cmp, Tuple *iv, Tuple *bound, tagLOOP *loop, unsigned char dir,
                              unsigned char step, Tuple *stepValue);
_induct *__fastcall LoptFindBestIV(tagSYM *sym, Tuple *t, tagLOOP *loop, TupleType type, int dir,
                                   int step);
Tuple *__fastcall LoptGetIVInitialValue(Tuple *t, tagLOOP *loop);
Tuple *__fastcall LoptLftrMakeRC(TupleType type, unsigned long op, Tuple *a, Tuple *b, tagLOOP *loop);
unsigned char __fastcall GoptGetCondCode(Tuple *t);
Tuple *__fastcall LoptCalcRegionConstantValue(Tuple *t, tagLOOP *loop);
int __fastcall ItfKilledInRange(Tuple *first, Tuple *last, Tuple *leaf);
unsigned char __fastcall GoptCopyPropagation(Tuple *t);
int __fastcall LoptHasDominateDef(Tuple *t, tagSYM *sym);
Tuple *__fastcall LoptRegenIV(Tuple *iv, TupleType type, Tuple *step, unsigned long op, tagSYM *sym,
                              int found, tagLOOP *loop, tagFUNC *func);
void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char a, unsigned char b, unsigned char c,
                                        unsigned char d);
void __declspec(noreturn) __fastcall assert(const unsigned short *file, int line);

static __forceinline unsigned short width(const TupleType &type)
{
    return (unsigned short)type.bits & 0xfff;
}

static __forceinline __int64 constantValue(Tuple *c)
{
    return width(c->type) == 4 ? c->low : c->value;
}

// @ 0x1015ab80 open 91% regalloc: the loop over the definitions and the loop body keep other values in registers and frame 0x3c for 0x38; FindSrcSym result is spilled because edx is not known to survive the call; cold blocks are not moved
void __fastcall LoptLFTRCmp(Tuple *cmp, tagLOOP *loop, tagFUNC *func)
{
    LoptCalcClear();

    Tuple *bound = cmp->src;
    Tuple *iv;
    if (LoptIsInductionVariable(bound)) {
        iv = bound;
        bound = bound->next;
    } else {
        iv = bound->next;
    }
    tagSYM *sym = iv->sym;

    // Every definition of the variable must add or subtract one and the same step.
    Tuple *step = 0;
    int stepOp = 0;
    unsigned char found = 0;
    Tuple *increment;
    for (DefNode *d = sym->defs; d; d = d->next) {
        Tuple *def = d->instr;
        if (def->field_25 != 4) {
            found = 0;
            break;
        }
        increment = def->prev;
        if (increment->field_25 != 4)
            return;
        int opcode = increment->opcode;
        if (opcode != 0x52c && opcode != 0x52d)
            return;
        if (!step) {
            step = increment->src->next;
            stepOp = opcode;
            found = 1;
        } else if (stepOp != opcode || Tuple::CmpLeafs(step, increment->src->next)) {
            return;
        }
    }
    if (!found)
        return;

    unsigned char up;
    unsigned char down;
    Tuple *term;            // first the constant step, then each derived variable's other term
    LoptCalcDirectionAndStep(&up, &down, &term, step, increment, loop);
    if (LoptOverflowIV(cmp, iv, bound, loop, up, down, term))
        return;

    _induct *ind = LoptFindBestIV(sym, bound, loop, cmp->type, up, down);
    if (!ind)
        return;

    do {
        tagSYM *newSym = ind->sym;
        TupleType type = cmp->type;
        if (newSym->type.base == 1) {
            Tuple *leaf = Tuple::MakeSym(0x4fc, newSym->type, newSym);
            leaf->operandFlags |= 0x40;
            Tuple *init = LoptGetIVInitialValue(leaf, loop);
            if (init->kind == 7 && init->value < 0)
                type = newSym->type;
            Tuple::Free(leaf);
        }
        type.size = width(newSym->type);

        Tuple *newIv = Tuple::MakeSym(0x4fc, type, newSym);
        term = ind->field_4;
        int op = ind->field_8;
        Tuple *newBound = LoptLftrMakeRC(type, op, bound, term, loop);
        iv = Tuple::ReplaceSrc(cmp, iv, newIv);
        bound = Tuple::ReplaceSrc(cmp, bound, newBound);

        Tuple *newStep;
        if (step) {
            if (op == 0x52e)
                newStep = LoptLftrMakeRC(step->type, 0x52e, step, term, loop);
            else
                newStep = Tuple::Copy(step, MEMPOOL_0);
        }

        // Multiplying by a negative constant turns the comparison round.
        if (op == 0x52e && term->kind == 7 && constantValue(term) < 0) {
            // The operand FindUse hands back is not used; the slot of `term` takes it.
            Tuple::ReverseCBranch(Tuple::FindUse(cmp, &term));
            type = newSym->type;
            if (cmp->get_tupleType().base == 2 && type.base == 1 && GoptGetCondCode(cmp) == 6) {
                Tuple *value = LoptCalcRegionConstantValue(bound, loop);
                if (value->kind == 7 && constantValue(value) == 0) {
                    cmp->type = type;
                    cmp->src->type = type;
                    cmp->src->next->type = type;
                }
            }
        }

        if (!ItfKilledInRange(loop->field_10->first, loop->field_10->last, iv)) {
            tls_de08 = tls_ddb4;
            GoptCopyPropagation(cmp);
            Tuple *use = Tuple::FindSrcSym(cmp, newSym);
            if (use && !LoptHasDominateDef(cmp, newSym)) {
                if (!newStep)
                    assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\globlopt.c",
                           0x160a);
                LoptRegenIV(iv, type, newStep, stepOp, sym, (int)use, loop, func);
            }
        }
        GoptRehashLexicalHelper(cmp, 0, 0, 0, 0);

        step = newStep;
        ind = ind->next;
    } while (ind);

    LoptCalcClear();
}
