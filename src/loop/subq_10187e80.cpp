// @ 0x10187e80 open 88% regalloc: first draft from the 2005 source adapted to the 2012 helpers; remaining differences are register choice/order in the prologue and the recycle-list inline (struct size fixed: tagNATURALLOOP is 0x1c)
// LpFindNaturalLoop from loop.obj: builds the natural loop of one back edge (header, latch)
// by walking predecessors from the latch; the worklist cells are recycled through TLS.
struct tagBLOCK; struct tagFUNC;
struct GREDGE { int field_0; GREDGE *next_pred; tagBLOCK *src; };
struct LoopBlock { tagBLOCK *block; LoopBlock *next; int field_8; };
struct tagNATURALLOOP {
    tagNATURALLOOP *outer;          // 0x00
    char field_4[8];
    LoopBlock *blocks;              // 0x0c
    int field_10;                   // 0x10
    tagBLOCK *field_14;             // 0x14
    int field_18;                  // 0x18
};
struct tagBLOCK {
    char field_0[8];
    GREDGE *preds;                  // 0x08
    char field_c[0xa4];
    tagNATURALLOOP *loop;           // 0xb0
    int field_b4;
    int number;                     // 0xb8
};
struct tagBLOCKSTACK { tagBLOCK *block; tagBLOCKSTACK *next; };

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long offset);

static __forceinline tagBLOCKSTACK *&tls_ed58()
{
    return *(tagBLOCKSTACK **)((char *)((void **)__readfsdword(0x2c))[tls_index] + 0xed58);
}

char *getmem(unsigned, unsigned);
void LpInitializeLoop(tagNATURALLOOP *, tagBLOCK *, tagBLOCK *);
void LpInsertBlockInLoop(tagNATURALLOOP *, tagBLOCKSTACK **, tagBLOCK *);
tagBLOCKSTACK *LpGetBlockStackElement();
void LpSortBlockList(tagNATURALLOOP *);
void LpMaintainLoopRelationships(tagFUNC *, tagNATURALLOOP *, tagNATURALLOOP *);

tagNATURALLOOP *__fastcall LpFindNaturalLoop(tagFUNC *f, tagBLOCK *header, tagBLOCK *latch)
{
    tagBLOCKSTACK *stack = 0;
    tagNATURALLOOP *lp = (tagNATURALLOOP *)getmem(3, sizeof(tagNATURALLOOP));
    tagNATURALLOOP *outer = header->loop;

    LpInitializeLoop(lp, header, latch);
    LpInsertBlockInLoop(lp, &stack, latch);
    while (stack != 0) {
        tagBLOCKSTACK *top = stack;
        GREDGE *e;
        tagBLOCK *b = top->block;

        stack = top->next;
        top->next = tls_ed58();
        tls_ed58() = top;
        for (e = b->preds; e != 0; e = e->next_pred) {
            tagBLOCK *p = e->src;
            tagNATURALLOOP *x;

            if (p->number == -1)
                continue;
            for (x = p->loop; x != 0; x = x->outer) {
                if (x == lp)
                    break;
            }
            if (x == 0) {
                LoopBlock *nb = (LoopBlock *)getmem(3, sizeof(LoopBlock));
                nb->field_8 = 0;
                nb->block = p;
                nb->next = lp->blocks;
                lp->blocks = nb;
                p->loop = lp;
                tagBLOCKSTACK *entry = LpGetBlockStackElement();
                entry->block = p;
                entry->next = stack;
                stack = entry;
            }
        }
    }
    LpSortBlockList(lp);
    LpMaintainLoopRelationships(f, outer, lp);
    return lp;
}
