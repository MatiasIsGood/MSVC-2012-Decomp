// FgConvertTailRecursionToLoop (fgopt.obj): replace a self-call by assignments to the formals and a jump
// to the first block after the prolog.
#include "tuple.h"

struct tagSYM {
    int kind;                       // 0x00
    char pad_4[5];
    unsigned char field_9;          // 0x09
    char pad_a[1];
    unsigned char field_b;          // 0x0b
    char pad_c[0xc];
    Tuple *definition;              // 0x18
    char pad_1c[4];
    int field_20;                   // 0x20
    tagSYM *field_24;               // 0x24
    tagSYM *base;                   // 0x28 (guess)
};
struct tagARC;
struct tagBLOCK;

struct tagARC {
    tagARC *nextSucc;               // 0x00
    tagARC *nextPred;               // 0x04
    tagBLOCK *source;               // 0x08
    tagBLOCK *sink;                 // 0x0c
};
struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    tagARC *preds;                  // 0x08
    tagARC *succs;                  // 0x0c
    char pad_10[8];
    unsigned flags;                 // 0x18
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};
struct tagFUNC {
    tagSYM *symbol;                 // 0x00
    int field_4;                    // 0x04
    tagFLOWGRAPH *graph;            // 0x08
    char pad_c[0x48 - 0xc];
    int field_48;                   // 0x48
};

extern __declspec(thread) char tls_8[];
extern int FWvmSafe;
extern int Wvm_flag;

unsigned char __fastcall get_kind(tagBLOCK *b);
Tuple *__fastcall ItfGetPas(Tuple *t);
Tuple *__fastcall MakeTmpVar(TupleType type);
Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
Tuple *__fastcall MakeMbUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                              void (__fastcall *insert)(Tuple *, Tuple *), Tuple *d);
Tuple *__fastcall MakeBranch(unsigned long opcode, unsigned char cc, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *insert)(Tuple *, Tuple *), Tuple *d);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
Tuple *__fastcall MakeDataAddr(unsigned long op, tagSYM *sym);
Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *extra);
void __fastcall SetSymbolTagAcrossAssignsInBlock(Tuple *t, Tuple *a);
void __fastcall GrDeleteEdge(void *g, tagARC *e);
tagSYM *__fastcall newlabel();
Tuple *__fastcall FgMakeLabelInBlock(tagSYM *sym, tagBLOCK *block);
void __fastcall Replace(Tuple *t, Tuple *with);
tagARC *__fastcall FgAddArc(tagFUNC *f, tagBLOCK *a, tagBLOCK *b);
void __fastcall MoveBefore(Tuple *where, Tuple *t);
int __fastcall PogoFgAllowTRE(Tuple *t);
void __fastcall PogoFgHandleTRE(Tuple *call, int a, tagBLOCK *b);
void __fastcall WvmPromoteStructTemp(Tuple *t, void *sig);
void __fastcall InsertBeforeSrc(Tuple *t, Tuple *a, Tuple *b);
void __fastcall RemoveDst(Tuple *t, Tuple *d);
void __fastcall Free(Tuple *t);
void __fastcall Remove(Tuple *t);
void __fastcall InsertBefore(Tuple *where, Tuple *t);

