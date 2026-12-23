// Recognising and matching destructor calls.
#include "fgopt_internal.h"

// @ 0x10166c10 open other: too many instructions; source structure and register allocation differ
Tuple *__fastcall MatchDestructor(Tuple *t, Tuple *&out)
{
    if (t->opcode != 0x545)
        return 0;
    Tuple *p = t->prev;
    out = p;
    if (p->opcode == 0x50d)
        p = p->prev;
    else if (p->opcode != 0x591 || Tuple::GetCallFeSym(p) == 0)
        return 0;
    Tuple *s = (Tuple *)p->src;
    if (!s || !s->next)
        return 0;
    Tuple *n = s->next;
    if (((1u << n->kind) & 6) == 0 || n->field_24 == 0)
        return 0;
    Tuple *b = (Tuple *)((Tuple **)n->field_24)[0x18 / 4];
    if (!b) return 0;
    Tuple *c = (Tuple *)b->src;
    if (((Tuple *)c)->kind != 3)
        return 0;
    b = (Tuple *)((Tuple **)n->field_24)[0x18 / 4];
    c = (Tuple *)b->src;
    if (c->kind != 7) return 0;
    Tuple *d = n->next;
    if (!d) return 0;
    void *db = ((Tuple **)d->field_24)[0x18 / 4];
    Tuple *dc = (Tuple *)((Tuple **)db)[0x30 / 4];
    if (dc->kind != 7) return 0;
    d = d->next;
    if (!d) return 0;
    db = ((Tuple **)d->field_24)[0x18 / 4];
    dc = (Tuple *)((Tuple **)db)[0x30 / 4];
    return dc->kind == 4 ? t : 0;
}
