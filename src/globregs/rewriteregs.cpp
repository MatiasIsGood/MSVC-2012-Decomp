// build: /O2 /Oy-
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union {
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
unsigned long SbvNext(tagBV *);

struct tagSYM;
enum { KIND_REG = 1, KIND_PAS = 11, TUPLE_IS_INSTR = 1 };
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[10];
    // Instructions carry a backward link here. On candidate operands
    // this slot instead selects an entry in the globregs array.
    union {
        Tuple *prev;
        unsigned long candidate;
    };
    unsigned operandFlags;
    unsigned short line, field_22;
    union { tagSYM *sym; unsigned pas; };
    union { tagSYM *reg; unsigned indirectPas; };
    int field_2c;
    Tuple *src, *dst;
};

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[20];
    unsigned flags;
    Tuple *marker, *end;
    char field_24[12];
    tagBV *field_30, *field_34;
    tagBV *savedIn, *savedOut;
    tagBV *candidateIn, *candidateOut;
    tagBV *liveIn, *liveOut;
};
struct tagFLOWGRAPH { tagBLOCK *first; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
    char field_c[60];
    int lineBase;
};

struct tagPAS { tagPAS *next; tagSYM *sym; };
tagPAS *ItfGetPas(unsigned);
struct tagGRINFO {
    unsigned long id;
    tagBV *aliases;
    int useCount, field_c;
    Tuple *firstUse;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind, flags, flags_a, field_b;
    tagSYM *equiv, *nextEquiv;
    char field_14[12];
    unsigned long number;
    long size, offset;
    tagBLOCK *firstBlock, *lastBlock;
    int field_34;
    union { tagGRINFO *regInfo; tagPAS *members; };
    tagSYM *parent;
    char field_40[8];
    int position;
};

struct ThreadState {
    char field_0[0x448];
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};

struct ThreadBlock {
    char field_0[8];
    ThreadState state;
    char field_684[0xdcb0 - 8 - sizeof(ThreadState)];
    int absoluteLine;
    char field_dcb4[8];
    int line;
    char field_dcc0[0xdf34 - 0xdcc0];
    tagSYM noreg;
    char field_df80[0xdf9c - 0xdf34 - sizeof(tagSYM)];
    tagSYM **candidates;
};
extern __declspec(thread) ThreadBlock tls_0;

static __forceinline void setLine(tagFUNC *func, Tuple *instr)
{
    tls_0.line = instr->line;
    if (instr->line)
        tls_0.absoluteLine = instr->line + func->lineBase;
}

void SbvOr(tagBV *, tagBV *);
Tuple *CmdInsertExit(tagSYM *, tagSYM *, Tuple *);

static __forceinline ThreadState *getState()
{
    // The embedded context cannot be null. Stating this keeps the pool
    // accesses relative to the context at TLS + 8.
    ThreadState *s = &tls_0.state;
    __assume(s != 0);
    return s;
}

// Give the nodes of the set back to the first and last node of its pool.
static __forceinline void freeNodes(tagBV *set)
{
    if (set->head) {
        int pool = set->pool;
        if (getState()->first[pool])
            getState()->last[pool]->next = set->head;
        else
            getState()->first[pool] = set->head;
        for (tagSBV *p = set->head; p; p = p->next) {
            if (!p->next) {
                getState()->last[pool] = p;
                break;
            }
        }
        set->head = 0;
    }
}

static __forceinline void release(tagBV *set)
{
    if (!set)
        return;
    freeNodes(set);
    int pool = set->pool;
    set->nextFree = getState()->vectors[pool];
    getState()->vectors[pool] = set;
}

static __forceinline void clearBit(tagBV *set, unsigned long bit)
{
    unsigned long base = bit & ~63UL;
    for (tagSBV *p = set->head; p; p = p->next) {
        if (p->firstBit >= base) {
            if (p->firstBit == base) {
                p->bits &= BIT_clear_masks[bit & 63];
                if (!p->bits)
                    SbvFreeNode(set, p);
            }
            break;
        }
    }
}

static __forceinline tagSBV *findOrAdd(tagBV *set, unsigned long base)
{
    tagSBV **link = &set->head;
    tagSBV *p = *link;
    while (p) {
        if (p->firstBit >= base) {
            if (p->firstBit == base)
                return p;
            break;
        }
        link = &p->next;
        p = *link;
    }
    p = SbvAlloc(set);
    p->firstBit = base;
    p->next = *link;
    *link = p;
    return p;
}

static __forceinline void setBit(tagBV *set, unsigned long bit)
{
    tagSBV *p = findOrAdd(set, bit & ~63UL);
    p->bits |= BIT_masks[bit & 63];
}

static __forceinline void noteBlock(tagSYM *reg, tagBLOCK *block)
{
    if (!reg->firstBlock)
        reg->firstBlock = block;
    reg->lastBlock = block;
}

static __forceinline void restoreSet(tagBV *live, tagBV *candidates, tagBLOCK *block, tagSYM **globregs)
{
    for (unsigned long i = SbvNext(candidates); i != ~0UL; i = SbvNext(0)) {
        tagSYM *reg = globregs[i];
        noteBlock(reg, block);
        setBit(live, reg->number);
    }
}

