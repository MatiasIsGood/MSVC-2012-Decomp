// fgweight.obj, cgintrin.obj and warn.obj functions: the weighted flow graph, an
// intrinsic expansion, and forward set propagation.
#include "tuple.h"

struct tagLOOP;
struct tagNATURALLOOP;
struct tagBV;
struct tagINSTR;

struct tagARC {
    tagARC *nextOut;            // 0x00
    tagARC *nextIn;             // 0x04
    struct tagBLOCK *source;    // 0x08
    struct tagBLOCK *destination; // 0x0c
    char field_10[0x14];        // 0x10
    int id;                     // 0x24
};

// A block of the flow graph.  The members overlap between the passes that see
// it: in fgweight +8 is the incoming arc list, in warn the instruction list.
struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    tagBLOCK *prev;             // 0x04
    union {
        tagARC *incoming;       // 0x08: the arcs into the block (fgweight)
        tagINSTR *instrs;       // 0x08: the instructions in it (warn)
    };
    tagARC *outgoing;           // 0x0c
    char field_10[0x1c];        // 0x10
    tagBV *field_2c;            // 0x2c
    char field_30[8];           // 0x30
    tagBV *field_38;            // 0x38
    tagBV *field_3c;            // 0x3c
    char field_40[8];           // 0x40
    tagBV *field_48;            // 0x48
    char field_4c[0x60];        // 0x4c
    tagLOOP *field_ac;          // 0xac
    tagNATURALLOOP *loop;       // 0xb0
    int field_b4;               // 0xb4
    int number;                 // 0xb8
};

struct tagFLOWGRAPH {
    tagBLOCK *first;            // 0x00
    tagBLOCK *last;             // 0x04
};

struct tagFUNC {
    char field_0[8];            // 0x00
    tagFLOWGRAPH *graph;        // 0x08
};

struct tagINSTR {
    char field_0[4];            // 0x00
    tagINSTR *next;             // 0x04
    tagBLOCK *block;            // 0x08
    tagBLOCK *field_c;          // 0x0c
    unsigned char flags;        // 0x10
};

struct tagBV {
    void *head;                 // 0x00
    signed char pool;           // 0x04
    char field_5[3];
};

struct LoopBlock {
    tagBLOCK *block;            // 0x00
    LoopBlock *next;            // 0x04
};

struct tagNATURALLOOP {
    char field_0[8];            // 0x00
    tagNATURALLOOP *next;       // 0x08
    LoopBlock *blocks;          // 0x0c
    char field_10[4];           // 0x10
    tagBLOCK *field_14;         // 0x14
    char field_18[0x24];        // 0x18
    tagBV *field_3c;            // 0x3c
};

enum tagMEMPOOL { MEMPOOL_9 = 9 };

tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvCopy(tagBV *to, tagBV *from);
void SbvFreeList(tagBV *bv);
void SbvOr(tagBV *to, tagBV *with);
void SbvAnd(tagBV *to, tagBV *with);
unsigned char SbvCmp(tagBV *a, tagBV *b);
void SbvFree(tagBV *bv);
int LpIsParentLoop(tagNATURALLOOP *inner, tagNATURALLOOP *outer);

// Per-block marks and per-arc loop weights of the thread, allocated by the passes.
extern __declspec(thread) char *tls_dc70;
extern __declspec(thread) tagLOOP **tls_dc74;

// cgintrin.obj helpers (lower.obj and tuple.obj).
Tuple *LoMakeTmpVarReg(TupleType type);
unsigned long MapOpcode(unsigned long opcode);
Tuple *LoLowerTuple(Tuple *t);
Tuple *__fastcall sub_10150fa0(TupleType type);        // MakePhysRegTmpReg
extern int g_103fa608;                                  // a TupleType

// One of tagSYM's fields: the tuple a register symbol was defined as.
struct tagSYM {
    char field_0[0x18];
    Tuple *field_18;                                    // 0x18
};

