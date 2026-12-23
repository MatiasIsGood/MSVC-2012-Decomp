// @ 0x101a37f0 open 89% layout: profile-moved cold blocks; the original 8-aligns its frame (not reproduced) and several slow-path details are guessed from the 2005 source
// Merges "test x,c1 ; jne L ; test x,c2 ; jne L" chains into one test with the or'ed mask (peeps.obj).
#include "peeps.h"

extern const unsigned char TupCCInverse[];
void __fastcall PogoMdMergeBranches(Tuple *, Tuple *, int);
void __fastcall PogoTupInvertCBranch(Tuple *);
void __fastcall InvertCBranch(Tuple *);
void __fastcall ReplaceBranchTarget(Tuple *, Tuple *, int);
void __fastcall Remove(Tuple *);
void __fastcall RemoveBranch(Tuple *);

enum { OP_BRCC = 0xff, OP_TEST = 0x2a4 };

static __forceinline int IsInstr(Tuple *t)
{
    return t->flags & 1;
}

Tuple *__fastcall PpTestFold(Tuple *t, Tuple *next)
{
    Tuple *br = t->next;
    Tuple *br2;
    Tuple *t2;
    Tuple *mask;
    Tuple *firstTarget;
    int inverted = 0;

    if (br->opcode == OP_BRCC && ((br->condition & 0x1f) == 2 || (br->condition & 0x1f) == 1)
        && (mask = t->src->next)->kind == 7) {
        Tuple *scan = t->prev;
        for (;;) {
            for (br2 = scan; br2 != 0 && !IsInstr(br2); ) {
                if (br2->kind != 0x1a)
                    return next;
                scan = br2->prev;
                br2 = scan;
                break;
            }
            if (br2->opcode != OP_BRCC || (t2 = br2->prev, !IsInstr(t2)) || t2->opcode != OP_TEST)
                break;
            scan = t2->prev;
            if ((br2->condition & 0x1f) != 2)
                break;
            firstTarget = br->next;
            while (firstTarget && !IsInstr(firstTarget) && firstTarget->kind != 0x1b)
                firstTarget = firstTarget->next;
            if (!(firstTarget && !IsInstr(firstTarget) && firstTarget->kind == 0x1a))
                firstTarget = 0;
            if ((br->condition & 0x1f) == 2) {
                if ((Tuple *)br2->src->sym->field_18 != (Tuple *)br->src->sym->field_18)
                    return next;
            } else {
                if (TupCCInverse[br->condition & 0x1f] != 2)
                    return next;
                if (firstTarget == 0)
                    return next;
                if ((Tuple *)br2->src->sym->field_18 != firstTarget)
                    return next;
            }
            unsigned __int64 v;
            Tuple *m2 = t2->src;
            if (CmpLeafs(t2->src, t->src) == 0 && m2->kind == 7) {
                Tuple *cur;
                unsigned char ccA, ccB;
                v = *(unsigned __int64 *)&mask->field_28; *(unsigned __int64 *)&m2->field_28 |= v;
                for (cur = t->prev; cur != 0 && !IsInstr(cur); cur = cur->prev)
                    ;
                ccA = br->condition & 0x1f;
                ccB = cur->condition & 0x1f;
                if (ccB != ccA && ccB != TupCCInverse[ccA])
                    return next;
                Tuple *tgt = (Tuple *)cur->src->sym->field_18;
                if (tgt == (Tuple *)br->src->sym->field_18)
                    cur->condition = (cur->condition & 0xf0) | ccA;
                else {
                    if (tgt != firstTarget)
                        return next;
                    if (tls_1073c != 0)
                        PogoTupInvertCBranch(br);
                    InvertCBranch(br);
                    ReplaceBranchTarget(br, (Tuple *)br->src->sym->field_18, 0);
                    inverted = 1;
                }
                if (tls_1073c == 2) {
                    if (inverted)
                        PogoMdMergeBranches(cur, br, 1);
                    else
                        PogoMdMergeBranches(cur, br, 0);
                }
                if (next == br)
                    next = br->next;
                t->prev->next = t->next;
                t->next->prev = t->prev;
                Tuple::Free(t);
                Tuple::FreeList(br);
                br->src = 0;
                Remove(br);
                mask = m2;
                t = t2;
                br = br2;
            }
        }
    }
    return next;
}


