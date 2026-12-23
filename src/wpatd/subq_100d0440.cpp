// @ 0x100d0440 open 79% other: rebuilt from the 2005 source (wpatd.c) and the 17.00 listing; the SSA start-value loop, the global-access checks and the profile block placement still differ
#include "tuple.h"

struct tagSYM {
    TupleType type;            // 0
    char field_4[4];
    unsigned char kind;        // 8
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *base;              // c
    int field_10;              // 10
    char field_14[0x30];
    unsigned char field_44;    // 44
};
struct tagBESYMLIST {
    tagBESYMLIST *next;        // 0
    tagSYM *sym;               // 4
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;              // 1c
};
struct tagFG {
    tagBLOCK *block;           // 0
};
struct tagFUNC {
    char field_0[8];
    tagFG *fg;                 // 8
};
struct ConservativeSummary {
    char field_0[4];
    void *bv;                  // 4
};
extern ConservativeSummary *WpaModConservativeSummarySideEffect;
extern ConservativeSummary *WpaRefConservativeSummarySideEffect;
extern unsigned SymExtractOpcode[];
extern TupleType g_103fa150;
Tuple *GoptFindCopyInitValue(tagFUNC *, tagSYM *, TupleType, int);
int WpaSymIsGlobal(tagSYM *);
int WpaSymIsSafe(tagSYM *);
int WpaCallAccessUnaliasedGlobal(Tuple *, tagSYM *, void *, int);

void __fastcall WpaTDPrepareSSA(tagFUNC *f, tagBESYMLIST *list)
{
    tagBLOCK *b = f->fg->block;
    Tuple *entry;
    tagBESYMLIST *n;
    for (entry = b->first; entry && entry->kind != 0x17; entry = entry->next)
        ;
    for (n = list; n; n = n->next) {
        tagSYM *s = n->sym;
        Tuple *init;
        if (!(s->field_b & 0x80) || (init = GoptFindCopyInitValue(f, s, s->type, 0)) == 0) {
            Tuple *ins = Tuple::MakeExcept(0x577, s->type);
            ins->flags |= 1;
            Tuple *leaf = Tuple::MakeSym(SymExtractOpcode[s->kind], s->type, s);
            Tuple::AppendDst(ins, leaf);
            Tuple::InsertAfter(entry, ins);
            ins->dst->operandFlags |= 0x20000;
        } else {
            Tuple *leaf = Tuple::MakeSym(SymExtractOpcode[s->kind], s->type, s);
            Tuple::MakeUnary(0x510, s->type, leaf, init, Tuple::InsertAfter, entry);
        }
    }
    for (Tuple *t = b->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        for (int pass = 0; pass < 2; pass++) {
            for (Tuple *l = pass == 0 ? t->dst : t->src; l; l = l->next) {
                if (l->kind != 2)
                    continue;
                tagSYM *sym = l->sym;
                if (sym->field_44 & 4)
                    continue;
                tagSYM *base = sym->base;
                if (base->field_10)
                    continue;
                if (WpaSymIsGlobal(sym)) {
                    if (!WpaSymIsSafe(sym))
                        continue;
                    sym->field_44 |= 4;
                } else if (sym->kind == 4 || sym->kind == 5 || sym->kind == 3 || sym->kind == 6) {
                    if (!(sym->field_9 & 2) || !(sym->field_a & 0x80))
                        sym->field_44 |= 4;
                }
            }
        }
        if (t->opcode == 0x545) {
            for (n = list; n; n = n->next) {
                tagSYM *s = n->sym;
                tagSYM *ssr = (tagSYM *)s->base->field_4;
                if (!ssr || !(*(unsigned char *)((char *)ssr + 0x36) & 0x20))
                    continue;
                if (WpaCallAccessUnaliasedGlobal(t, s, WpaModConservativeSummarySideEffect->bv, 1)) {
                    Tuple *leaf = Tuple::MakeSym(SymExtractOpcode[s->kind], s->type, s);
                    Tuple::AppendDst(t, leaf);
                    leaf->operandFlags |= 0x20000;
                }
                if (WpaCallAccessUnaliasedGlobal(t, s, WpaRefConservativeSummarySideEffect->bv, 0)) {
                    Tuple *leaf = Tuple::MakeSym(SymExtractOpcode[s->kind], s->type, s);
                    Tuple::AppendSrc(t, leaf);
                    leaf->operandFlags |= 0x20000;
                }
            }
        }
    }
}
