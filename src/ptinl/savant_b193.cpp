// Functions of ptinl.obj brought together in one file.
#include "tuple.h"
#include "ptinl.h"

struct tagBV;
struct tagSYMBOL;
struct tagSYM;
struct tagFUNC;
struct tagFLOWGRAPH;
struct tagBLOCK;

// A symbol: its type word at +0, its kind at +8, a nested symbol at +0xc and a number at +0x20.
struct tagSYM {
    TupleType type;                 // 0x00
    tagSYMBOL *symbol;              // 0x04
    unsigned char kind;             // 0x08
    unsigned char field_9;          // 0x09
    unsigned char field_a;          // 0x0a
    unsigned char field_b;          // 0x0b
    tagSYM *subSym;                 // 0x0c
    char field_10[0x10];            // 0x10
    int number;                     // 0x20
};

// The front-end symbol; its number at +0x20.
struct tagSYMBOL {
    char field_0[0x20];             // 0x00
    unsigned number;                // 0x20
};

// A block reference in a list: the block at +8.
struct tagBLOCKREF {
    char field_0[4];
    tagBLOCKREF *next;              // 0x04
    tagBLOCK *block;                // 0x08
};

// The chain from one block to the next through a nested structure.
struct tagCHAIN {
    void *field_0;                  // 0x00
    char field_4[8];
    tagBLOCK *field_c;              // 0x0c
};

// A basic block: the tuple list between first and end, its flags, two bit sets.
struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    tagBLOCKREF *refs;              // 0x08
    tagCHAIN *chain;                // 0x0c
    char field_10[8];               // 0x10
    unsigned flags;                 // 0x18
    Tuple *first;                   // 0x1c
    Tuple *end;                     // 0x20
    char field_24[0x10];            // 0x24
    Tuple *field_34;                // 0x34
    char field_38[0x64];            // 0x38
    tagBV *field_9c;                // 0x9c
    char field_a0[0x18];            // 0xa0
    unsigned number;                // 0xb8
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};

// The function being compiled; only what these functions read.
struct tagFUNC {
    tagSYMBOL *symbol;              // 0x00
    tagSYMBOL *field_4;             // 0x04
    tagFLOWGRAPH *graph;            // 0x08
};

unsigned char __fastcall FbvTestBit(tagBV *, unsigned long);
void __fastcall FbvSetBit(tagBV *, unsigned long);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall BpComputeFlowgraphProbabilities(tagFUNC *);
int __fastcall PtInlThwartedTup(tagFUNC *, Tuple *, int *);
unsigned int __fastcall PtInlEstInstrCount(Tuple *);
int __fastcall PtInlFindInlineeTail(tagFUNC *, tagBLOCK *, int *);
int __fastcall PtInlFindRmdrEntry(tagFUNC *);
int __fastcall PtInlClrOverlappedSyms(tagSYM *, tagBV *);
tagSYM *__fastcall PtInlGetEnclosingSym(tagBV *, tagSYM *);
void __fastcall PtInlSetEnclosingSym(tagBV *, tagSYM *);

// Keeps the kind mask in a local: the compiler then keeps the `and`, as the original does.
static __forceinline int KindMask(unsigned kind)
{
    int mask = (1 << kind) & 0xc;
    if (!mask)
        return 0;
    return mask;
}

enum tagMEMPOOL { MEMPOOL_9 = 9 };

struct tagPROBEINFO;

// A bit vector; its memory pool at +4.
struct tagBV {
    char field_0[4];                // 0x00
    unsigned char pool;             // 0x04
};

// Another view of the function's flow graph.
struct tagGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};