// Lowers an overflow-checking intrinsic: the check turns into a compare and a
// conditional set on the operands' tuple, with the result in a register.
// @ 0x10150ff0 open 83% frame: the original 8-aligns its frame (and esp,-8) and keeps instr, reg and tmp in stack slots; ours keeps them in registers and spills less.
Tuple *__fastcall CgiOverflowCheck(Tuple *instr, Tuple **const args)
{
    TupleType type = instr->type;
    Tuple *tmp = LoMakeTmpVarReg(type);
    Tuple *t = Tuple::MakeBinary(args[2]->field_28, type, tmp, args[0], args[1], Tuple::InsertBefore, instr);
    if (type.BaseType() == 2 && t->opcode == 0x52e)
        t->opcode = MapOpcode(0x163);
    Tuple *lowered = LoLowerTuple(t);
    Tuple *reg = sub_10150fa0(*(TupleType *)&g_103fa608);
    Tuple::AppendDst(lowered, reg);
    reg->sym->field_18 = lowered;
    Tuple *tmp2 = LoMakeTmpVarReg(type);
    Tuple *u = Tuple::MakeUnary(0x13b, type, tmp2, Tuple::MakeIntConst(type, -1), Tuple::InsertBefore, instr);
    Tuple *v = Tuple::MakeBinary(lowered->opcode == 3 ? 0x24 : 0x22, type, tmp, tmp2, reg, Tuple::InsertBefore, instr);
    Tuple::AppendSrc(v, tmp2);
    return Tuple::MakeUnary(0x13b, type, instr->dst, tmp2, Tuple::InsertBefore, instr);
}

// @ 0x10065550 open 86% regalloc: the original keeps the TLS base in ecx, block->number spilled at [ebp-18] and the block in esi, with the loop body laid out after the return; ours orders the test the other way and uses one local less (no dead store of arc).
void __fastcall WGIdentifyBackArcs(tagFUNC *func)
{
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        int number = block->number;
        if (tls_dc70[number]) {
            tagBLOCK *cur = block;
            int found = 0;
            do {
                tagARC *arc = cur->incoming;
                if (arc) {
                    do {
                        if (arc->source->number >= block->number) {
                            tls_dc74[arc->id] = block->field_ac;
                            found = 1;
                            tagBLOCK **p = &arc->destination;
                            if ((*p)->outgoing) {
                                do {
                                    if ((*p)->outgoing->nextOut)
                                        break;
                                    if (!arc->source->incoming || arc->source->incoming->nextIn)
                                        break;
                                    tls_dc74[arc->id] = block->field_ac;
                                    if ((*p)->outgoing == arc)
                                        break;
                                    p = &(*p)->outgoing->destination;
                                } while ((*p)->outgoing);
                            }
                        }
                        arc = arc->nextIn;
                    } while (arc);
                }
                if (found)
                    break;
                cur = cur->prev;
            } while (cur && cur->field_ac == block->field_ac);
            if (!found)
                tls_dc70[number] = 0;
        }
    }
}

// Propagates the reaching "set" bit vectors forwards over the blocks after
// `block`, repeating while something changes.
// @ 0x10188160 open 95% regalloc: the original keeps the block in ebx, the instruction in esi and the bit vector in edi (spilled to [ebp-4]); ours assigns them differently.
void __fastcall PropagateSetsForwards(tagBLOCK *block, int unused)
{
    tagBLOCK *b;
    tagBV *tmp;
    tmp = BvAllocPbv(MEMPOOL_9);
    tmp->pool = 9;
    for (b = block; b; b = b->next) {
        tagBV *gen = BvAllocPbv(MEMPOOL_9);
        gen->pool = 9;
        tagBV *in = b->field_2c;
        b->field_38 = gen;
        int pool = in->pool;
        tagBV *out = BvAllocPbv((tagMEMPOOL)pool);
        out->pool = (signed char)pool;
        SbvCopy(out, in);
        b->field_3c = out;
    }
    int changed;
    do {
        changed = 0;
        for (b = block->next; b; b = b->next) {
            SbvFreeList(tmp);
            for (tagINSTR *i = b->instrs; i; i = i->next) {
                if (!(i->flags & 1))
                    continue;
                if (b->loop && b->loop->blocks->block == b && i->block->loop && i->block->loop == b->loop)
                    continue;
                if (i->block->loop && !LpIsParentLoop(i->field_c->loop, i->block->loop))
                    SbvOr(tmp, ((tagBLOCK *)i->block->loop->field_14)->field_3c);
                SbvOr(tmp, i->block->field_3c);
            }
            SbvAnd(tmp, b->field_48);
            if (!SbvCmp(tmp, b->field_38)) {
                SbvCopy(b->field_38, tmp);
                SbvCopy(b->field_3c, tmp);
                SbvOr(b->field_3c, b->field_2c);
                changed = 1;
            }
        }
    } while (changed);
    SbvFree(tmp);
}

