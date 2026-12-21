// Building and measuring the list of cases of a switch.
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

struct tagPROBEINFO;

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_dcf4;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern unsigned g_10016368;
extern unsigned Switch_Parameters[];

Tuple *__fastcall MakeCaseListNext(Tuple *, Tuple *, long, long, long);
void __fastcall PogoAnnotateCase(long, long, long, long, long, long);
int __fastcall InDPStubProcessing();
unsigned long __fastcall SwMdJumpTableSize(long, unsigned long, unsigned int);
unsigned long __fastcall SwMdLinearSearchSize(casenode_st *, int);

// @ 0x10048120 open layout: the loop over nodes and the PogoAnnotateCase call live in cold blocks that need proving.
void __fastcall SwMakeCaseList(Tuple *t, casenode_st *node, long count)
{
    if (!node || !count)
        return;
    casenode_st *p = node;
    long left = count - 1;
    do {
        MakeCaseListNext(t, p->t, p->f10, p->f8, t->f40);
        if (tls_1073c == 2)
            PogoAnnotateCase(p->f28, p->f24, p->f2c, p->f20, p->f30, p->f34);
        if (p == node)
            break;
        p = p->next;
    } while (left-- > 0);
}

// @ 0x10165830 forced 0,1,2,4,5,14,15,3,6/7,8,9,13,10,11,12
int __fastcall SwNoDefault(casenode_st *node)
{
    if (!tls_dcf4 || FWvmSafe.value)
        return 0;
    Tuple *p = node->t->next;
    if (tls_1073c == 1)
        p = p->next;
    if (!p || p->opcode != 0x58d)
        return 0;
    for (p = (Tuple *)p->f3c; p; p = p->next) {
        if (p->opcode == 0x58e) {
            Tuple *c = (Tuple *)p->f30;
            if (c->kind == 7 && !c->value)
                return 1;
        }
    }
    return 0;
}

// @ 0x10165ad0 open schedule: the running total and the 64-bit range subtraction are ordered differently in the build.
void __fastcall SwNumCases(casenode_st *node, long count, unsigned long *total,
                            unsigned __int64 *range, unsigned long *piece, unsigned int *singles)
{
    casenode_st *p = node;
    if (!p)
        return;
    p->t->f24 = 0;
    casenode_st *cur = p->next;
    if (!cur) {
        *total = 0;
        *range = 0;
        *piece = 0;
        *singles = 0;
        unsigned __int64 first;
        first = ((unsigned __int64)p->fc << 32) | (unsigned)p->f8;
        *range = first;
        return;
    }
    unsigned __int64 first = ((unsigned __int64)p->fc << 32) | (unsigned)p->f8;
    *range = first;
    *total = 0;
    *piece = 0;
    *singles = 0;
    long left = count;
    while (left != 0 && cur != 0) {
        *total += (unsigned)(cur->f10 - cur->f8 + 1);
        ++*piece;
        if (cur->f10 == cur->f8 && cur->f14 == cur->fc) {
            Tuple *t = cur->t;
            if (!t->f24) {
                ++*singles;
                t->f24 = 1;
            }
        }
        cur = cur->next;
        --left;
    }
    unsigned __int64 last = ((unsigned __int64)cur->f14 << 32) | (unsigned)cur->f10;
    *range = last - *range;
    p->t->f24 = 0;
}

// @ 0x10165a40 open layout: the comparison of the two size estimates sits in a cold block that needs proving.
int __fastcall SwSelectType(casenode_st *node, unsigned __int64 a2, unsigned long a3,
                            long a4, unsigned int a5, Tuple *t)
{
    if (InDPStubProcessing())
        return 1;
    int kind = (tls_dd08 == 0) ? 0 : 1;
    if (a3 >= Switch_Parameters[kind])
        return 0;
    unsigned short w = (unsigned short)t->f10 & 0xfff;
    if (w > 8)
        return 0;
    if (tls_dd08 == 0) {
        if (a2 > (unsigned long)a4 && (unsigned long)a4 < 0xff)
            return 1;
        return 0;
    }
    if (a2 <= (unsigned long)a4 || (unsigned long)a4 >= 0xff)
        return 2;
    return 1;
}