void __fastcall PtInlCodeMotion(tagFUNC *, tagBLOCKLIST **, unsigned long *);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
bool __fastcall SSGetEEAlwaysPartialInline(tagSYMBOL *);
void __fastcall PtInlFindRemainderParams(tagFUNC *, tagBLOCKLIST *, tagBV *, tagBV *);
void __fastcall PtInlClearFuncAttribs(tagFUNC *);
tagBLOCK *__fastcall PtInlNewEntryBlock(tagFUNC *, tagBLOCKLIST *);
void __fastcall PtInlGenCall(tagFUNC *, tagBLOCK *, Tuple *, tagBV *, tagBV *, unsigned long, unsigned long, int);
void __fastcall PtInlDeleteBlock(tagFUNC *, tagBLOCK *, Tuple **, int);
void __fastcall PtInlKeepBlock(tagFUNC *, tagBLOCK *, Tuple *, tagBV *, tagBV *);
tagSYM *__fastcall SSGetBESym(tagSYMBOL *);
void __fastcall SbvFree(tagBV *);
void __fastcall LgFreeReachInfoGraph(tagFLOWGRAPH *);
void __fastcall GrInitUnvisited(tagGRAPH *);
void __fastcall GrInitUnvisited2(tagGRAPH *);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void __fastcall LgFindReachableGraph(tagFLOWGRAPH *);
int __fastcall PogoInlineDecodeInlineeShape(tagFUNC *, tagPROBEINFO *, tagBLOCKLIST **, unsigned int *);

extern __declspec(thread) int tls_1073c;

// @ 0x1017fb10 open 95% layout: the profiled order puts the kind-0x11 block and the tail out of line, and block/tuple sit in each other's registers
int __fastcall PtInlFindInitialPartialInlineeAux(tagFUNC *func, tagBV *bv, int *out)
{
    BpComputeFlowgraphProbabilities(func);
    tagBLOCK *block = func->graph->first;
    *out = 0;
    unsigned int count = 0;
    while (block) {
        unsigned number = block->number;
        if (FbvTestBit(bv, number))
            return 0;
        FbvSetBit(bv, number);
        Tuple *t = block->first->next;
        while (1) {
            if (t == block->end)
                break;
            if (PtInlThwartedTup(func, t, out))
                return 0;
            if (!(t->flags & TUPLE_IS_INSTR)) {
                t = t->next;
                continue;
            }
            if (t->kind == 0x11 && t->field_3c == 0) {
                unsigned op = t->opcode;
                if (op != 0x54d) {
                    if (op <= 0x5bb) {
                        t = t->next;
                        continue;
                    }
                    if (op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af) {
                        t = t->next;
                        continue;
                    }
                }
            }
            if (t->kind == 0xf) {
                t = t->next;
                continue;
            }
            count += PtInlEstInstrCount(t);
            if (count > 0xa)
                return 0;
            t = t->next;
        }
        tagCHAIN *chain = block->chain;
        block->flags |= 1;
        if (!chain || chain->field_0)
            break;
        block = chain->field_c;
    }
    if (block == func->graph->last)
        return 0;
    if (!PtInlFindInlineeTail(func, block, out))
        return 0;
    if (!PtInlFindRmdrEntry(func))
        return 0;
    tagBLOCKREF *r = block->refs;
    unsigned number = block->number;
    while (r) {
        tagBLOCK *b = r->block;
        if (FbvTestBit(b->field_9c, number)) {
            if (!(b->flags & 1))
                return 0;
        }
        r = r->next;
    }
    return 1;
}