static __forceinline void readAliases(tagBV *set, unsigned index)
{
    tagPAS *p = ItfGetPas(index);
    // Group entries expand to their member lists before the outer scan resumes.
    tagPAS *group = 0;
    while (p) {
        tagSYM *sym = p->sym;
        if (sym->kind == 12) {
            group = p;
            p = sym->members;
            if (!p) {
                p = group->next;
                continue;
            }
            sym = p->sym;
        }
        if (sym->regInfo && sym->regInfo->aliases)
            SbvOr(set, sym->regInfo->aliases);
        p = p->next;
        if (!p && group) {
            p = group->next;
            group = 0;
        }
    }
}

// A store kills only fully covered aliases. A load references every
// overlapping symbol with a live global-register candidate.
static __forceinline void clearCovered(tagBV *live, tagSYM *sym)
{
    if (sym->equiv->nextEquiv) {
        for (tagSYM *p = sym->equiv; p; p = p->nextEquiv) {
            if (p != sym && sym->offset <= p->offset && sym->offset + sym->size >= p->offset + p->size &&
                p->regInfo && p->regInfo->id)
                SbvClrBit(live, p->regInfo->id);
        }
    }
}

static __forceinline void readOverlaps(tagBV *live, tagSYM *sym)
{
    for (tagSYM *p = sym->equiv; p; p = p->nextEquiv) {
        if (p == sym || (sym->offset < p->offset + p->size && p->offset < sym->offset + sym->size)) {
            if (p->regInfo && p->regInfo->id && p->regInfo->useCount > 0)
                SbvSetBit(live, p->regInfo->id);
        }
    }
}

// @ 0x100e1f70 open 90% regalloc: with a measured profile and ten choices of the allocation order 160 of 184 blocks have the original's instructions; still left are the slot of the rewritten symbol, the table pointer kept over the last loop and the copy of the line number
void RewriteAsGlobregs(tagFUNC *func, tagSYM **globregs)
{
    int position = 0;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        release(block->field_30);
        block->field_30 = 0;
        release(block->field_34);
        block->field_34 = 0;
        release(block->liveIn);

        tagBV *live = block->liveOut;
        tagBV *out = block->savedOut;
        block->savedOut = 0;
        block->liveOut = out;
        restoreSet(out, block->candidateOut, block, globregs);

        Tuple *marker = block->marker;
        Tuple *prev;
        for (Tuple *t = block->end->prev; t != marker; t = prev) {
            // Inserting an EXIT changes the tuple list during the scan.
            prev = t->prev;
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            setLine(func, t);
            ++position;
            for (Tuple *op = t->dst; op; op = op->next) {
                tagSYM *sym;
                if (op->kind == KIND_REG && op->reg == &tls_0.noreg) {
                    sym = op->sym;
                    if (sym->parent)
                        sym = sym->parent;
                    tagSYM *reg = globregs[op->candidate];
                    op->reg = reg;
                    reg->position = position;
                    // An ENTER already has the memory value. Other definitions
                    // need an EXIT if live or forced by the operand or symbol.
                    if (t->opcode == 0x518) {
                        op->candidate = 0;
                    } else if (SbvTestBit(live, sym->regInfo->id) ||
                               (op->operandFlags & 0x2000) || (sym->equiv->flags_a & 1)) {
                        op->candidate = 0;
                        Tuple *exit = CmdInsertExit(sym, reg, t);
                        if ((op->operandFlags & 0x2000) || (sym->equiv->flags_a & 1))
                            exit->dst->operandFlags |= 0x2000;
                    }
                    clearBit(live, sym->regInfo->id);
                    clearCovered(live, sym);
                } else if (op->kind == 2) {
                    sym = op->sym;
                    if (sym->regInfo && sym->regInfo->id)
                        SbvClrBit(live, sym->regInfo->id);
                    clearCovered(live, sym);
                }
            }

            Tuple *next;
            for (Tuple *op = t->src; op; op = next) {
                next = op->next;
                unsigned index;
                switch (op->kind) {
                case KIND_REG:
                    if (op->reg == &tls_0.noreg) {
                        tagSYM *reg = globregs[op->candidate];
                        op->candidate = 0;
                        op->reg = reg;
                        noteBlock(reg, block);
                    }
                    continue;
                case 2:
                    readOverlaps(live, op->sym);
                    continue;
                case 6:
                    index = op->indirectPas;
                    break;
                case KIND_PAS:
                    index = op->pas;
                    break;
                default:
                    continue;
                }
                readAliases(live, index);
            }
        }
        release(live);
        tagBV *in = block->savedIn;
        tagBV *incoming = block->candidateIn;
        block->savedIn = 0;
        block->liveIn = in;
        block->candidateIn = 0;
        restoreSet(in, incoming, block, globregs);
        release(incoming);
        block->flags &= ~1;
    }
    // Retain the outgoing candidates until all blocks have been rewritten.
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        tagBV *set = block->candidateOut;
        if (set) {
            freeNodes(set);
            // This one addresses the free list directly.
            int pool = set->pool;
            set->nextFree = tls_0.state.vectors[pool];
            tls_0.state.vectors[pool] = set;
        }
        block->candidateOut = 0;
    }
}
