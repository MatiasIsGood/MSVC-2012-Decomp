// Loop hoisting and block-splitting helpers.
struct tagBV;
struct tagFUNC;
struct tagBLOCK;
struct tagLOOP;
enum tagMEMPOOL { Permanent };
struct RegInfo { unsigned long bit; };
struct tagSYM {
    char pad[0x14];
    tagSYM *field_14;                    // 0x14
    char pad_18[8];
    unsigned long bit;                   // 0x20
    char pad_24[0x14];
    RegInfo *reg;                        // 0x38
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char pad_e[0x16];
    tagSYM *sym, *reg;                   // 0x24, 0x28
    int field_2c;                        // 0x2c
    Tuple *src, *dst;
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void InsertBefore(Tuple *, Tuple *);
};
struct tagARC {
    tagARC *nextSucc, *nextPred;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    char pad[8];
    tagARC *pred, *succ;
    char pad_10[0xc];
    Tuple *first, *last;
    char pad_24[0x1c];
    tagBV *bv40, *bv44, *bv48, *bv4c;
    char pad_50[0x5c];
    tagLOOP *loop;                       // 0xac
    char pad_b0[0xe];
    unsigned short field_be;             // 0xbe
};
struct LoopExit {
    tagBLOCK *block;
    LoopExit *next;
};
struct tagLOOP {
    char pad[8];
    tagLOOP *parent;
    char pad_c[0x18];
    LoopExit *exits;                     // 0x24
    char pad_28[0x10];
    tagBV *bv38;
};
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
tagBV *SbvCreateFrom(tagBV *);
tagBLOCK *FgInsertAirlockBlock(tagFUNC *, tagARC *, tagBLOCK *, tagBLOCK *);

static __forceinline bool HasCopy(tagBLOCK *block, tagSYM *sym, tagSYM *reg)
{
    for (Tuple *q = block->first; q != block->last; q = q->next) {
        if (!(q->flags & 1))
            continue;
        for (Tuple *src = q->src; src; src = src->next)
            if (src->kind == 2 && src->sym == sym)
                return false;
        if (q->opcode == 0x519 && q->dst->sym == sym && q->src->reg == reg)
            return true;
    }
    return false;
}

// @ 0x101b9090 forced 0,1,2,3,4,5,6,7,8,9,10,12,13,14,15,16,17,18,19,11,20,21,22,23,24,25,26,27,28,29,30,31,35,32,33,34,36,37,38,39,40,41,42,43; copyprop L11#5 off; copyprop L12#2 off; reg _src edx
int __fastcall HoistOutOfLoop(tagLOOP *loop, Tuple *t, tagSYM *sym, tagFUNC *func)
{
    tagSYM *reg = t->src->reg;
    if (loop->parent) {
        unsigned long bit = sym->reg->bit;
        for (tagLOOP *parent = loop->parent; parent; parent = parent->parent) {
            if (SbvTestBit(parent->bv38, bit))
                break;
            loop = parent;
        }
    }
    LoopExit *exits = loop->exits;
    for (LoopExit *p = exits; p; p = p->next)
        if (!SbvTestBit(p->block->bv4c, reg->bit))
            return 0;

    for (LoopExit *p = exits; p; p = p->next) {
        tagBLOCK *from = p->block;
        tagARC *next;
        for (tagARC *arc = from->succ; arc; arc = next) {
            tagBLOCK *to = arc->to;
            next = arc->nextSucc;
            if (to->loop == loop)
                continue;
            if (to->pred->nextPred) {
                tagBLOCK *airlock = FgInsertAirlockBlock(func, arc, from, to);
                airlock->bv40 = SbvCreateFrom(to->bv40);
                airlock->bv44 = SbvCreateFrom(to->bv40);
                airlock->field_be = to->field_be;
                airlock->loop = to->loop;
                to = airlock;
            }

            if (HasCopy(to, sym, reg))
                continue;
            Tuple *first = to->first;
            while (!(first->flags & 1) && first->kind != 0x18 && first != to->last)
                first = first->next;
            Tuple::InsertBefore(first, Tuple::Copy(t, Permanent));
            SbvSetBit(to->bv40, reg->field_14->bit);
        }
    }
    return 1;
}

// @ 0x101baab0 open other: recomputes live ranges from def/use chains with conditional branches on symbol types; source shape not yet found
void __fastcall NewLiveRanges(tagSYM *sym)
{
    (void)sym;
}

// @ 0x101b6cd0 open other: single-block splitting with recursive descent through instruction lists; source shape not yet found
int __fastcall BlockSplitsOne(tagSYM *sym, tagBLOCK *block, tagBV *bv, int a, tagBV *b)
{
    (void)sym; (void)block; (void)bv; (void)a; (void)b; return 0;
}
