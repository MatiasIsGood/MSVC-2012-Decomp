// Emitting a switch as a decision tree or a linear sequence of comparisons.
#include "pool.h"

class Tuple;

struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    int f8, fc, f10, f14;
    Tuple *t;
    int f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40, f44;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    int f10, f14, f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40;
    int rest[4];
};

class TupleType {
public:
    unsigned bits;
};

struct tagPROBEINFO;

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_1073c;
extern unsigned g_10016368;

int __fastcall funcnewlabel(long);
Tuple *__fastcall MakeLabel(int);
Tuple *__fastcall MakeIntConst(TupleType, __int64);
Tuple *__fastcall MakeTmpCompare(unsigned, TupleType, Tuple *, Tuple *,
                                 void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeBranch(unsigned, Tuple *, Tuple *, void *, int);
void __fastcall InsertListAfter(Tuple *, Tuple *, int);
void __fastcall InsertAfter2(Tuple *, Tuple *);
void __fastcall PogoSetSwitchBranchInfo(Tuple *);
void __fastcall PogoAnnotateValueBranch(Tuple *, long, long, long, long);
int __fastcall SwMdDoCmpAsSub(casenode_st *, TupleType);
long __fastcall SmdSwitchSizeOpt(casenode_st *, long);
Tuple *__fastcall MakeSwitch(TupleType, long, long, void *, void *, Tuple *);
Tuple *__fastcall PogoAnnotateValueOpFromPool(Tuple *, long, long, long, long);
void __fastcall SwMakeCaseList(Tuple *, casenode_st *, long);

#define INSERT InsertAfter2

// @ 0x10164fd0 open other: the long sequence of bound comparisons and MakeSwitch calls needs exact reconstruction.
Tuple *__fastcall SwLinearSearch(casenode_st *node, Tuple *t, long a3, Tuple *a4, Tuple *a5,
                                 __int64 a6, __int64 a7)
{
    TupleType type;
    type.bits = (unsigned)a5->f10;
    long v = (long)a7 - 1;
    long hi = (long)(a6 >> 32);
    long lo = (long)a6;

    if (!SwMdDoCmpAsSub(node, type)) {
        SmdSwitchSizeOpt(node, v);
    }

    Tuple *result = 0;
    Tuple *cur = t;
    for (casenode_st *p = node; p != 0; p = p->next) {
        if (p->f10 == p->f8 && p->f14 == p->fc) {
            Tuple *c = MakeIntConst(type, p->f8);
            Tuple *cmp = MakeTmpCompare(0x53d, type, a5, c, INSERT, a5);
            result = MakeBranch(0x546, cmp, (Tuple *)p->t, INSERT, 0);
        } else {
            TupleType upper;
            upper.bits = (unsigned)a5->f10;
            Tuple *c1 = MakeIntConst(upper, p->fc);
            Tuple *cmp = MakeTmpCompare(0x53d, upper, a5, c1, INSERT, a5);
            Tuple *b1 = MakeBranch(0x546, cmp, (Tuple *)p->t, INSERT, 0);
            Tuple *c2 = MakeIntConst(upper, p->f8);
            Tuple *cmp2 = MakeTmpCompare(0x53d, upper, a5, c2, INSERT, a5);
            result = MakeBranch(0x546, cmp2, b1, INSERT, 0);
        }
        if (tls_1073c != 0) {
            if (tls_1073c == 1)
                PogoSetSwitchBranchInfo(result);
            else
                PogoAnnotateValueBranch(result, p->f20, p->f24, p->f28, p->f2c);
        }
        cur = result;
    }

    Tuple *sw = MakeSwitch(type, lo, hi, a4, a5, cur);
    sw->kind |= 1;
    SwMakeCaseList(sw, node, (long)a7);
    if (tls_1073c == 2) {
        Tuple *op = PogoAnnotateValueOpFromPool(sw, 0, a3, hi, lo);
        op->f20 = 1;
        op->next = a4;
    }
    return result ? result : MakeBranch(0x547, 0, 0, INSERT, 0);
}
