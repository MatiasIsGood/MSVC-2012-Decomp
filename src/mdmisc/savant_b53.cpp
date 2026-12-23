// Batch 53: prolog-byte counting, argument-size recalculation and the argument-area frame trim.
#include "tuple.h"

// ---- what these functions walk ----------------------------------------------------------------

struct tagBLOCK;
struct tagFLOWGRAPH {
    tagBLOCK *first;                 // +00
    tagBLOCK *last;                  // +04
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                    // +1c
    Tuple *last;                     // +20
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;             // +08
    char field_c[0x2c - 0xc];
    tagSYM *field_2c;                // +2c: the symbol being tracked
    void *field_30;                  // +30: a list of nodes
    char field_34[0x70 - 0x34];
    int frameSize;                   // +70
    char field_74[0x7c - 0x74];
    tagSYM *field_7c;                // +7c: a register symbol
    char field_80[0x88 - 0x80];
    void *field_88;                  // +88: saved register-argument info
    char field_8c[0xa4 - 0x8c];
    int field_a4;                    // +a4: largest argument size
    char field_a8[0xe4 - 0xa8];
    unsigned field_e4;               // +e4: flags
};

#pragma pack(push, 1)
struct tagSYM {
    char field_0[4];
    tagSYM *field_4;                 // +04
    unsigned char field_8;           // +08
    unsigned char used;              // +09: the register is in use
    char field_a[2];
    union {
        unsigned char kind;          // +0c: the kind of a leaf
        tagSYM *field_c;             // +0c: a symbol, elsewhere
    };
    tagSYM *field_10;                // +10
    char field_14[0x18 - 0x14];
    int field_18;                    // +18
    int field_1c;                    // +1c
    int field_20;                    // +20: register number
    void *field_24;                  // +24
    tagSYM *field_28;                // +28
    int field_2c;                    // +2c
    char field_30[0x47 - 0x30];
    unsigned short field_47;         // +47
};
#pragma pack(pop)

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};

extern __declspec(thread) char *tls_113f4;
extern __declspec(thread) char tls_0[];

int __fastcall MdmWillSavePrologBytes(tagFUNC *func, Tuple *t, Tuple *t2, unsigned long arg4, long arg5,
                                      long *out);
bool __fastcall StackHasOnlyArgumentArea(tagFUNC *func);
tagSYMLIST *__fastcall StkGetOverlayedSyms(tagSYM *sym);
void __fastcall LoFinalOptimizeRet(Tuple *t);
int __fastcall FgFixInvertedBranches(Tuple *t);

// Count how many prolog bytes can be saved by folding register saves into pushes.
// @ 0x100b2560 open 84% layout: profiled loop rotation and block placement; the shared list-add tail is duplicated
int __fastcall MdmCountPrologSavings(tagFUNC *func, Tuple **list, int flags, int *out1, Tuple **out2,
                                     unsigned long reg)
{
    int savings = -3;
    int offset = 0;
    int pass = 0;
    int count = 0;
    Tuple *end = 0;
    long out;

    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (t->kind == 0xe)
            break;
        if (t->kind == 0x1a) {
            if (t->src)
                break;
            if (((tagSYM *)t->field_2c)->field_47 & 1)
                break;
        }
        unsigned op = t->opcode;
        if (op == 0x595) {
            if (func->field_e4 & 0x1000) {
                if (!end)
                    break;
                continue;
            }
            continue;
        }
        if (!(t->flags & 1))
            continue;
        if (op == 0x577)
            continue;
        if (Tuple::FindSrcRegInterf(t, (tagSYM *)(tls_113f4 + reg * 0x64)))
            break;

        if (op == 0x29e) {
            Tuple *d = t->dst;
            if (d->kind == 1) {
                tagSYM *s = (tagSYM *)d->field_28;
                if (s && s->field_8 == 1 && s->field_20 == 5) {
                    if (end)
                        return 0;
                    Tuple *s2 = t->src->next;
                    if (s2->kind != 7)
                        return 0;
                    offset += s2->field_28;
                    pass = s2->field_2c;
                    end = t;
                    list[count++] = t;
                    if (count == 0x80)
                        break;
                    if (Tuple::FindDstRegInterf(t, (tagSYM *)(tls_113f4 + reg * 0x64)))
                        break;
                    continue;
                }
            }
        } else if (op == 0x81 || op == 0x1fd || op == 0x1fe) {
            offset += 8;
            list[count++] = t;
            if (count == 0x80)
                break;
            if (Tuple::FindDstRegInterf(t, (tagSYM *)(tls_113f4 + reg * 0x64)))
                break;
            continue;
        } else if (op == 0x114) {
            Tuple *d = t->dst;
            if (d->kind == 1 && (tagSYM *)d->field_28 == func->field_7c) {
                if (Tuple::FindDstRegInterf(t, (tagSYM *)(tls_113f4 + reg * 0x64)))
                    break;
                continue;
            }
        }

        Tuple *d = t->dst;
        while (d) {
            if (d->kind == 1) {
                tagSYM *s = (tagSYM *)d->field_28;
                if (s->field_20 == 5)
                    break;
            }
            d = d->next;
        }
        pass = 0;
        Tuple *leaf = t->dst;
        for (;;) {
            if (!leaf) {
                if (pass++)
                    break;
                leaf = t->src;
                if (!leaf)
                    break;
            }
            int r = MdmWillSavePrologBytes(func, t, leaf, reg, offset, &out);
            if (r > 0) {
                savings += r;
                list[count++] = t;
                break;
            }
            leaf = leaf->next;
        }
        if (count == 0x80)
            break;
        if (Tuple::FindDstRegInterf(t, (tagSYM *)(tls_113f4 + reg * 0x64)))
            break;
    }
    *out1 = count;
    *out2 = end;
    return savings;
}

