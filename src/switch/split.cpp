// Splitting a switch's case list into smaller pieces.
#include "pool.h"

class Tuple;

struct casenode_st {
    casenode_st *next;      // +0
    casenode_st *prev;      // +4
    __int64 value;          // +8
    int f10;                // +10 low instruction index
    int f14;                // +14 high instruction index
    Tuple *t;               // +18
    int rest[11];           // +1c .. +47
};

struct tagPROBEINFO;

// The original rechecks the switch mode for each parameter lookup.
extern __declspec(thread) volatile int tls_dd08;
extern const unsigned Switch_Parameters[][4];

long __fastcall SwSplit(casenode_st *, long, long, unsigned __int64);
long __fastcall SwJumpTableSplit(casenode_st *, long, long, unsigned __int64);
casenode_st *__fastcall SwCaseIndex(casenode_st *, long);

// @ 0x10167470 open regalloc: the build keeps the node in esi and the index pointer in ecx; the original keeps them in edi and esi.
void __fastcall SwSplitList(casenode_st *node, long a2, long a3, unsigned __int64 a4,
                            casenode_st **out, long *indexOut)
{
    long r = SwSplit(node, a3, a2, a4);
    long k = r - 1;
    *indexOut = k;
    if (k == a3)
        *indexOut = a3 / 2;
    *out = SwCaseIndex(node, *indexOut);
}

// @ 0x101674b0 open 81% regalloc: speed on, a2 in ebx, previous in edx and SwJumpTableSplit dead=2,3 recover the 0x20 frame; TLS still uses eax instead of edx and the saved count is at -0x10 instead of -0x20
long __fastcall SwSplit(casenode_st *node, long a2, long a3, unsigned __int64 a4)
{
    if (tls_dd08 != 0)
        return SwJumpTableSplit(node, a2, a3, a4);

    __int64 first = node->value;
    __int64 previous = first;
    long splits = 1;
    long remaining = a2 - 1;
    casenode_st *p = node;
    while (remaining != 0) {
        p = p->next;
        unsigned gap = Switch_Parameters[tls_dd08 == 0][2];
        if (p->value - previous > gap &&
            remaining != 1 && 2 * p->value - previous <= p->next->value)
            break;
        __int64 span = (__int64)splits * Switch_Parameters[tls_dd08 == 0][2];
        if (span < p->value - first + 1)
            break;
        previous = p->value;
        ++splits;
        --remaining;
    }

    int limit = Switch_Parameters[tls_dd08 == 0][0];
    return splits <= limit ? a2 + 1 : splits + 1;
}
