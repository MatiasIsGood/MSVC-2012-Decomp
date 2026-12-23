// @ 0x10104330 open 8% partial: entry blocks (funclet registers, containing region, first tuple
// walk) transcribed; the funclet issue handling in the cold area is not reconstructed
#include "regions.h"

extern TupleType g_103fa848;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;

tagREGION *RgnFindContainingKind(tagREGION *, int);
Tuple *FindNext(Tuple *, unsigned char);
Tuple *FindNextOpcode(Tuple *, unsigned long);
void Volatilize(Tuple *);

// walk) transcribed; the funclet issue handling in the cold area is not reconstructed
void __fastcall RgnMdHandleFuncletIssues(tagREGION *region, tagFUNC *f)
{
    tagFUNC *funclet = (tagFUNC *)region->funclet;
    Tuple *first = funclet->graph->first->marker;
    Tuple *phys = 0;
    Tuple *reg = Tuple::MakePhysReg(*(unsigned *)(*(char **)((char *)first + 0x80) + 0x20), g_103fa848);
    if (*(void **)((char *)first + 0x80) != *(void **)((char *)first + 0x84))
        phys = Tuple::MakePhysReg(*(unsigned *)(*(char **)((char *)first + 0x84) + 0x20), g_103fa848);

    tagREGION *rg = RgnFindContainingKind(region, 2);
    if (!rg)
        rg = f->region;

    Tuple *p = FindNext(first, 0x17);
    unsigned count = p->line;
    tls_dcbc = count;
    if (count == 0) {
        Tuple *leave = FindNextOpcode(p, 0x595);
        if (leave && p->next != leave)
            leave = p->next;
        if (region->flags & 3)
            return;
    }
}
