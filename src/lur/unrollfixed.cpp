// Unroll a do loop by a fixed amount (lur.obj): the body is copied `amount - 1` times before the loop's test,
// the induction variables of each copy are renamed, and the variables are advanced once at the bottom.
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
// The shared Tuple layout declares Copy's pool as int; its public type is tagMEMPOOL.
#define Copy(tupleArg, poolArg) Copy(tupleArg, tagMEMPOOL pool)
#include "tuple.h"
#undef Copy
#include "lur.h"
#include "sym.h"

struct IntConstant {
    char pad_0[0x28];
    __int64 value;
};

// The loop unroller's record of the loop (tagLUR), as far as this function reads it.
struct LurIvInfo {
    char pad_0[0x44];
    IntConstant *stride;                             // 0x44
    Tuple *iv;                                       // 0x48
};

// A secondary induction variable.
struct tagSEC {
    Tuple *iv;                                       // 0x0
    IntConstant *stride;                             // 0x4
    char pad_8[0xc];
    tagSEC *next;                                    // 0x14
};

#pragma pack(push, 1)
struct LabelSymbol {
    char pad_0[0x37];
    Tuple *target;                                   // 0x37
};
#pragma pack(pop)

extern __declspec(thread) int tls_1073c;             // profile mode
extern __declspec(thread) int tls_efa8;              // rename induction variables
extern __declspec(thread) int tls_efb0;

Tuple *__fastcall LurDeriveExitLabel(tagLOOP *loop);
void __fastcall PogoLurUnrollFixed(tagLOOP *loop, int count, Tuple *unused);
void __fastcall LurRemoveIvStride(tagLOOP *loop);
void __fastcall LurRenameResetReductionRenaming();
void __fastcall LoptScratchClear();
Tuple *__fastcall LurPeelBody(tagLOOP *loop, Tuple *last, Tuple **copyEnd, Tuple *unused, int unused2);
void __fastcall LurTieDupToOriginal(Tuple *dup, Tuple *orig);
int __fastcall LurMultipleExits(tagLOOP *loop);
int __fastcall LurEarlyExit(tagLOOP *loop, Tuple *t);
void __fastcall LurGenFinalValueCode(tagLOOP *loop, Tuple *branch, Tuple *exitLabel, Tuple *iv, int copies);
void __fastcall LurRenameIvs(tagLOOP *loop, Tuple *copy, int number);
Tuple *__fastcall LurRenameReductions(tagLOOP *loop, Tuple *copy, int unused);
void __fastcall LurModifyInterf(tagLOOP *loop, Tuple *copy, Tuple *baseline);
void __fastcall LurRemoveExtraPrefetches(tagLOOP *loop, Tuple *copy, int number, int unused);
int __fastcall LurCanRenameSecondaryIV(tagSEC *sec);
void __fastcall LurFinalReductionCode(tagLOOP *loop, Tuple *t);
void __fastcall LurInitialReductionCode(tagLOOP *loop);

static __forceinline void setSourceLine(Tuple *t, unsigned line)
{
    __assume(line <= 0xffff);
    t->line = (unsigned short)line;
}

// Append `iv = iv + amount` after `after`; returns the store.
static __forceinline Tuple *advanceIv(Tuple *iv, __int64 count, IntConstant *stride, Tuple *after)
{
    Tuple *step = Tuple::MakeTmpBinary(0x52c, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                       Tuple::MakeIntConst(iv->type, count * stride->value), Tuple::InsertAfter, after);
    setSourceLine(step, after->line);
    Tuple *value = step->dst;
    Tuple *store = Tuple::MakeUnary(0x510, value->type, Tuple::Copy(iv, MEMPOOL_DEFAULT), value,
                                    Tuple::InsertAfter, step);
    setSourceLine(store, step->line);
    return store;
}

// The last two arguments of LurPeelBody and the last one of LurRenameReductions and LurRemoveExtraPrefetches are
// not read by those functions (the original pushes whatever is in ecx there), so what is passed here is a guess.
// @ 0x10173b60 open 89% regalloc: c2 keeps the loop counter in a register and spills the thread pointer (frame 0x3c, not 0x40); the profile's cold blocks and block order are not reproduced
void __fastcall LurUnrollDoFixedAmount(tagLOOP *loop, int amount, int reductions)
{
    Tuple *exitLabel = LurDeriveExitLabel(loop);
    if (tls_1073c == 2)
        PogoLurUnrollFixed(loop, amount, 0);
    if (tls_efa8)
        LurRemoveIvStride(loop);

    // The loop's last two tuples (its test and branch) are taken off the end and put back after the copies.
    Tuple *branch = loop->latch->field_20->prev;
    Tuple *end = branch->next;
    Tuple *test = branch->prev;
    Tuple *originalEnd = loop->latch->field_20->prev->prev->prev;
    Tuple *tail = originalEnd;

    if (reductions)
        LurRenameResetReductionRenaming();

    for (int i = 0; i < amount - 1; ++i) {
        LoptScratchClear();
        Tuple *copyEnd;
        Tuple *copy = LurPeelBody(loop, originalEnd, &copyEnd, originalEnd, i);
        if (tls_efa8) {
            LurTieDupToOriginal(Tuple::FindNextInstr(copy), Tuple::FindNextInstr(loop->header->field_1c));
            if (tls_efb0) {
                Tuple *iv = ((LurIvInfo *)loop->lur)->iv;
                if (LurMultipleExits(loop)) {
                    for (Tuple *t = copy; t; t = t->next)
                        if (t->kind == 0x11 && LurEarlyExit(loop, t))
                            LurGenFinalValueCode(loop, t, exitLabel, iv, i + 1);
                }
            }
            LurRenameIvs(loop, copy, i + 1);
            if (reductions)
                LurRenameReductions(loop, copy, i);
            else
                LurModifyInterf(loop, copy, 0);
            LurRemoveExtraPrefetches(loop, copy, i + 1, i);
        }
        tail->next = copy;
        copy->prev = tail;
        tail = copyEnd;
        end->prev = tail;
        tail->next = end;
    }

    if (tls_efa8) {
        LurIvInfo *info = (LurIvInfo *)loop->lur;
        Tuple *iv = info->iv;
        __int64 count = amount;
        tail = advanceIv(iv, count, info->stride, tail);
        for (tagSEC *sec = (tagSEC *)loop->field_44; sec; sec = sec->next) {
            if (LurCanRenameSecondaryIV(sec))
                tail = advanceIv(sec->iv, count, sec->stride, tail);
        }
    }

    Tuple::InsertBefore(end, branch);
    Tuple::InsertBefore(branch, test);
    if (reductions) {
        LurFinalReductionCode(loop, branch);
        LurInitialReductionCode(loop);
    }
    if (tls_efa8 && LurMultipleExits(loop))
        Tuple::MakeBranch(0x547, 0, exitLabel, 0, 0, Tuple::InsertAfter, branch);

    // Give the original body its final-value code on the early exits, as if it were the whole list.
    Tuple *saved = originalEnd->next;
    originalEnd->next = 0;
    LurRenameIvs(loop, loop->header->field_1c, 0);
    for (Tuple *t = loop->header->field_1c; t; t = t->next)
        if (t->kind == 0x11 && ((LabelSymbol *)t->src->sym)->target == exitLabel)
            LurGenFinalValueCode(loop, t, exitLabel, ((LurIvInfo *)loop->lur)->iv, 0);
    originalEnd->next = saved;

    if (tls_1073c == 2)
        PogoLurUnrollFixed(loop, 0, 0);
}