// ---- finlower.obj -----------------------------------------------------------------------------

// A tuple of the argument-area list, and the symbol chain it points into.
struct ArgTuple {
    char field_0[4];
    ArgTuple *next;                  // +04
    char field_8[0x1c];
    tagSYM *sym;                     // +24
};

// @ 0x1016d6d0 open 86% layout: profiled block placement; the pushes are shrink-wrapped and the frame is 8 bytes larger
void __fastcall TryRemoveArgumentAreaFromStackFrame(tagFUNC *func)
{
    if (!StackHasOnlyArgumentArea(func))
        return;

    Tuple *first = func->graph->first->first;
    for (Tuple *t = first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->kind == 0xe)
            return;
        if (!Tuple::FindSrcRegInterf(t, (tagSYM *)(tls_113f4 + 0x1f4)))
            continue;
        unsigned op = t->opcode;
        if (op != 3 && op != 0x29e) {
            if (op == 0x103 || op == 0x104)
                continue;
            return;
        }
        Tuple *s = t->src;
        if (s->kind != 1)
            return;
        if (s->reg != (tagSYM *)(tls_113f4 + 0x1f4))
            return;
        Tuple *s2 = s->next;
        if (s2->kind != 7)
            return;
        if (s2->field_28 == func->frameSize)
            continue;
        return;
    }

    Tuple::Remove(Tuple::FindNextOpcode(first, 0x29e), 0);

    char *thread = tls_0;
    void *argSave = *(void **)(thread + 0x115b4);
    if (argSave)
        *(int *)((char *)argSave + 0x18) -= func->frameSize;

    Tuple *end = (Tuple *)((tagBLOCK *)func->graph->last)->last;
    Tuple *cur = first->next;
    Tuple *nxt = end;
    if (cur != end) {
        do {
            nxt = cur->next;
            if (cur->opcode == 3) {
                Tuple *d = cur->dst;
                if (d->kind == 1 && d->reg == (tagSYM *)(tls_113f4 + 0x1f4)) {
                    Tuple::Remove(cur, 0);
                    Tuple *x = Tuple::FindNextOpcode(nxt->prev, 0, 0);
                    if (x)
                        LoFinalOptimizeRet(x);
                    if (nxt->opcode == 0x103 || nxt->opcode == 0x104) {
                        Tuple *q = Tuple::FindPrevInstr(nxt);
                        if (q && q->kind == 0x11
                            && (q->field_3c != 0 || q->opcode == 0x54d
                                || (q->opcode > 0x5bb && q->opcode < 0x71d && q->opcode != 0x627
                                    && q->opcode != 0x63f && q->opcode != 0x6ae && q->opcode != 0x6af)))
                            if (Tuple::HasBranchLabel(q) && FgFixInvertedBranches(q))
                                nxt = q->next;
                    }
                }
            }
            cur = nxt;
        } while (nxt != end);
    }

    Tuple *t2 = Tuple::FindNext(((tagBLOCK *)func->graph->first)->first, 0x17);
    for (ArgTuple *e = (ArgTuple *)t2->field_2c; e; e = e->next) {
        tagSYM *sym = e->sym;
        tagSYM *s = sym->field_c;
        if (*(int *)(tls_0 + 0xebdc)) {
            for (tagSYMLIST *l = StkGetOverlayedSyms(s); l; l = l->next) {
                tagSYM *q = l->sym;
                if (q->field_8 == 5)
                    continue;
                if (q->field_8 == 3)
                    q->field_2c -= func->frameSize;
                else
                    q->field_4->field_18 -= func->frameSize;
            }
        }
        Tuple *xp = (Tuple *)s->field_4;
        *(int *)((char *)xp + 0x18) -= func->frameSize;
    }
    func->frameSize = 0;
}

