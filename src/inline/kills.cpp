// Expression motion and instruction kill/reference analysis.
#include "fleet/tuple_s012.h"
#include "accessors.h"

CHECKED_READ(field_24)
CHECKED_READ(kind)

extern void __fastcall Unlink(Tuple *t);
extern void __fastcall InsertBefore(Tuple *where, Tuple *t);
extern Tuple *__fastcall MoveExprTuple(Tuple *a, Tuple *b);
extern int __fastcall InstrKills(Tuple *a, Tuple *b);
extern int __fastcall RecursiveInstrKills(Tuple *a, Tuple *b);

// @ 0x100b8d10 open regalloc: whole body present; the build recomputes the src list head where the original keeps it in a spilled slot
Tuple *__fastcall MoveExpr(Tuple *t, int delta)
{
    if (t->opcode == 0x552)
        return t;
    Tuple *anchor = t;
    Tuple *e = t->src;
    while (e) {
        if (((1u << e->kind) & 6) != 0) {
            Tuple *x = (Tuple *)e->field_24;
            Tuple *c = x ? *(Tuple **)((char *)x + 0x18) : 0;
            if (c) {
                Unlink(c);
                *(short *)((char *)c + 0x24) += (short)delta;
                InsertBefore(anchor, c);
                t = MoveExpr(c, delta);
                e = t->src;
                continue;
            }
        }
        e = e->next;
    }
    if (e) {
        Tuple *p = *(Tuple **)((char *)t->src + 0);
        t = MoveExprTuple(p, t);
    }
    return t;
}

// @ 0x10197df0 open 65% layout: whole body present; the range-overlap and source-list probes live in the original's cold area
int __fastcall InstrKillsOrRefs(Tuple *a, Tuple *b)
{
    if (Read_kind(b) != 2)
        return 0;
    Tuple *sym = (Tuple *)Read_field_24(b);
    unsigned char ak = Read_kind(a);
    if (ak == 0xe || ak == 0x12)
        return 1;
    Tuple *c = a->dst;
    if (!c)
        c = a->src;
    while (c) {
        unsigned char k = Read_kind(c);
        if (k == 2) {
            Tuple *d = (Tuple *)Read_field_24(c);
            if (*(unsigned char *)((char *)d + 9) & 2)
                return 1;
            unsigned char q = *(unsigned char *)((char *)d + 8);
            if (q == 3 || q == 4 || q == 5 || q == 6)
                return 1;
        }
        c = c->next;
    }
    c = a->dst;
    if (!c)
        c = a->src;
    while (c) {
        unsigned char k = Read_kind(c);
        if (k == 2) {
            Tuple *d = (Tuple *)Read_field_24(c);
            if (((Tuple *)Read_field_24(d)) == sym) {
                if (d == sym)
                    return 1;
                long s1 = (long)((Tuple *)Read_field_24(sym)) + *(long *)((char *)sym + 0x28);
                if (*(long *)((char *)d + 0x28) >= s1)
                    return 1;
                long s2 = (long)((Tuple *)Read_field_24(d)) + *(long *)((char *)d + 0x28);
                if (*(long *)((char *)sym + 0x28) >= s2)
                    return 1;
            }
            unsigned char q = *(unsigned char *)((char *)sym + 8);
            if (q == 3 || q == 4 || q == 5 || q == 6)
                return 0;
        }
        c = c->next;
    }
    return 0;
}

// @ 0x100bb0d0 open regalloc: whole body present; the build holds the walkers in esi/edi in the opposite order
int __fastcall RecursiveInstrKills(Tuple *t, Tuple *b)
{
    Tuple *e = *(Tuple **)((char *)((Tuple *)b->field_24) + 0x18);
    unsigned char k = e->kind;
    if (k == 0xe || k == 0x12)
        e = e->src;
    while (e) {
        if (InstrKills(t, e))
            return 1;
        if (((1u << e->kind) & 6) == 0)
            break;
        Tuple *x = (Tuple *)e->field_24;
        if (!*(void **)((char *)x + 0x18))
            break;
        return RecursiveInstrKills(t, e);
    }
    if (t->kind == 0xe || t->kind == 0x12)
        return 0;
    Tuple *c = t->dst;
    while (c) {
        unsigned char q = c->kind;
        if (q == 2 || q == 6) {
            Tuple *d = (Tuple *)c->field_24;
            if (!*(void **)((char *)d + 9)) {
                unsigned char r = *(unsigned char *)((char *)d + 8);
                if (r == 3 || r == 4)
                    return 1;
            }
        }
        c = c->next;
    }
    return 0;
}
