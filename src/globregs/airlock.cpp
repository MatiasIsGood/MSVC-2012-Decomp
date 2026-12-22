// build: ltcg
// Merge entering register sets at a join, inserting an airlock on critical edges.
#include "tuple.h"

enum tagMEMPOOL { MP_9 = 9 };
struct tagBV {
    void *head;
    unsigned char pool;
};
struct RegInfo {
    unsigned long index;
};
struct tagSYM {
    unsigned type;
    tagSYM *source;
    char pad_8[0x18];
    unsigned long number;
    char pad_24[0x14];
    RegInfo *info;
};
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *from;
    tagBLOCK *to;
};
struct tagBLOCK {
    tagBLOCK *prev;
    tagBLOCK *next;
    tagARC *incoming;
    tagARC *outgoing;
    char pad_10[8];
    unsigned flags;
    Tuple *first;
    Tuple *end;
    char pad_24[0x1c];
    tagBV *field_40;
    tagBV *field_44;
    tagBV *liveIn;
    tagBV *liveOut;
    tagBV *field_50;
    tagBV *field_54;
    char pad_58[0x54];
    unsigned field_ac;
    char pad_b0[0xe];
    unsigned short field_be;
};

extern __declspec(thread) tagSYM **tls_df9c;
extern __declspec(thread) tagSYM tls_df34;

tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall BvFreePbv(tagBV *);
void __fastcall SbvFreeList(tagBV *);
void __fastcall SbvFree(tagBV *);
void __fastcall SbvCopy(tagBV *, tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);
void __fastcall SbvSetBit(tagBV *, unsigned long);
unsigned long __fastcall SbvNext(tagBV *);
void __fastcall SbvAnd(tagBV *, tagBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
tagBV *__fastcall SbvCreateFrom(tagBV *);
unsigned char __fastcall SbvCmp(tagBV *, tagBV *);
tagBLOCK *__fastcall FgInsertAirlockBlock(tagFUNC *, tagARC *, tagBLOCK *, tagBLOCK *);
Tuple *__fastcall FgIsTransferTarget(Tuple *, Tuple *);
tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall FgMakeLabelInBlock(tagSYMBOL *, tagBLOCK *);
void __fastcall FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
Tuple *__fastcall GetEnterInsertPoint(tagBLOCK *, tagSYM *, tagFUNC *);
Tuple *__fastcall CmdInsertEnter(tagSYM *, tagSYM *, Tuple *);
tagSYM *__fastcall ColGetGlobreg(unsigned long);

static __forceinline tagBV *NewSet()
{
    tagBV *set = BvAllocPbv(MP_9);
    set->pool = 9;
    return set;
}

static __forceinline unsigned BranchKind(Tuple *t)
{
    return (1u << (t->kind & 31)) & 0xa0000;
}

static __forceinline Tuple *FirstLabel(tagBLOCK *block)
{
    Tuple *t = block->first->next;
    while (t->kind == 0x1b)
        t = t->next;
    return t;
}

// @ 0x100cdf60 open 91% frame: 0x24 vs 0x28 locals, inline global-register path and transfer target reload
void __fastcall GrgAirlockEnterloads(tagFUNC *func, tagBLOCK *block, int useGlobregs)
{
    Tuple *transfer = 0;
    tagARC *arc = block->incoming;
    if (!arc || !arc->nextIn)
        return;
    tagBLOCK *airlock = 0;
    tagBV *needed = NewSet();

    tagARC *next;
    for (; arc; arc = next) {
        next = arc->nextIn;
        SbvCopy(needed, block->liveIn);
        SbvMinus(needed, arc->from->liveOut);
        if (!needed->head)
            continue;
        tagBLOCK *where = arc->from;
        if (where->outgoing->nextOut || (where->flags & 0x1000000)) {
            if (airlock) {
                // Redirect to the last airlock only if its enter operations cover this set exactly.
                tagBV *entries = NewSet();
                for (Tuple *t = airlock->first; t != airlock->end; t = t->next) {
                    if (t->opcode == 0x518) {
                        unsigned long bit = useGlobregs ? t->dst->reg->number : t->dst->sym->info->index;
                        SbvSetBit(entries, bit);
                    }
                }
                unsigned char same = SbvCmp(needed, entries);
                SbvFree(entries);
                if (same) {
                    Tuple *target = FirstLabel(block);
                    for (Tuple *p = where->end->prev; p; p = p->prev) {
                        if (!BranchKind(p)) {
                            if (p->kind != 0x1b)
                                break;
                        } else {
                            transfer = FgIsTransferTarget(p, target);
                            if (transfer)
                                break;
                        }
                    }
                    Tuple *label = FirstLabel(airlock);
                    if (label->kind != KIND_LABEL)
                        label = FgMakeLabelInBlock(newlabel(), airlock);
                    Tuple::ReplaceBranchTarget(transfer, label, 1);
                    FgChangeSink(arc, airlock, func);
                    continue;
                }
            }

            airlock = FgInsertAirlockBlock(func, arc, where, block);
            airlock->liveIn = SbvCreateFrom(block->liveIn);
            SbvAnd(airlock->liveIn, where->liveOut);
            airlock->liveOut = SbvCreateFrom(airlock->liveIn);
            airlock->field_be = block->field_be;
            airlock->flags |= 0x200;
            airlock->field_ac = block->field_ac;
            if (useGlobregs) {
                airlock->field_50 = SbvCreateFrom(airlock->liveIn);
                airlock->field_40 = SbvCreateFrom(block->field_40);
                SbvAnd(airlock->field_40, where->field_44);
                airlock->field_44 = SbvCreateFrom(airlock->field_40);
                airlock->field_54 = NewSet();
                SbvCopy(airlock->field_54, airlock->field_40);
            }
            where = airlock;
        }

        for (unsigned long bit = SbvNext(needed); bit != ~0ul; bit = SbvNext(0)) {
            Tuple *enter;
            if (!useGlobregs) {
                Tuple *point = GetEnterInsertPoint(where, tls_df9c[bit], func);
                enter = CmdInsertEnter(tls_df9c[bit], &tls_df34, point);
            } else {
                tagSYM *reg = ColGetGlobreg(bit);
                Tuple *point = GetEnterInsertPoint(where, reg->source, func);
                enter = CmdInsertEnter(reg->source, reg, point);
            }
            enter->dst->operandFlags |= 0x20000;
        }
        SbvOr(where->liveOut, needed);
        if (useGlobregs)
            SbvOr(where->field_50, needed);
    }
    SbvFreeList(needed);
    BvFreePbv(needed);
}
