// Global data-flow: walk the blocks and update the available-expression sets.
struct tagSBV {
    char pad_0[0xc];
    tagSBV *next;                               // +0xc
};
struct tagBV {
    tagSBV *head;
    signed char pool;                           // +4
};
struct SbvFreePools {
    tagSBV *first[47];
    tagSBV *last[47];
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                // +4
    char pad_8[5];
    unsigned char flags;                        // +0xd, 1: an instruction
};

struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0x18];
    Tuple *first;                               // +0x1c
    Tuple *end;                                 // +0x20
    char pad_24[0x20];
    tagBV *gen;                                 // +0x44
    tagBV *kill;                                // +0x48
    tagBV *field_4c;                            // +0x4c
};

void GdfUpdateGenKillForAvail(Tuple *t);
void GdfCalcAvail(tagBLOCK *first, tagBLOCK *last);

extern __declspec(thread) SbvFreePools tls_450;
// The sets of the block at hand; GdfUpdateGenKillForAvail works on them. They are members of one variable:
// as three variables c2 would pass the first set on to SbvFreeList without reading it back.
struct AvailSets {
    tagBV *gen;
    tagBV *kill;
    tagBV *field_8;
};
extern __declspec(thread) AvailSets tls_dd64;

static __forceinline void SetCurrentSets(tagBV *gen, tagBV *kill, tagBV *field_4c)
{
    tls_dd64.gen = gen;
    tls_dd64.kill = kill;
    tls_dd64.field_8 = field_4c;
}

// The bit vector library's own function, inlined here (src/bitvect/storage.cpp).
static __forceinline void SbvFreeList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if (tls_450.first[pool])
            tls_450.last[pool]->next = bv->head;
        else
            tls_450.first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                tls_450.last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

static __forceinline void GdfZeroGenKillForAvail()
{
    SbvFreeList(tls_dd64.gen);
    SbvFreeList(tls_dd64.kill);
    SbvFreeList(tls_dd64.field_8);
}

static __forceinline void GdfCalcGenKillForAvail(tagBLOCK *block)
{
    SetCurrentSets(block->gen, block->kill, block->field_4c);
    GdfZeroGenKillForAvail();
    for (Tuple *t = block->first->next; t != block->end; t = t->next) {
        if (t->flags & 1)
            GdfUpdateGenKillForAvail(t);
    }
    SetCurrentSets(0, 0, 0);
}

// @ 0x10057fc0 forced 0,1,2,6,10,11,12,16,17,18,13,14,15,19,20,21,23,41,22~,24,25,7,8,31,32,34,40,33~,35,9,3,4,26,27,28,29,30,5,39,36,37,38; reg t513 edx; reg t509 edx; counts entry=1000 fill; speed off; frame align pad
void GdfAvailableExpressions(tagBLOCK *first, tagBLOCK *last)
{
    tagBLOCK *end = last->next;
    for (tagBLOCK *block = first; block != end; block = block->next)
        GdfCalcGenKillForAvail(block);
    GdfCalcAvail(first, last);
}
