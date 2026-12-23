// @ 0x101844c0 open 90% regalloc: frame 0x20 vs the original's 0x1c (one extra local) and the fail-block copies are not folded the same way; block order is profile-split
// LoptRemoveEmptyLoop: delete a loop whose body only steps induction variables toward a
// region-constant bound (globlopt.obj). Adapted from the 2005 source.
struct Tuple;
struct tagSYM;
struct tagBLOCK;
struct tagEDGE;
struct tagGRAPH;

struct tagBLOCK {
    tagBLOCK *next;        // 0
    char field_4[0x18];
    Tuple *first;          // 0x1c
    Tuple *end;            // 0x20
};

struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *head;        // 0x14
    tagBLOCK *tail;        // 0x18
    char field_1c[0xc];
    void *count;           // 0x28
    void *countCmp;        // 0x2c
    void *subsume;         // 0x30
};

struct tagFUNC {
    char field_0[8];
    tagGRAPH *fg;          // 8
};

struct Tuple {
    void *vtable;          // 0
    Tuple *next;           // 4
    unsigned long opcode;  // 8
    unsigned char kind;    // 0xc
    unsigned char flags;   // 0xd
    unsigned char field_e;
    unsigned char condition;
    unsigned type;         // 0x10
    int field_14;
    Tuple *prev;           // 0x18
    void *block;           // 0x1c
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; unsigned char field_24b[4]; };  // 0x24
    tagSYM *reg;           // 0x28
    int field_2c;
    Tuple *src;            // 0x30
    Tuple *dst;            // 0x34
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short field_48;
    unsigned short field_4a;
    int field_4c;
    int field_50;
    int field_54;
    int field_58;
    int field_5c;
    int field_60;
};

struct tagSYM {
    char field_0[0x18];
    void *field_18;        // 0x18
    unsigned key;          // 0x20
    char field_24[0x3c];
    void *uses;            // 0x60
};

struct tagBV { void *head; };

struct TlsState {
    char field_0[0xdd8c];
    tagBV *inductionVariable;  // 0xdd8c
    char field_dd90[0xddfc - 0xdd90];
    Tuple *finalCtl;           // 0xddfc
    char field_de00[0xde50 - 0xde00];
    unsigned char field_de50;  // 0xde50
    char field_de51[0x1073c - 0xde51];
    int profile;               // 0x1073c
};
extern __declspec(thread) TlsState tls_0;
extern Tuple *LoptFinalValueLoopControl;

unsigned char __fastcall LoptIsLoopLiveOut(Tuple *t);
unsigned char __fastcall LoptIsInductionVariable(Tuple *t);
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
Tuple *__fastcall FindNextInstrBB(Tuple *t);
tagEDGE *__fastcall GrFindEdge(Tuple *from, Tuple *to);
void __fastcall GrDeleteEdge(tagGRAPH *graph, tagEDGE *edge);
void *__fastcall GoptListRemove(void *list, Tuple *t);
Tuple *__fastcall GoptGetUse(tagSYM *sym);
Tuple *__fastcall GoptGetDef(tagSYM *sym);
void __fastcall Remove(Tuple *t);
void __fastcall RemoveBranch(Tuple *branch);
void __fastcall PogoTupCondToUncondBranch(Tuple *branch, int);
void __fastcall SduRemoveNoEffectDef(Tuple *t);
int __fastcall CmpLeafs(Tuple *a, Tuple *b);
void __cdecl Free(void *);
unsigned char __fastcall IsSymRef(Tuple *t);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

static __forceinline unsigned char Fail()
{
    if (tls_0.finalCtl) {
        if (((1u << tls_0.finalCtl->src->kind) & 6) && tls_0.finalCtl->src->sym->field_18)
            SduRemoveNoEffectDef(tls_0.finalCtl->src);
        Remove(tls_0.finalCtl);
    }
    return 0;
}

unsigned char __fastcall LoptRemoveEmptyLoop(tagLOOP *loop, tagFUNC *func)
{
    tagBLOCK *head = loop->head;
    tagBLOCK *tail = loop->tail;
    tagBLOCK *b;
    Tuple *t = 0;
    Tuple *src;
    Tuple *br;
    Tuple *n;

    if (!tls_0.inductionVariable->head)
        return 0;
    for (b = head; b != (tagBLOCK *)tail->next; b = (tagBLOCK *)b->next) {
        for (t = b->first->next; t != b->end; t = t->next) {
            if (!(t->flags & 1))
                continue;
            if (t->field_24b[1] != 4 && t->field_24b[1] != 1 && t->field_24b[1] != 2 && t->field_24b[1] != 0x12)
                break;
            if (t->dst && LoptIsLoopLiveOut(t->dst)) {
                if (t->opcode != 0x53d)
                    return Fail();
                if (!LoptFinalValueLoopControl)
                    return Fail();
                if (CmpLeafs(LoptFinalValueLoopControl->dst, t->dst))
                    return Fail();
            }
        }
        if (t != b->end)
            break;
    }
    if (t->opcode != 0x53d)
        return Fail();
    src = t->src;
    if (!IsSymRef(src) || !SbvTestBit(tls_0.inductionVariable, src->sym->key))
        return Fail();
    if (!LoptIsRegionConstant(src->next))
        return Fail();
    br = FindUse(t, &br);
    if (br->kind != 0x11)
        return Fail();
    for (n = t->next; n->field_24b[1] == 4 && !LoptIsLoopLiveOut(n->dst); n = n->next)
        ;
    if (n != br)
        return Fail();
    for (n = br->next; n; n = n->next) {
        if (n->flags & 1)
            return Fail();
        if (n->kind == 0x19)
            break;
    }
    if (b != tail)
        return Fail();

    GrDeleteEdge(func->fg, GrFindEdge((Tuple *)tail, (Tuple *)head));
    tagSYM *sym = src->sym;
    sym->uses = GoptListRemove(sym->uses, t);
    Remove(GoptGetUse(sym));
    Remove(GoptGetDef(sym));
    Remove(t);
    if (tls_0.profile)
        PogoTupCondToUncondBranch(br, 0);
    else
        RemoveBranch(br);
    tls_0.field_de50 = 1;
    for (n = ((tagBLOCK *)tail->next)->first->next; n != ((tagBLOCK *)tail->next)->end; n = n->next)
        if (n->field_24b[1] == 1 && n->dst->sym == sym)
            n->field_24b[1] = 0;
    if (loop->count)
        Free(loop->count);
    loop->count = 0;
    loop->countCmp = 0;
    loop->subsume = 0;
    Tuple *entryTuple = head->first->next;
    *(unsigned short *)((char *)entryTuple->field_2c + 0x47) &= 0xfffb;
    return 1;
}
