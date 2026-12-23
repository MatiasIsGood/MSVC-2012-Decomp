// @ 0x10187e80 open 85%
// The natural loop of a back edge: every block that reaches the latch without passing the header (loop.obj).
struct tagBLOCK;
struct tagFUNC;

struct GREDGE {
    char pad_0[4];
    GREDGE *next_pred;                              // 4
    tagBLOCK *src;                                  // 8
};

struct LoopElem {
    tagBLOCK *block;                                // 0
    LoopElem *next;                                 // 4
    int field_8;                                    // 8
};

struct tagNATURALLOOP {
    tagNATURALLOOP *outer;                          // 0
    tagNATURALLOOP *child;                          // 4
    tagNATURALLOOP *sibling;                         // 8
    LoopElem *blocks;                               // 0xc
};

struct tagBLOCK {
    char pad_0[8];
    GREDGE *preds;                                  // 8
    char pad_c[0xb0 - 0xc];
    tagNATURALLOOP *lploop;                          // 0xb0
    char pad_b4[4];
    int number;                                     // 0xb8
};

extern __declspec(thread) LoopElem *tls_ed58;

char *getmem(unsigned pool, unsigned size);
void __fastcall LpInitializeLoop(tagNATURALLOOP *lp, tagBLOCK *header, tagBLOCK *latch);
void __fastcall LpInsertBlockInLoop(tagNATURALLOOP *lp, LoopElem **stack, tagBLOCK *block);
LoopElem *__fastcall LpGetBlockStackElement();
void __fastcall LpSortBlockList(tagNATURALLOOP *lp);
void __fastcall LpMaintainLoopRelationships(tagFUNC *f, tagNATURALLOOP *outer, tagNATURALLOOP *lp);

tagNATURALLOOP *__fastcall LpFindNaturalLoop(tagFUNC *f, tagBLOCK *header, tagBLOCK *latch)
{
    LoopElem *stack = 0;
    tagNATURALLOOP *lp = (tagNATURALLOOP *)getmem(3, 0x1c);
    tagNATURALLOOP *outer = header->lploop;

    LpInitializeLoop(lp, header, latch);
    LpInsertBlockInLoop(lp, &stack, latch);
    while (stack != 0) {
        LoopElem *top = stack;
        tagBLOCK *b = top->block;

        stack = top->next;
        top->next = tls_ed58;
        tls_ed58 = top;
        for (GREDGE *e = b->preds; e != 0; e = e->next_pred) {
            tagBLOCK *p = e->src;
            tagNATURALLOOP *x;
            if (p->number == -1)
                continue;
            for (x = p->lploop; x != 0; x = x->outer)
                if (x == lp)
                    break;
            if (x == 0) {
                LoopElem *n = (LoopElem *)getmem(3, 0xc);
                n->field_8 = 0;
                n->block = p;
                n->next = lp->blocks;
                lp->blocks = n;
                p->lploop = lp;
                LoopElem *s = LpGetBlockStackElement();
                s->block = p;
                s->next = stack;
                stack = s;
            }
        }
    }
    LpSortBlockList(lp);
    LpMaintainLoopRelationships(f, outer, lp);
    return lp;
}
