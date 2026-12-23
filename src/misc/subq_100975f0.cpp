// misc.obj: mark parameters that are referenced and callees that are used.
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;    // 0x08
    char field_9[3];
    struct tagSYM *base;    // 0x0c
};
struct tagSSR {
    char field_0[0x20];
    unsigned long flags;    // 0x20
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;           // 0x1c
};
struct tagGRAPH {
    tagBLOCK *first;        // 0x00
};
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;        // 0x08
    char field_c[0xd8];
    unsigned long flags;    // 0xe4
};

extern __declspec(thread) char tls_0[];
void __fastcall MscClearParamUsedAttrib(Tuple *entry);
Tuple *__fastcall FindNext(Tuple *t, unsigned char kind);

// @ 0x100975f0 open 81%
void __fastcall MscTrackParameterAndFunctionUsage(tagFUNC *f)
{
    Tuple *entry;
    Tuple *t;

    if ((f->flags & 0x80000) == 0) {
        for (entry = f->graph->first->first; entry != 0 && entry->kind != 0x17; entry = entry->next)
            ;
        MscClearParamUsedAttrib(entry);
    }
    for (t = f->graph->first->first; t != 0; t = t->next) {
        if ((t->flags & 1) == 0 || t->kind == 0x17)
            continue;
        if (t->opcode == 0x579) {
            char *aux = *(char **)((char *)t + 0x3c);
            tagFUNC *inner = *(tagFUNC **)(aux + 4);
            MscTrackParameterAndFunctionUsage(*(tagFUNC **)((char *)inner + 0x34));
        }
        int inDst = 0;
        Tuple *l = t->src;
        for (;;) {
            if (l == 0) {
                if (inDst)
                    break;
                l = t->dst;
                inDst++;
                if (l == 0)
                    break;
            }
            tagSYM *sym = l->sym;
            if (l->kind == 1) {
                if (sym == 0 || sym->base->kind != 5) {
                    l = l->next;
                } else if (inDst == 1 && t->opcode == 0x577) {
                    l = l->next;
                    *(int *)(tls_0 + 0xf5e0) = 1;
                } else {
                    ((tagSSR *)sym->base->base)->flags |= 0x100;
                    l = l->next;
                }
            } else if (l->kind >= 2 && l->kind <= 6) {
                if (sym == 0 || sym->base->kind != 5) {
                    l = l->next;
                } else if (inDst == 1 && t->opcode == 0x577) {
                    l = l->next;
                    *(int *)(tls_0 + 0xf5e0) = 1;
                } else {
                    ((tagSSR *)sym->base->base)->flags |= 0x100;
                    l = l->next;
                }
            } else {
                l = l->next;
            }
        }
    }
}
