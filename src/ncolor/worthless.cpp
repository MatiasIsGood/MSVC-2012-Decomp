// build: /O2 /Oy-
// Weight each global register's loads and stores, then spill the
// unprofitable candidates and remove them from block liveness sets.
enum tagMEMPOOL { MP_0 = 0, MP_8 = 8 };
struct tagBV {
    void *head;
    signed char pool;
};
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
void SbvMinus(tagBV *, tagBV *);
void SbvFree(tagBV *);

class Tuple;
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0x14];
    unsigned flags;
    Tuple *first;
    char pad_20[0x28];
    tagBV *in;
    tagBV *out;
    char pad_50[0x6e];
    short depth;
};
struct tagFLOWGRAPH {
    tagBLOCK *head;
};
struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;
    char pad_c[0xd8];
    unsigned flags;
};
struct tagSYM {
    int field_0;
    tagSYM *base;
    unsigned char kind;
    char pad_9[0x17];
    unsigned index;
    char pad_24[8];
    tagBLOCK *first;
    tagBLOCK *last;
    tagSYM *next;
    char pad_38[0xc];
    int benefit;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char pad_e[0x16];
    tagSYM *sym;
    union {
        tagBLOCK *block;
        tagSYM *reg;
    };
    int field_2c;
    Tuple *src;
    Tuple *dst;
};

struct CandidateTable {
    char pad_8[0xca18];
    tagSYM *bucket[1024];
    char pad_da20[0xdd08 - 0xda20];
    int speed;
};
extern __declspec(thread) CandidateTable tls_8;

int CmdLoadCost(tagSYM *);
int CmdStoreCost(tagSYM *);
int NColSpillGlobreg(tagFUNC *, tagSYM *);
void ColRemoveGlobregFromHashTable(tagSYM *, int);

// @ 0x10055f10 open 82% regalloc: current block and weight spill around calls and the hash loop uses another induction register
void NColHandleWorthlessCandidates(tagFUNC *func)
{
    unsigned char hasHandler = 0;
    int weight = 1;
    tagBLOCK *block = 0;
    int bias = 0;
    for (Tuple *t = func->graph->head->first; t; t = t->next) {
        if (!(t->flags & 1)) {
            if (t->kind == 0x19 && t->block) {
                block = t->block;
                bias = 0;
                if (tls_8.speed) {
                    // Saturate the depth multiplier at five nested loops.
                    if (block->depth >= 5)
                        weight = 1 << 5;
                    else
                        weight = 1 << block->depth;
                } else if ((func->flags & 0x4000000) &&
                           ((block->flags & 0x200) || (t->next && t->next->opcode == 0x572))) {
                    hasHandler = 1;
                    bias = -10;
                }
            }
            continue;
        }
        for (Tuple *s = t->src; s; s = s->next) {
            if (s->kind != 1)
                continue;
            tagSYM *reg = s->reg;
            if (!reg || reg->kind != 2)
                continue;
            if (!reg->first)
                reg->first = block;
            reg->last = block;
            if (t->opcode == 0x519)
                reg->benefit += bias - CmdStoreCost(s->sym) * weight;
            else
                reg->benefit += CmdLoadCost(s->sym) * weight;
        }
        for (Tuple *d = t->dst; d; d = d->next) {
            if (d->kind != 1)
                continue;
            tagSYM *reg = d->reg;
            if (!reg || reg->kind != 2)
                continue;
            if (!reg->first)
                reg->first = block;
            reg->last = block;
            if (t->opcode == 0x518)
                reg->benefit += bias - CmdLoadCost(d->sym) * weight;
            else
                reg->benefit += CmdStoreCost(d->sym) * weight;
        }
    }

    // With a handler, discard only negative-benefit candidates spanning
    // distinct blocks. Without one, also consider a zero in a single block.
    tagBV *removed = 0;
    for (int i = 0; i < 1024; ++i) {
        tagSYM *next;
        for (tagSYM *reg = tls_8.bucket[i]; reg; reg = next) {
            next = reg->next;
            if (hasHandler) {
                if (reg->benefit >= 0 || reg->first == reg->last)
                    continue;
            } else {
                if (reg->benefit >= 0 && (reg->benefit || reg->first != reg->last))
                    continue;
            }
            if (reg->base->kind == 0xd || !NColSpillGlobreg(func, reg))
                continue;
            if (!removed) {
                removed = BvAllocPbv(MP_8);
                removed->pool = MP_8;
            }
            SbvSetBit(removed, reg->index);
            ColRemoveGlobregFromHashTable(reg, 0);
        }
    }
    if (removed) {
        for (tagBLOCK *b = func->graph->head; b; b = b->next) {
            SbvMinus(b->in, removed);
            SbvMinus(b->out, removed);
        }
        SbvFree(removed);
    }
}
