// @ 0x10165660 open 72% regalloc: reconstructed from the 2005 source (MSVC-2005-Decomp/c2/switch.c:331) with the 2012 opcodes/fields mapped from the listing (0x2c7->0x54e, 0x2ef->0x58d, 0x2f0->0x58e, 0x2f1->0x58f, TK_BRANCH->0x11, TK_EHINSTR->0x14, TK_ICONST->7, PogoFlag==2 -> tls_1073c==2 with PogoSwCombineCase calls); jump-free restructure required by the repo rules differs from the original's flow, registers differ throughout, and the profiled cold pieces are laid out inline here
// Tidying the case list: merge adjacent cases that go to the same place (or whose target is unreachable)
// and return the new number of ranges - 1 (switch.obj).
#include "pool.h"

class Tuple;

struct casenode_st {
    casenode_st *next;      // +0
    casenode_st *prev;      // +4
    int f8;                 // +8
    int fc;                 // +c
    int f10;                // +10
    int f14;                // +14
    Tuple *t;               // +18
    int f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40, f44;
};

class Tuple {
public:
    void *vtable;           // +0
    Tuple *next;            // +4
    int opcode;             // +8
    unsigned char kind;     // +c
    unsigned char flags;    // +d
    unsigned char field_e;  // +e
    unsigned char condition;// +f
    int f10, f14, f18, f1c, f20, f24;
    union {
        struct { int f28, f2c; };
        __int64 value;
    };
    int f30, f34, f38, f3c, f40;
};

class TupleType {
public:
    unsigned bits;
};

struct tagPROBEINFO;

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_dcf4;
extern int FWvmSafe;

Tuple *__fastcall FindNextInstr(Tuple *);
void __fastcall Remove(Tuple *);
void __fastcall PogoSwCombineCase(casenode_st *, casenode_st *, int);

static __forceinline int IsCCBranch(unsigned long op)
{
    if (op == 0x54d)
        return 0;
    if (op <= 0x5bb)
        return 1;
    if (op >= 0x71d)
        return 1;
    return op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

long __fastcall SwTidyCases(casenode_st *head, int copy)
{
    casenode_st *c = head;
    Tuple *headT = head->t;
    Tuple *first = FindNextInstr(headT);
    Tuple *b;
    long defLabel = 0;
    int idx = -1;

    while (first != 0 && first->opcode == 0x54e)
        first = FindNextInstr(first);
    if (first != 0 && first->kind == 0x11 && first->f3c == 0 && IsCCBranch(first->opcode))
        defLabel = ((Tuple *)first->f30)->f24;

    for (;;) {
        casenode_st *n = c->next;
        Tuple *t;

        idx++;
        if (n == 0)
            return idx - 1;
        t = FindNextInstr(n->t);
        if (t != 0 && t->kind == 0x14 && t->opcode == 0x58f && ((Tuple *)t->f28)->f14 == 5)
            t = FindNextInstr(t->next);
        b = t;
        if (tls_dcf4 && !FWvmSafe && t != 0 && t->opcode == 0x58d) {
            Tuple *a;
            for (a = (Tuple *)t->f3c; a != 0; a = a->next) {
                Tuple *k = (Tuple *)a->f28;
                if (a->opcode == 0x58e && k->kind == 7 && !k->value) {
                    if (tls_1073c == 2) {
                        if (n->f20 || n->f28)
                            PogoSwCombineCase(n, n->next, 2);
                    }
                    c->next = n->next;
                    idx--;
                    n = c;
                    break;
                }
            }
        }
        if (n->t == headT
            || (b->kind == 0x11 && b->f3c == 0 && IsCCBranch(b->opcode)
                && (((Tuple *)b->f30)->f24 == headT->f2c || (defLabel != 0 && ((Tuple *)b->f30)->f24 == defLabel)))) {
            if (tls_1073c == 2) {
                casenode_st *p;
                for (p = c; p != 0; p = p->prev)
                    p->f20 += n->f20;
                if (n->next != 0)
                    n->next->prev = n->prev;
            }
            c->next = n->next;
            idx--;
            n = c;
        } else if (copy != 0 && n->next != 0 && c->t == n->t && c->f10 + 1 == n->next->f8) {
            casenode_st *nn = n->next;
            if (tls_1073c == 2) {
                PogoSwCombineCase(n, nn, 1);
                if (nn->next != 0)
                    nn->next->prev = nn->prev;
            }
            n->f10 = nn->f10;
            n->f14 = nn->f14;
            n->next = nn->next;
            idx--;
            n = c;
        } else {
            n->prev = c;
            c = n;
        }
        if (c == 0)
            return idx;
    }
}
