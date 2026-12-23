// @ 0x10167070 open 72% regalloc: frame is 0x10 vs the original's 0x14 (it spills the a/b parameters at entry); block order is profile-split
// MergePath: merges a pair of tuple paths (fgopt.obj). Reconstructed from the listing.
#include "fgopt_local.h"

extern int g_103e7358;
#pragma pack(push, 1)
struct TreeField3f { char pad[0x3f]; int value; };
#pragma pack(pop)

void __fastcall MergePath(Tuple *a, Tuple *b, int n, bool flag)
{
    Tuple *x = a, *y = b;
    bool merged = false;
    if (n > 0) {
        do {
            x = Tuple::FindPrevOpcode(x, 0x591);
            y = Tuple::FindPrevOpcode(y, 0x591);
            Tuple *p = x->prev;
            if (p->opcode == 0x581) {
                y = y->prev;
                x = p;
                if (x->prev->opcode == 0x590) {
                    merged = true;
                    break;
                }
            }
        } while (--n);
    }
    if (merged)
        ;
    else if (x->prev->opcode == 0x57b && x->prev->prev->opcode == 0x5a7
        && y->prev->opcode == 0x57b && y->prev->prev->opcode == 0x5a7) {
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple::InsertBefore(y->prev->prev, label);
        Tuple *br = Tuple::MakeBranch(0x547, 0, label, 0, 0, Tuple::InsertBefore, x);
        if (flag) {
            Tuple *p = a->next;
            Tuple *q = b->next;
            Tuple *src = p->src;
            unsigned type = src->bits & 0x1f000;
            if (type != 0x6000 && type != 0x7000) {
                Tuple::MakeUnary(0x510, type, q->src, (Tuple *)p->bits, Tuple::InsertBefore, br);
                Tuple *t = Tuple::MakePragma(0x5a7);
                Tuple::InsertAfter(br, t);
                t = Tuple::MakePragma(0x5a8);
                Tuple::InsertAfter(q, t);
            }
        } else {
            Tuple *t = x;
            x = x->prev;
            bool d = !flag;
            if (d) {
                Tuple::MoveBefore(y, t);
                y = y->prev;
            }
        }
    }
    if (((TreeField3f *)x->field_2c)->value == 1) {
        Tuple *s = x->src;
        Tuple *p = (Tuple *)s->bits;
        if (p) {
            if (p->prev->opcode == 0x510) {
                Tuple *q = Tuple::FindNextOpcode(s, 0x528);
                if (q) {
                    if (Tuple::CmpLeafs(p->prev->dst, q->src) == 0) {
                        p = p->prev;
                        q = Tuple::FindNextOpcode(y, 0x528);
                        Tuple::ReplaceDst(p, q->src);
                    }
                }
            } else if (p->prev->opcode == 0x525) {
                unsigned v = p->prev->src->bits & 0xfff;
                Tuple *c = Tuple::MakeIntConst(g_103e7358, v);
                Tuple::MakeMbUnary(0x525, x->bits, p->src, c, Tuple::InsertBefore, y);
            }
        }
    }
}