// ---- register-argument bookkeeping ------------------------------------------------------------

// A node of the list at tagFUNC+0x30, and the chains it holds.
struct MdmNode {
    void *data;                      // +00
    MdmNode *next;                   // +04
};

// One entry of the register-argument chain (tagFUNC+0x2c and a tuple's +0x1c).
struct MdmArgNode {
    char field_0[4];
    int field_4;                     // +04: a class
    char field_8[8];
    MdmArgNode *field_10;            // +10: next in the chain
    char field_14[8];
    int field_1c;                    // +1c
    int field_20;                    // +20
    struct tagBV *field_24;          // +24
    tagSYM *field_28;                // +28
};

// A tuple, as far as these walks look at one.
struct MdmTuple {
    char field_0[4];
    MdmTuple *next;                  // +04
    int opcode;                      // +08
    unsigned char kind;              // +0c
    unsigned char flags;             // +0d
    char field_e[0x1c - 0xe];
    MdmArgNode *args;                // +1c
    char field_20[4];
    tagSYM *sym;                     // +24
    tagSYM *reg;                     // +28
    char field_2c[4];
    MdmTuple *src;                   // +30
    MdmTuple *dst;                   // +34
    char field_38[0x48 - 0x38];
    int field_48;                    // +48
};

unsigned char _BitScanForward(unsigned long *index, unsigned long mask);

// A 64-bit chunk of a bit vector: its first bit's number and two words.
struct MdmBvChunk {
    unsigned index;                  // +00
    unsigned lo;                     // +04
    unsigned hi;                     // +08
    MdmBvChunk *next;                // +0c
};
struct tagSBVNEXTPOS {
    MdmBvChunk *chunk;               // +00
    unsigned lo;                     // +04
    unsigned hi;                     // +08
};

extern const unsigned long RegAttrib[];
extern const unsigned __int64 BIT_clear_masks[];

unsigned long *__fastcall MdmRegArgInfoAlloc();
void __fastcall MdmRegArgInfoSave(unsigned long *regs);
void __fastcall MdmRegArgInfoClear();
void __fastcall MdmRegArgInfoRestore(unsigned long *regs);
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *func, bool b);
void __fastcall RgnPropagateRegionsThruFlowGraph(tagFUNC *func);
unsigned __fastcall SbvNextEx(struct tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *sym, int n);