// @ 0x10189530 open 76% regalloc: whole body adapted from the 2005 fgopt.c with the 2012 calls (MakeTmpVar, MakeUnary/MakeMbUnary, FgMakeLabelInBlock, MakeBranch, FgAddArc); struct offsets beyond the known ones are guesses and the profile layout differs
unsigned char __fastcall FgConvertTailRecursionToLoop(tagFUNC *f, tagBLOCK *b, Tuple *call)
{
    char *state = tls_8;
    Tuple *entry;
    Tuple *formal;
    Tuple *arg;
    tagBLOCK *nb;
    Tuple *lab;
    Tuple *fm;

    __assume(state != 0);
    entry = Tuple::FindNext(((tagFLOWGRAPH *)f->graph)->first->first, 0x17);
    formal = (Tuple *)entry->parameters;
    fm = formal;
    for (arg = call->src->next; arg != 0; arg = arg->next) {
        if (fm == 0)
            break;
        if (arg->kind == 0xb)
            break;
        if (FWvmSafe != 0 && (((tagSYM *)fm->sym)->field_9 & 1) != 0)
            return 0;
        if ((arg->operandFlags & 0x80) == 0) {
            unsigned ty = arg->type.bits;
            if ((ty >> 12) == 6 || (ty >> 12) == 7) {
                Tuple *v = ((Tuple *)arg->sym)->src;
                Tuple *d;
                if (v != 0 && ((1 << v->kind) & 6) && (d = (Tuple *)((tagSYM *)v->sym)->definition) != 0
                    && d->kind == 0x12 && d->intrinNum == 0xdf)
                    break;
            }
            fm = fm->next;
        }
    }
    if (arg == 0 || fm != 0) {
        if (fm != 0)
            return 0;
    }
    if (arg != 0) {
        if (arg->kind != 0xb)
            return 0;
        for (; arg != 0; arg = arg->next) {
            if (arg->kind == 0xb) {
                Tuple *pas = ItfGetPas((Tuple *)arg->sym);
                if (pas == 0)
                    continue;
                {
                    Tuple *n = *(Tuple **)((char *)pas + 4);
                    while (n != 0) {
                        if (((tagSYM *)n->sym)->kind == 0xc) {
                            n = (Tuple *)((tagSYM *)n->sym)->field_24;
                            if (n == 0)
                                break;
                        }
                        unsigned k = ((tagSYM *)n->sym)->kind;
                        if (k == 4 || k == 5)
                            return 0;
                        n = n->next;
                    }
                }
            }
        }
    }
    if (*(int *)&state[0x1073c] != 0) {
        if (PogoFgAllowTRE(call) == 0)
            return 0;
    }
    if (call->line != 0) {
        *(int *)&state[0xdcbc] = call->line;
        *(int *)&state[0xdcb0] = call->line + f->field_48;
    }
    for (arg = call->src->next; arg != 0 && arg->kind != 0xb; arg = arg->next) {
        if ((arg->operandFlags & 0x80) == 0) {
            TupleType ty = fm->type;
            {
                Tuple *def = (Tuple *)((tagSYM *)arg->sym)->definition;
                Tuple *tl = MakeTmpVar(ty);
                tl->opcode = 0x50d;
                tl->type = ty;
                tl->sym = (tagSYM *)tl->field_24;
                ((tagSYM *)tl->sym)->field_b |= 4;
                if (((ty.bits >> 12) == 6) || ((ty.bits >> 12) == 7)) {
                    TupleType itype; itype.bits = 0x1004;
                    Tuple *sz = MakeIntConst(itype, fm->type.bits & 0xfff);
                    sz->operandFlags |= 0x40;
                    if (*(int *)&state[0x123f4] != 0) {
                        int promote = ((tagSYM *)formal->sym)->base->field_20 & 0x2000000;
                        if (promote)
                            WvmPromoteStructTemp(tl, (void *)((char *)formal->sym + 0x4f));
                        {
                            Tuple *v = def->src;
                            Tuple *d;
                            if (v != 0 && ((1 << v->kind) & 6) && (d = (Tuple *)((tagSYM *)v->sym)->definition) != 0
                                && d->kind == 0x12 && d->intrinNum == 0x21b) {
                                TupleType ztype; ztype.bits = 0;
                                Tuple *al = MakeTmpUnary(0x50d, ztype, MakeDataAddr(0x4fc, (tagSYM *)d->sym), InsertBefore, 0);
                                InsertBeforeSrc(d, d->src, al->dst);
                                d->intrinNum = 0x21c;
                                RemoveDst(d, d->dst);
                            } else {
                                MakeMbUnary(0x525, ty, tl, v, sz, InsertBefore, def);
                            }
                        }
                    }
                    MakeMbUnary(0x525, ty, formal, tl, sz, InsertBefore, call);
                    Free(sz);
                } else {
                    MakeUnary(0x510, ty, tl, def->src, InsertBefore, def);
                    MakeUnary(0x510, ty, formal, tl, InsertBefore, call);
                }
                Remove(def);
                fm = fm->next;
            }
        }
    }
    GrDeleteEdge(((tagFLOWGRAPH *)f->graph), ((tagBLOCK *)b)->succs);
    nb = ((tagFLOWGRAPH *)f->graph)->first->succs->sink;
    lab = nb->first->next;
    if (lab->kind != 0x1a) {
        tagSYM *ls = newlabel();
        lab = FgMakeLabelInBlock(ls, nb);
    }
    while (get_kind((tagBLOCK *)call->next) == 0x16)
        MoveBefore(call->next, call);
    {
        Tuple *j = MakeBranch(0x547, 0, lab, 0, 0, InsertBefore, call);
        ((int *)&state[0xdcbc])[0] = 0;
        if (*(int *)&state[0x1073c] != 0)
            PogoFgHandleTRE(call, 0, ((tagFLOWGRAPH *)f->graph)->first->next);
        Remove(call);
        FgAddArc(f, b, nb);
        (void)j;
        return 1;
    }
}
