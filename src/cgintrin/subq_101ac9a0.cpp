#include "cgintrin.h"

Tuple *FindNext(Tuple *, unsigned char);   // Tuple::FindNext
Tuple *Copy(Tuple *, TupleType);           // Tuple::Copy
Tuple *MakeInstr(unsigned, TupleFn, Tuple *, TupleType);
Tuple *AppendSrc(Tuple *, Tuple *);
Tuple *SzoRetypeLeaf(Tuple *, int);
void ItfKilledInRange(Tuple *, Tuple *, Tuple *);
int CmpLeafs(Tuple *, Tuple *);

// @ 0x101ac9a0 open 69% regalloc: frame 0xc vs 0x1c (the original keeps owner, found, srcs, t and pas in slots), t/srcs stay in registers here, and the opcode range test folds to one compare instead of the original's two 69%
void __fastcall CgiAddPrefetchWForLockCmpXchg(Tuple *t, Tuple **srcs)
{
    Tuple *found = 0;
    Tuple *owner = 0;
    Tuple *next = FindNext(t, 0x11);
    if (!next)
        return;
    if (*(int *)(next->field_38 + 4) == 0) {
        unsigned op = next->opcode;
        if (op != 0x54d) {
            if (op <= 0x5bb || op >= 0x71d)
                return;
            if (op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
                return;
        }
    }
    Tuple *mem = next->src;
    if (!mem->field_24)
        return;
    Tuple *pas = (Tuple *)mem->field_24;
    if (!pas)
        return;
    for (Tuple *p = t->prev; p; p = p->prev) {
        unsigned char kind = p->kind;
        if (kind == 0xe || kind == 0x11)
            break;
        if (kind == 0x1a) {
            if (!owner)
                return;
            break;
        }
        if (!(p->flags & 1))
            continue;
        for (Tuple *s = p->src; s; s = s->next) {
            if (s->kind != 6)
                continue;
            if (s->opcode != 0x4fe || !s->src || s->field_2c || *(int *)s->field_38)
                continue;
            if (CmpLeafs(s->src, srcs[0]))
                continue;
            found = s;
            owner = p;
        }
    }
    if (((*(unsigned short *)((char *)owner->field_2c + 0x47)) >> 2) & 1) {
        ItfKilledInRange(owner, t->prev, found->src);
        Tuple *copy = Copy(found, *(TupleType *)&g_103fa5dc);
        Tuple *leaf = SzoRetypeLeaf(copy, 0);
        Tuple *instr = MakeInstr(0x1dc, (TupleFn)sub_10111510, owner, *(TupleType *)&g_103fa5dc);
        AppendSrc(instr, leaf);
    }
}
