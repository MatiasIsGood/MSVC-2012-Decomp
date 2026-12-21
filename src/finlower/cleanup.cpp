// build: ltcg
// Final-lowering cleanup of the funclet list (finlower.obj).
#include "tuple.h"

struct LoRegion { char pad[4]; int field_4; char pad8[0x50]; unsigned char field_58; };
struct LoBlock { char pad[0x1c]; Tuple *first; Tuple *last; };
struct LoFuncBody { LoBlock *first; LoBlock *last; };
struct tagFUNC {
    char pad[8];
    LoFuncBody *field_8;
    char pad_c[0x20];
    LoRegion *field_2c;
    char pad_30[0x40];
    int field_70;
};

// As in tuple/list_edits.cpp: the whole-program link drops Remove's unused second argument.
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x10193c70 open 93% layout: counts entry=1000 bi@13.0=0:0:0 fill; speed off; shrinkwrap off; reg body edx; reg p ecx; spill k0x29e recover the scans but the break bypasses the final test ecx,ecx
void __fastcall LoFinalCleanupFunclet(tagFUNC *func)
{
    LoRegion *region = func->field_2c;
    if (region->field_4 == 5 || func->field_70 != 0x20 || (region->field_58 & 3))
        return;
    LoFuncBody *body = func->field_8;
    Tuple *p;
    for (p = body->last->last; p; p = p->prev)
        if (p->kind == 0xe)
            break;
    if (p)
        return;
    // The funclet's entry: the tuple of opcode 0x29e and the one before it.
    Tuple *t = body->first->first;
    while (t->opcode != 0x29e)
        t = t->next;
    Tuple::Remove(t->prev, 0);
    Tuple::Remove(t, 0);
    // Its exit: the last tuple of opcode 3 and the one after it.
    Tuple *u = func->field_8->last->last;
    while (u->opcode != 3)
        u = u->prev;
    Tuple::Remove(u->next, 0);
    Tuple::Remove(u, 0);
    func->field_70 = 0;
}