// @ 0x10180760 open 94% frame: the original has a fifth stack slot and saves esi at entry; ours shrink-wraps it and keeps the counter in a register
unsigned int __fastcall PtInlProcessRmdrBlockForBenefit(tagBLOCK *block, tagBV *bv, tagBV *bv2, tagBV *bv3)
{
    unsigned int n = 0;
    for (Tuple *t = block->first->next; t != block->end; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            if (!KindMask(leaf->kind))
                continue;
            tagSYM *sym = leaf->sym;
            unsigned char kind = sym->kind;
            if (kind != 5 && kind != 4 && kind != 3 && kind != 6)
                continue;
            if (kind == 5 && leaf->kind == 3)
                sym = sym->subSym;
            if (SbvTestBit(bv3, sym->subSym->number)) {
                PtInlSetEnclosingSym(bv, leaf->sym->subSym);
                n++;
                PtInlClrOverlappedSyms(leaf->sym->subSym, bv2);
                continue;
            }
            if (!PtInlClrOverlappedSyms(sym, bv2))
                continue;
            sym = PtInlGetEnclosingSym(bv, sym);
            unsigned base = sym->type.BaseType();
            if (base == 6 || base == 7) {
                sym = sym->subSym;
                SbvSetBit(bv3, sym->number);
            }
            PtInlSetEnclosingSym(bv, sym);
        }
        for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
            if (leaf->kind != 2)
                continue;
            tagSYM *sym = leaf->sym;
            if (sym->kind != 4 && sym->kind != 3 && sym->kind != 5 && sym->kind != 6)
                continue;
            if (!SbvTestBit(bv3, sym->subSym->number))
                continue;
            PtInlSetEnclosingSym(bv, leaf->sym->subSym);
            n++;
            PtInlClrOverlappedSyms(leaf->sym->subSym, bv2);
        }
    }
    return n;
}

// @ 0x1017e380 open 87% frame: the original's frame has an unused 4-byte slot, and the reused locals land in other slots
void __fastcall PtInlFinishInlinee(tagFUNC *func, tagBLOCKLIST *list, unsigned long phase, Tuple *tup)
{
    if (tls_1073c == 0)
        PtInlCodeMotion(func, &list, &phase);
    tagBV *bv1 = BvAllocPbv(MEMPOOL_9);
    bv1->pool = 9;
    tagBV *bv2 = BvAllocPbv(MEMPOOL_9);
    bv2->pool = 9;
    tagBLOCKLIST *entry = 0;
    unsigned int n;
    if (!SSGetEEAlwaysPartialInline(func->symbol)) {
        if (func->field_4) {
            tagSYM *sym = SSGetBESym(func->field_4);
            SbvSetBit(bv1, sym->number);
        }
        Tuple *t = Tuple::FindNext(func->graph->first->first, 0x17);
        for (Tuple *p = t->parameters; p; p = p->next)
            SbvSetBit(bv1, p->sym->number);
    } else {
        PtInlFindRemainderParams(func, list, bv1, bv2);
        if (tls_1073c == 2) {
            LgFreeReachInfoGraph(func->graph);
            GrInitUnvisited((tagGRAPH *)func->graph);
            GrInitUnvisited2((tagGRAPH *)func->graph);
            FgNumberBlocksHelper(func->graph, func->symbol, 1);
            LgFindReachableGraph(func->graph);
            entry = 0;
            PogoInlineDecodeInlineeShape(func, (tagPROBEINFO *)tup->field_28, &entry, &n);
        }
    }
    n = 0;
    for (tagBLOCKLIST *p = list; p; p = p->next, n++) {
        if (tls_1073c == 2) {
            if (!entry)
                break;
            if (!PtInlFindInRealEntryList(p, &entry))
                continue;
        }
        tagBLOCK *block = PtInlNewEntryBlock(func, p);
        block->flags |= 1;
        PtInlGenCall(func, block, tup, bv1, bv2, phase, n, p->field_8);
    }
    PtInlClearFuncAttribs(func);
    Tuple *removed = 0;
    tagBLOCK *end = func->graph->last->prev->next;
    tagBLOCK *block = func->graph->first->next;
    while (block != end) {
        tagBLOCK *next = block->next;
        if (block->flags & 1) {
            PtInlKeepBlock(func, block, removed, 0, 0);
            removed = 0;
        } else {
            PtInlDeleteBlock(func, block, &removed, 0);
        }
        block = next;
    }
    SbvFree(bv1);
    SbvFree(bv2);
}
