// build: ltcg
// globlopt.obj: LoptHoistFinalValues - hoist the final values of a loop's induction
// variable into the landing pad before the loop's count compare is removed.

struct tagFUNC;

struct Tuple {
    void *vtable;        // 0x00
    Tuple *next;         // 0x04
    int opcode;          // 0x08
    unsigned char kind;  // 0x0c
    char field_d[3];     // 0x0d
    unsigned type;       // 0x10
    char field_14[0x11]; // 0x14
    unsigned char mark;  // 0x25
    char field_26[0xa];  // 0x26
    Tuple *src;          // 0x30
    Tuple *dst;          // 0x34
};

struct LoopPad {
    char field_0[0x20];
    Tuple *end;             // 0x20
};
struct tagLOOP {
    char field_0[0x10];
    LoopPad *pad;           // 0x10
    char field_14[0x14];
    unsigned count;         // 0x28
    Tuple *countCmp;        // 0x2c
};
struct GoptList {
    GoptList *next;         // 0x00
    Tuple *data;            // 0x04
};
struct tagSYMBOL {
    char field_0[0x5c];
    GoptList *defs;         // 0x5c
    GoptList *uses;         // 0x60
};

// The global-optimisation state in the thread block.
__declspec(thread) unsigned char tls_0[0xdf38];
#define LOPT(off) (*(unsigned *)(tls_0 + (off)))

struct SBVITER { int field_0[3]; };

unsigned SbvNextEx(unsigned set, SBVITER *it);
tagSYMBOL *SymKeyToSym(unsigned key);
void LoptOptimizeLandingPadPhase1(tagLOOP *, tagFUNC *);
int GoptIsOnList(GoptList *list, Tuple *item);
int LoptIsLoopLiveOut(Tuple *t);
int GoptInstrDominates(Tuple *a, Tuple *b);
void LoptChangeLeafType(Tuple *t, unsigned ty);
Tuple *LoptConvertLoopCount(tagLOOP *, unsigned ty, tagFUNC *);
Tuple *MakeTmpBinary(unsigned opcode, unsigned ty, Tuple *a, Tuple *b, void *insert, Tuple *where);
Tuple *MakeUnary(unsigned opcode, unsigned ty, Tuple *a, Tuple *b, void *insert, Tuple *where);
enum { InsertBefore = 1 };
void LoptPurgeDeleteList();
void LoptAddDeleteList(Tuple *t);
void GoptRemoveDef(tagSYMBOL *s, Tuple *t);
void GoptRemoveUse(tagSYMBOL *s, Tuple *t);

// @ 0x10157220 open 65% regalloc: the two list branches are reconstructed from the 2005 source, so register roles and many helper call shapes differ; the frame is 0x24 here vs 0x2c, and block order follows the profile
void __fastcall LoptHoistFinalValues(tagLOOP *loop, tagFUNC *func)
{
    SBVITER it;
    unsigned k;
    unsigned char changed;

    if (!loop->count)
        return;
    LOPT(0xde54) = (unsigned)loop->pad->end;
    LOPT(0xddc0) = 0;
    LOPT(0xddc4) = 0;
    LOPT(0xddc8) = 0;
    LOPT(0xddcc) = 0;
    LOPT(0xddd0) = (unsigned)-1;
    LOPT(0xddd4) = (unsigned)-1;
    changed = 0;
    for (k = SbvNextEx(LOPT(0xdd8c), &it); k != (unsigned)-1; k = SbvNextEx(0, &it)) {
        tagSYMBOL *s = SymKeyToSym(k);
        GoptList *defs = s->defs;
        GoptList *uses = s->uses;
        Tuple *def;
        Tuple *use;
        Tuple *val;
        Tuple *step;
        Tuple *t;

        if (!defs || defs->next || !uses)
            continue;
        if (!uses->next) {
            use = uses->data;
            def = defs->data;
            if (use->mark != 4 || def->mark != 4 || use->opcode != 0x52c || def->opcode != 0x510)
                continue;
            val = def->dst;
            if (!LoptIsLoopLiveOut(val) || !GoptInstrDominates(def, loop->countCmp))
                continue;
            step = use->src->next;
            LoptChangeLeafType(step, def->type);
            t = MakeTmpBinary(0x52e, def->type, LoptConvertLoopCount(loop, def->type, func), step,
                              (void *)InsertBefore, (Tuple *)LOPT(0xde54));
            t = MakeTmpBinary(use->opcode, def->type, val, t->dst,
                              (void *)InsertBefore, (Tuple *)LOPT(0xde54));
            MakeUnary(def->opcode, def->type, val, t->dst,
                      (void *)InsertBefore, (Tuple *)LOPT(0xde54));
            changed = 1;
            GoptRemoveDef(s, def);
            GoptRemoveUse(s, use);
            LoptAddDeleteList(use);
            LoptAddDeleteList(def);
        } else if (GoptIsOnList(uses, loop->countCmp)) {
            use = uses->data;
            def = defs->data;
            if (use == loop->countCmp)
                use = uses->next->data;
            if (use->mark != 4 || def->mark != 4 || use->opcode != 0x52c || def->opcode != 0x510)
                continue;
            val = def->dst;
            if (!LoptIsLoopLiveOut(val) || !GoptInstrDominates(def, loop->countCmp))
                continue;
            step = use->src->next;
            LoptChangeLeafType(step, def->type);
            t = MakeTmpBinary(0x52e, def->type, LoptConvertLoopCount(loop, def->type, func), step,
                              (void *)InsertBefore, (Tuple *)LOPT(0xde54));
            t = MakeTmpBinary(use->opcode, def->type, val, t->dst,
                              (void *)InsertBefore, (Tuple *)LOPT(0xde54));
            LOPT(0xddfc) = (unsigned)MakeUnary(def->opcode, def->type, val, t->dst,
                                                             (void *)InsertBefore,
                                                             (Tuple *)LOPT(0xde54));
            changed = 1;
        }
    }
    LoptPurgeDeleteList();
    if (changed)
        LoptOptimizeLandingPadPhase1(loop, func);
}

