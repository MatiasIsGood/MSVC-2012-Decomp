// Transfer spill code, the copies inserted at block boundaries.
#include "accessors.h"

CHECKED_READ(first)

enum tagMEMPOOL { MP_DEFAULT = 0 };
struct tagFUNC;
struct tagBLOCK;
struct tagNCOLTUPRGN;
struct tagSYM;
struct BlockRef { int field_0; tagBLOCK *block; };
enum { KIND_REG = 1, KIND_LABEL = 0x1a, TUPLE_IS_INSTR = 1 };
class Tuple {
public:
    int field_0;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char pad_e[0xa];
    Tuple *prev;
    char pad_1c[8];
    tagSYM *sym;
    union { tagSYM *reg; BlockRef *blockRef; };
    int field_2c;
    Tuple *src, *dst;
    static void UnlinkList(Tuple *, Tuple *);
    static void Unlink(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void InsertBefore(Tuple *, Tuple *);
};
struct tagARC {
    tagARC *next, *nextPred;
    int field_8;
    tagBLOCK *target;
};
struct tagBLOCK {
    char pad_0[8];
    tagARC *pred, *succ;
    char pad_10[0xc];
    Tuple *first;
    char pad_20[0x98];
    int number;
};
struct BlockData {
    char pad_0[0x24];
    unsigned firstPosition;
    char pad_28[0xc];
};
struct tagSYM {
    char pad_0[8];
    unsigned char kind;
};
struct tagNCOLTRANSFERSPILL {
    tagNCOLTRANSFERSPILL *next;
    unsigned block;
    Tuple *first, *last;
};
struct Transfer {
    Transfer *next;
    tagSYM *reg;
    int field_8;
    unsigned position;
};
struct State {
    char pad_0[0xf648];
    BlockData *data;
    int field_f64c;
    unsigned *blocks;
    Tuple **tuples;
    char pad_f658[8];
    Transfer *transfers;
};
extern __declspec(thread) State tls_0;
char *getmem(unsigned, unsigned);

// Detach the run through its last physical-register definition, leaving later instructions in place.
// @ 0x102214b0 open 92% regalloc: the first tuple spills from ecx instead of staying in ebx across UnlinkList and getmem
tagNCOLTRANSFERSPILL *NColBuildTransferSpillCodeList()
{
    tagNCOLTRANSFERSPILL *list = 0;
    for (Transfer *p = tls_0.transfers; p; p = p->next) {
        unsigned pos = p->position;
        Tuple *boundary = tls_0.tuples[pos];
        if (!((1u << boundary->kind) & 0xa0000))
            continue;
        unsigned block = tls_0.blocks[pos];
        Tuple *first = boundary->next;
        if (!(first->flags & TUPLE_IS_INSTR))
            continue;
        Tuple *last = first->next;
        while (last->flags & TUPLE_IS_INSTR)
            last = last->next;
        for (last = last->prev; last != boundary; last = last->prev) {
            if (last->dst && last->dst->kind == KIND_REG && last->dst->sym->kind == 1)
                break;
        }
        if (last != boundary) {
            Tuple::UnlinkList(first, last);
            tagNCOLTRANSFERSPILL *item = (tagNCOLTRANSFERSPILL *)getmem(8, sizeof(tagNCOLTRANSFERSPILL));
            item->block = block;
            item->first = first;
            item->last = last;
            item->next = list;
            list = item;
        }
    }
    return list;
}

tagNCOLTRANSFERSPILL *NColGetTransferSpillCode(tagNCOLTRANSFERSPILL *, unsigned);
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);
unsigned char NColMdRequiresSingleSuccAirlock(tagSYM *, tagBLOCK *);
tagBLOCK *FgInsertAirlockBlock(tagFUNC *, tagARC *, tagBLOCK *, tagBLOCK *);

// Move the original sequence down the first edge needing it, copying it for further edges.
// @ 0x10220fd0 open 96% frame: the compiler reserves 0x28 rather than 0x2c bytes and keeps the transfer pointer in edi instead of esi
void NColAdjustTransferSpills(tagFUNC *func)
{
    tagNCOLTRANSFERSPILL *list = NColBuildTransferSpillCodeList();
    for (Transfer *p = tls_0.transfers; p; p = p->next) {
        unsigned pos = p->position;
        Tuple *boundary = tls_0.tuples[pos];
        if (!((1u << boundary->kind) & 0xa0000))
            continue;
        tagSYM *reg = p->reg;
        tagNCOLTRANSFERSPILL *spill = NColGetTransferSpillCode(list, tls_0.blocks[pos]);
        Tuple *first = Read_first(spill);
        Tuple *last = spill->last;
        while (!last->dst || last->dst->kind != KIND_REG || last->dst->reg != reg)
            last = last->prev;
        Tuple *prev = last->prev;
        while (prev && !(prev->dst && prev->dst->kind == KIND_REG && prev->dst->sym->kind == 1))
            prev = prev->prev;
        if (prev)
            first = prev->next;
        if (first == Read_first(spill))
            spill->first = last->next;
        if (last == spill->last)
            spill->last = first->prev;

        int moved = 0;
        Tuple *end = boundary->next;
        while (end->flags & TUPLE_IS_INSTR)
            end = end->next;
        tagBLOCK *from = end->blockRef->block;
        for (tagARC *arc = from->succ; arc; arc = arc->next) {
            tagBLOCK *to = arc->target;
            int number = to->number;
            if (number < 0)
                number = to->succ->target->number;
            if (number > 0) {
                unsigned start = tls_0.data[number].firstPosition;
                if (NColFindFirstOverlappingAvailRegion(reg, start, start))
                    continue;
            }
            if ((!from->succ || from->succ->next || NColMdRequiresSingleSuccAirlock(reg, from)) &&
                (!to->pred || to->pred->nextPred))
                to = FgInsertAirlockBlock(func, arc, from, to);
            Tuple *where = Read_first(to)->next;
            if (where->kind == KIND_LABEL)
                where = where->next;
            if (moved) {
                for (Tuple *t = first; ; t = t->next) {
                    Tuple::InsertBefore(where, Tuple::Copy(t, MP_DEFAULT));
                    if (t == last)
                        break;
                }
            } else {
                Tuple *next;
                for (Tuple *t = first; ; t = next) {
                    next = t->next;
                    Tuple::Unlink(t);
                    Tuple::InsertBefore(where, t);
                    if (t == last)
                        break;
                }
                moved = 1;
            }
        }
    }
}
