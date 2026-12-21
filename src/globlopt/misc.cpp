// Other global-optimisation helpers.  The bodies below are the right shape but
// the compiler's register/block choices still differ from the original.

class TupleType { public: unsigned bits; TupleType() : bits(0) {} TupleType(const TupleType &o) : bits(o.bits) {} };
struct tagSYM;
struct tagFUNC;
struct tagBLOCK;
struct tagLOOP { char pad_0[0x10]; tagBLOCK *block; };
struct tagGOPTLIST;

class Tuple {
public:
    void *vtable;         // 0x0
    Tuple *next;          // 0x4
    int opcode;           // 0x8
    unsigned char kind;   // 0xc
    unsigned char flags;  // 0xd
    char pad_e[2];        // 0xe
    unsigned short type;  // 0x10
    char pad_12[6];       // 0x12
    Tuple *field_18;      // 0x18
    char pad_1c[8];       // 0x1c
    Tuple *field_24;      // 0x24
    char pad_28[8];       // 0x28
    Tuple *src;           // 0x30
    Tuple *dst;           // 0x34
    static Tuple *__fastcall MakeBlock();
    static void __fastcall Free(Tuple *t);
    static Tuple *__fastcall FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *__fastcall FindDstSym(Tuple *t, tagSYM *sym);
};

unsigned char __fastcall GoptIsOnList(tagGOPTLIST *list, Tuple *node);
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item);
extern __declspec(thread) tagGOPTLIST *tls_ddc8;

// @ 0x10160be0 open schedule: the original keeps the node in edx across the call to GoptIsOnList and places the zero-return block in the cold area
unsigned char __fastcall LoptAddDeleteList(Tuple *t)
{
    tagGOPTLIST *list = tls_ddc8;
    if (!GoptIsOnList(list, t)) {
        tls_ddc8 = GoptListPush(list, t);
        return 1;
    }
    return 0;
}

void __fastcall GoptSimpleConstantFoldBlock(tagBLOCK *blk, tagFUNC *fn);
void __fastcall GoptRehashLexicalBlock(tagBLOCK *blk, unsigned char a, unsigned char b);
void __fastcall GoptOptimizeBlock(tagBLOCK *blk, tagFUNC *fn);
extern __declspec(thread) unsigned char tls_de58;
extern __declspec(thread) unsigned char tls_de60;

// @ 0x1015bb20 open schedule: the original pushes both stack arguments early and reserves a stack slot at the prologue
void __fastcall LoptOptimizeLandingPadPhase2(tagLOOP *loop, tagFUNC *fn)
{
    tagBLOCK *blk = loop->block;
    GoptSimpleConstantFoldBlock(blk, fn);
    GoptRehashLexicalBlock(blk, 0, 0);
    tls_de58 = 0;
    tls_de60 = 0;
    GoptOptimizeBlock(blk, fn);
}

Tuple *__fastcall LoptMakeIVorRC(TupleType type, const Tuple *a, const Tuple *b);
void __fastcall LoptReInitRC(Tuple *t, tagLOOP *loop);
extern __declspec(thread) void *tls_ddd4;

// 0x101a6210 ?LoptLftrMakeRC@@YIPAVTuple@@VTupleType@@KPAV1@1PAUtagLOOP@@@Z: old-style const
// mangling; not marked.
Tuple *__fastcall LoptLftrMakeRC(TupleType type, Tuple * const a, Tuple * const b, tagLOOP *loop)
{
    Tuple *r = LoptMakeIVorRC(type, a, b);
    if (r->field_24 != tls_ddd4)
        LoptReInitRC(r, loop);
    return r;
}

unsigned char __fastcall LoptIsLoopLiveOut(Tuple *t);
struct LoopUse {
    LoopUse *next;
    Tuple *tuple;
};
struct LoopRange {
    char field_0[0xc];
    LoopRange *first, *next;
    char field_14[0x10];
    int size, offset;
    char field_2c[0x34];
    LoopUse *uses;
};

// @ 0x101a8560 forced 0,2,11,3,6,9,7,1,13,10,12,8/4,5
int __fastcall LoptHasMoreUses(Tuple *t, Tuple *b)
{
    if (LoptIsLoopLiveOut(t))
        return 1;
    LoopRange *p = (LoopRange *)t->field_24;
    for (LoopRange *q = p->first; q; q = q->next) {
        if (p != q && (p->offset >= q->size + q->offset || q->offset >= p->size + p->offset))
            continue;
        for (LoopUse *use = q->uses; use; use = use->next)
            if (use->tuple != b)
                return 1;
    }
    return 0;
}

struct LengthenedLink { LengthenedLink *next; Tuple *tuple; };
struct LengthenedSym { char pad_0[0x60]; LengthenedLink *defs; };

// A symbol is lengthened when its 0x514 (conversion) definition makes the value wider than its source.
// @ 0x101a9ce0 open 75% other: pass 10 rule C: a search over the symbol's definition list for the 0x514 tuple
unsigned char __fastcall LoptIsLengthened(Tuple *t)
{
    LengthenedSym *sym = (LengthenedSym *)t->field_24;
    for (LengthenedLink *l = sym->defs; l; l = l->next) {
        Tuple *def = l->tuple;
        if (def->opcode == 0x514)
            return (def->dst->type & 0xfff) > (def->src->type & 0xfff);
    }
    return 0;
}

unsigned char __fastcall GoptInstrDominates(Tuple *a, Tuple *b);
Tuple *__fastcall ItfUseOrDefInRange(Tuple *a, Tuple *b, Tuple *c);

// @ 0x1015a080 open layout: the original swaps the two operands in a late block and uses a different block order
unsigned char __fastcall LoptCombineInterf(Tuple *a, Tuple *b, Tuple *c)
{
    Tuple *x = b;
    Tuple *y = c;
    if (GoptInstrDominates(x, y)) {
        Tuple *p = x->next;
        if (p->next == y)
            return 0;
        Tuple *tmp = x; x = y; y = tmp;
    }
    return ItfUseOrDefInRange(y, x, a) != 0;
}
