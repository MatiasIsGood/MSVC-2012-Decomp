// @ 0x10140f10 open 93% layout: the profiled hot/cold split and the chain's shared blocks differ
//
// MdmOptimizeVMInstr: folds a VM instruction that sets the flags into the
// branch that consumes them. t is one of the VM instructions (0x226/0x227/
// 0x22b..0x230). The walk forward finds the first instruction that reads the
// flags pseudo register; if something defines flags first, give up. The flags
// user must be a 0x27a followed by a chain of move-like tuples (0x13b/0x7e/
// 0x114), 0x278 and 2, whose operands must not interfere with the chain's
// destinations. A conditional branch is then rewritten: its condition code is
// changed, the chain tuples are moved, and a new label plus branch replace the
// branch's target.
#include "tuple.h"

struct tagSYMBOL;
struct tagBLOCK;

extern __declspec(thread) int tls_index;
extern __declspec(thread) char *tls_113f4;
extern __declspec(thread) void *tls_dccc;

tagSYMBOL *__fastcall newlabel();
void __fastcall CCPChangeCC(Tuple *t, unsigned char cc);
unsigned char __fastcall FgLabelHasFallThrough(Tuple *label);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

static __forceinline int IsMov(Tuple *t)
{
    return t->opcode == 0x13b || t->opcode == 0x7e || t->opcode == 0x114;
}

int __fastcall MdmOptimizeVMInstr(Tuple *t)
{
    unsigned op = t->opcode;
    if (op < 0x226)
        return 0;
    if (op > 0x227 && op - 0x22b > 5)
        return 0;

    tagSYM *flags = (tagSYM *)((char *)tls_113f4 + 0x89e4);
    Tuple *p = t->next;
    for (;; p = p->next) {
        if (!(p->flags & 1))
            return 0;
        if (Tuple::FindSrcRegInterf(p, flags))
            break;
        if (Tuple::FindDstRegInterf(p, flags))
            return 0;
    }
    if (p->opcode != 0x27a)
        return 0;

    Tuple *a = p->next;
    Tuple *mid;
    Tuple *r;
    for (;;) {
        if (IsMov(a)) {
            for (Tuple *d = p->dst; d; d = d->next)
                if (ItfPartialInterf(p->dst, d))
                    return 0;
            a = a->next;
            continue;
        }
        if (a->opcode != 0x278)
            return 0;
        mid = a->next;
        for (;;) {
            if (IsMov(mid)) {
                for (Tuple *d = mid->dst; d; d = d->next)
                    if (ItfPartialInterf(p->dst, d) || ItfPartialInterf(a->dst, d))
                        return 0;
                mid = mid->next;
                continue;
            }
            if (mid->opcode != 2)
                return 0;
            r = mid->next;
            while (IsMov(r)) {
                for (Tuple *d = r->dst; d; d = d->next)
                    if (ItfPartialInterf(p->dst, d) || ItfPartialInterf(a->dst, d) ||
                        ItfPartialInterf(r->dst, d))
                        return 0;
                r = r->next;
            }
            break;
        }
        break;
    }

    if (mid->kind != 0x11)
        return 0;
    op = mid->opcode;
    if (mid->field_3c == 0 && op != 0x54d &&
        (op <= 0x5bb || op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae ||
         op == 0x6af))
        return 0;

    switch (mid->condition & 0x1f) {
    case 1:
        CCPChangeCC(mid, 8);
        Tuple::MoveAfter(mid, a);
        break;
    case 2:
    case 4:
        r = (Tuple *)*(void **)((char *)*(void **)((char *)mid->src + 0x24) + 0x37);
        if (!r)
            return 0;
        CCPChangeCC(mid, 9);
        if (r->src->next || FgLabelHasFallThrough(r)) {
            for (Tuple *d = r; d; d = d->next)
                if (ItfPartialInterf(p->dst, d) || ItfPartialInterf(a->dst, d))
                    return 0;
        }
        do {
            r = r->next;
        } while (r->kind == 0x1a);
        Tuple::MoveBefore(r, a);
        break;
    default:
        return 0;
    }

    Tuple::MoveAfter(a, mid);

    tagFUNC *func = (tagFUNC *)tls_dccc;
    void *blk = *(void **)((char *)func + 8);
    void *instr = *(void **)((char *)blk + 4);
    Tuple *prev = Tuple::FindPrev(*(Tuple **)((char *)instr + 0x20), 0x18);
    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple::InsertBefore(prev, label);
    Tuple::MoveAfter(label, a);
    Tuple::MoveAfter(a, mid);
    Tuple::MakeBranch(0x103, 0, r, 0, 0, Tuple::InsertAfter, mid);
    Tuple::ReplaceBranchTarget(mid, label, 0);
    return 1;
}
