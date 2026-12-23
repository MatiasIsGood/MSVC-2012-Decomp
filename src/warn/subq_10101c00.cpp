// WrnPropagateOneLoop (warn.obj): propagate the reaching address sets of one natural loop.
// No 2005 source of this function; reconstructed from the listing and the neighbours in src/warn/.

struct tagBV;
struct tagBLOCK;
struct tagNATURALLOOP;

struct LoopBlock {
    tagBLOCK *block;                                // 0
    LoopBlock *next;                                // 4
};

struct ARC {
    ARC *nextOut;                                   // 0
    ARC *nextIn;                                    // 4
    tagBLOCK *source;                               // 8
    tagBLOCK *destination;                          // 0xc
    unsigned field_10;                              // 0x10
};

struct tagNATURALLOOP {
    tagNATURALLOOP *parent;                         // 0
    tagNATURALLOOP *inner;                          // 4
    tagNATURALLOOP *next;                           // 8
    LoopBlock *blocks;                             // 0xc
    char field_10[8];
    tagBV *field_18;                               // 0x18
};

struct tagBLOCK {
    tagBLOCK *next;                                // 0
    tagBLOCK *prev;                                // 4
    ARC *incoming;                                 // 8
    ARC *outgoing;                                 // 0xc
    char field_10[8];
    unsigned flags;                                // 0x18
    char field_1c[0x10];
    tagBV *field_2c;                               // 0x2c
    char field_30[8];
    tagBV *field_38;                               // 0x38
    tagBV *field_3c;                               // 0x3c
    char field_40[0x70];
    tagNATURALLOOP *loop;                          // 0xb0
};

struct tagBV {
    char field_0[4];
    unsigned char pool;                            // 4
};

enum tagMEMPOOL;
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall SbvFreeList(tagBV *);
void __fastcall SbvFree(tagBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
void __fastcall SbvCopy(tagBV *, tagBV *);
void __fastcall SbvAnd(tagBV *, tagBV *);
unsigned char __fastcall SbvCmp(tagBV *, tagBV *);
tagBV *__fastcall SbvCreateFrom(tagBV *);
int __fastcall WrnGetLoopMayNotIter(tagNATURALLOOP *);

// @ 0x10101c00 open 83% frame: the child-loop recursion, the per-block bit-vector setup and the reaching fixpoint (SbvOr/SbvCmp/SbvCopy, SbvAnd on the non-loop predecessor path) are in place; the original has the double-aligned frame (and esp,-8) and keeps loop in ebx / flag in edi, and its final block copies both field_38 and field_3c
void __fastcall WrnPropagateOneLoop(tagNATURALLOOP *loop, int flag)
{
    for (tagNATURALLOOP *inner = loop->inner; inner != 0; inner = inner->next)
        WrnPropagateOneLoop(inner, !WrnGetLoopMayNotIter(inner));
    if (!flag) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)9);
        bv->pool = 9;
        loop->field_18 = bv;
        SbvFreeList(bv);
        return;
    }
    for (LoopBlock *item = loop->blocks; item != 0; item = item->next) {
        tagBLOCK *block = item->block;
        if (block->field_38 != 0)
            continue;
        tagBV *bv = BvAllocPbv((tagMEMPOOL)9);
        bv->pool = 9;
        block->field_38 = bv;
        block->field_3c = SbvCreateFrom(block->field_2c);
    }
    tagBV *set = BvAllocPbv((tagMEMPOOL)9);
    set->pool = 9;
    tagBV *tmp = BvAllocPbv((tagMEMPOOL)9);
    tmp->pool = 9;
    int changed = 0;
    do {
        changed = 0;
        for (LoopBlock *item = loop->blocks; item != 0; item = item->next) {
            tagBLOCK *block = item->block;
            SbvFreeList(set);
            int found = 0;
            for (ARC *arc = block->incoming; arc != 0; arc = arc->nextIn) {
                if (!(arc->field_10 & 1))
                    continue;
                tagBLOCK *src = arc->source;
                tagNATURALLOOP *sl = src->loop;
                if (!sl)
                    continue;
                tagNATURALLOOP *up;
                for (up = sl; up != 0 && up != loop; up = up->parent)
                    ;
                if (!up)
                    continue;
                if (sl == loop) {
                    if (found)
                        break;
                    SbvCopy(set, src->field_3c);
                    found = 1;
                } else if (!(arc->field_10 & 0x200)) {
                    if (sl == block->loop || sl->blocks->block == src) {
                        SbvCopy(set, src->field_3c);
                        SbvOr(set, sl->field_18);
                    } else {
                        SbvAnd(set, src->field_3c);
                    }
                }
            }
            if (!SbvCmp(set, block->field_38)) {
                SbvCopy(block->field_38, set);
                changed = 1;
            }
        }
    } while (changed);
    loop->field_18 = SbvCreateFrom(loop->blocks->block->field_3c);
    SbvFree(set);
    SbvFree(tmp);
}