// Recompute the argument size and which registers the arguments use.
// @ 0x1006cb90 open 78% layout: profiled loop rotation and block placement; the frame is 0xc larger; the original was built for speed
void __fastcall MdmRecalcArgSizeAndRegUsage(tagFUNC *func)
{
    MdmArgNode *cur = (MdmArgNode *)func->field_2c;
    MdmArgNode *leaf = cur;
    unsigned long *regs = MdmRegArgInfoAlloc();
    func->field_88 = regs;
    MdmRegArgInfoSave(regs);

    for (MdmNode *node = (MdmNode *)func->field_30; node; node = node->next) {
        leaf = (MdmArgNode *)node->data;
        leaf->field_1c = 0;
    }

    if (!(func->field_e4 & 0x80000)) {
        FgBuildFlowGraphMinimal(func, false);
        RgnPropagateRegionsThruFlowGraph(func);
    }
    MdmRegArgInfoClear();
    func->field_a4 = 0;

    for (MdmTuple *t = (MdmTuple *)func->graph->first->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        unsigned op = t->opcode;
        if (op == 0x3eb)
            continue;
        if (op == 0x3ea) {
            for (unsigned i = 0x3a98; i <= 0x3e1c; i += 0x64)
                ((tagSYM *)(tls_113f4 + i))->used |= 0x10;
            continue;
        }
        if (!(func->field_e4 & 0x80000)) {
            MdmArgNode *l = t->args;
            for (; l; l = l->field_10) {
                int k = l->field_4;
                if (k == 2 || k == 8 || k == 6 || k == 5 || k == 7)
                    break;
            }
            leaf = l;
        }
        if (leaf != cur) {
            if (!cur->field_1c)
                cur->field_1c = (int)MdmRegArgInfoAlloc();
            MdmRegArgInfoSave((unsigned long *)cur->field_1c);
            if (leaf->field_1c)
                MdmRegArgInfoRestore((unsigned long *)leaf->field_1c);
            else
                MdmRegArgInfoClear();
            cur = leaf;
        }

        int pass = 0;
        for (MdmTuple *l = t->src;;) {
            if (!l) {
                if (pass++)
                    break;
                l = t->dst;
                if (!l)
                    break;
            }
            if (l->kind == 1) {
                tagSYM *s = (tagSYM *)l->reg;
                if (s && s->field_8 == 1) {
                    tagSYM *xmm = MscGetCorrespondingXMMRegister((tagSYM *)(tls_113f4 + s->field_20 * 0x64), 1);
                    unsigned attr = RegAttrib[xmm->field_20];
                    if (attr & 2)
                        ;
                    else if (attr & 1)
                        ((tagSYM *)(tls_113f4 + xmm->field_20 * 0x64))->used |= 0x10;
                }
            } else if (l->kind == 0xa && t->opcode != 0x10e) {
                    tagSBVNEXTPOS pos;
                    unsigned bit = SbvNextEx((struct tagBV *)l->sym, &pos);
                    if (bit != -1) {
                        MdmBvChunk *chunk = pos.chunk;
                        unsigned lo = pos.lo, hi = pos.hi;
                        for (;;) {
                            if (RegAttrib[bit] & 1) {
                                tagSYM *xmm = MscGetCorrespondingXMMRegister(
                                    (tagSYM *)(tls_113f4 + bit * 0x64), 1);
                                ((tagSYM *)(tls_113f4 + xmm->field_20 * 0x64))->used |= 0x10;
                                lo = pos.lo;
                            }
                            unsigned v = lo | hi;
                            if (!v) {
                                chunk = chunk->next;
                                if (!chunk)
                                    break;
                                lo = chunk->lo;
                                hi = chunk->hi;
                            }
                            unsigned base, x;
                            if (lo) { base = 0; x = lo; }
                            else { base = 0x20; x = hi; }
                            unsigned long idx;
                            if (_BitScanForward(&idx, x)) {
                                unsigned reg = chunk->index + base + idx;
                                unsigned m = reg & 0x3f;
                                lo &= ((const unsigned *)BIT_clear_masks)[m * 2];
                                hi &= ((const unsigned *)BIT_clear_masks)[m * 2 + 1];
                                bit = reg;
                            } else {
                                bit = -1;
                            }
                            pos.lo = lo;
                            pos.hi = hi;
                            if (bit == -1)
                                break;
                        }
                    }
                }
            l = l->next;
        }

        if (t->kind == 0xe) {
            int n = t->field_48;
            if (n <= 0x20)
                n = 0x20;
            if (n > func->field_a4)
                func->field_a4 = n;
        } else if (t->opcode == 0x549) {
            int n = func->field_a4;
            if (n < 0x10)
                n = 0x10;
            if (n > func->field_a4)
                func->field_a4 = n;
        }
    }

    if (!cur->field_1c)
        cur->field_1c = (int)MdmRegArgInfoAlloc();
    MdmRegArgInfoSave((unsigned long *)cur->field_1c);
    unsigned long *r = (unsigned long *)func->field_2c->field_1c;
    MdmRegArgInfoClear();
    for (int i = 0; r[i]; i++)
        ((tagSYM *)(tls_113f4 + r[i] * 0x64))->used |= 0x10;
}



