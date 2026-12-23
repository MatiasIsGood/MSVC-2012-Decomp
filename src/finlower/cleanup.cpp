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

static __forceinline Tuple *FindPrevKind(Tuple *p, int kind)
{
    while (p) {
        if (p->kind == kind)
            return p;
        p = p->prev;
    }
    return p;
}

// @ 0x10193c70 forced 0,1,2,3,6,7,4,5,9,11,10,12,14,13,15,16,8; shrinkwrap off; reg _body$1 edx; reg s15 ecx; spill k0x29e
void __fastcall LoFinalCleanupFunclet(tagFUNC *func)
{
    LoRegion *region = func->field_2c;
    if (region->field_4 == 5 || func->field_70 != 0x20 || (region->field_58 & 3))
        return;
    LoFuncBody *body = func->field_8;
    if (FindPrevKind(body->last->last, 0xe))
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
