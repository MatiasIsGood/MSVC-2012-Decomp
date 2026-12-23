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

int __fastcall RecursiveInstrKills(Tuple *t, Tuple *b);
