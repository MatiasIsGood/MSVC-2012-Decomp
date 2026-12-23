// Functions of lur.obj that rename the instructions of an induction variable.
#include "lur.h"

// NoCodeGenPass is an AccessControlled<int, ValidateNoWorkerWrite> in the original: the wrapper is what gives the
// global its public name.
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

// A symbol, as far as these functions read it.
struct tagSYM {
    char field_0[8];                // 0
    unsigned char kind;             // 8
    unsigned char field_9;          // 9
    unsigned char field_a;          // a
    char field_b;                   // b
    tagSYM *field_c;                // c
    int field_10;                   // 10
    int field_14;                   // 14
    int field_18;                   // 18
    int field_1c;                   // 1c
    int field_20;                   // 20
    int field_24;                   // 24
    int field_28;                   // 28
    char field_2c[0x18];            // 2c
    int field_44;                   // 44
};

enum FPMOperation { FPM_OP_11 = 0xb };

__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
int __fastcall LurSymsEqual(tagSYM *a, tagSYM *b);
Tuple *__fastcall LurInsertIntermediateIv(Tuple *a, Tuple *b, Tuple *c, __int64 d);
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation op);
int __fastcall LurStillInLoop(tagLOOP *loop, Tuple *t);
int __fastcall SsaCountRealUses(int n);
int __fastcall LurReductionOnlyInStride(tagLOOP *loop, Tuple *t, tagSYM *sym);

// Whether a symbol of kind 2 may be renamed: a plain constant or an increment of one.
static __forceinline int RenamableSym(tagSYM *sym)
{
    if (sym->field_c->field_10 != 0)
        return 0;
    if ((sym->kind == 4 || sym->kind == 5 || sym->kind == 3 || sym->kind == 6) &&
        (!(sym->field_9 & 2) || !(sym->field_a & 0x80)))
        return 1;
    return 0;
}

// Whether a tuple of kind 1 or 2 may be renamed: a constant IV or an increment of one.
static __forceinline int Admissible(Tuple *t)
{
    if (NoCodeGenPass)
        return t->kind == 1 || (t->kind == 2 && (t->sym->field_44 & 4));
    return t->kind == 1 || (t->kind == 2 && RenamableSym(t->sym));
}

// @ 0x10089790 open 78% regalloc: the original keeps NoCodeGenPass in esi across the whole function and the source pointers in esi/edi; this build reloads it and merges the redundant kind-2 chains
Tuple *__fastcall LurDeriveReduction(Tuple *t, tagLOOP *loop, Tuple **a, Tuple **b)
{
    Tuple *last = 0;
    if ((t->dst->type.bits & 0x1f000) == 0x5000 && !FPMOperationIsAllowed(FPM_OP_11))
        return 0;
    *a = 0;
    int n = 0;
    for (Tuple *p = t->src; p; p = p->next) {
        if (++n > 2)
            return 0;
    }
    if (!t->src)
        return 0;
    int found = 0;
    for (Tuple *p = t->src; p; p = p->next) {
        Tuple *q = p->prev;
        if (q && q->prev) {
            if (LurStillInLoop(loop, q->prev))
                last = q->prev;
            else {
                *b = q->prev;
                found = 1;
            }
        }
    }
    if (!found || !last)
        return 0;
    if (last->opcode != 0x510 && last->opcode != 0x517)
        return 0;
    Tuple *s = last->src;
    if (!Admissible(s))
        return 0;
    if (!s->prev || s->kind == 4)
        return 0;
    Tuple *q = s->prev->prev;
    *a = q;
    if (!q)
        return 0;
    if (q->opcode != 0x52c && q->opcode != 0x52d)
        return 0;
    Tuple *d = q->dst;
    if (!((1 << d->kind) & 6) || !d->sym->field_18) {
        if (SsaCountRealUses((unsigned)d->field_14 >> 2) != 1)
            return 0;
    }
    int count = 0, flag = 0, idx = 0;
    for (Tuple *p = q->src; p; p = p->next, ++idx) {
        if (t->dst == p->prev) {
            if (q->opcode == 0x52d && idx > 0)
                return 0;
            if (!count)
                count = 1;
        } else if (p->kind == 1 || p->kind == 2) {
            if (p->sym->field_18 ||
                (Admissible(p) && p->prev &&
                 *(tagLOOP **)((char *)Tuple::FindBlock(p->prev->prev) + 0xac) == loop))
                flag = 1;
            if (p->kind == 1 && p->sym->kind != 3)
                return 0;
        } else {
            return 0;
        }
    }
    if (!count || !flag)
        return 0;
    if (!LurReductionOnlyInStride(loop, q, last->dst->sym))
        return 0;
    return last;
}
