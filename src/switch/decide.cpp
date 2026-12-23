// Deciding how to lower a switch: jump table versus linear search.
#include "pool.h"

class Tuple;

struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    int f8, fc, f10, f14;
    Tuple *t;
    int rest[11];
};

struct tagSYM;

extern __declspec(thread) int tls_dd08;

unsigned long __fastcall SwMdJumpTableSize(long, unsigned long, unsigned int);
unsigned long __fastcall SwMdLinearSearchSize(casenode_st *, int);

// @ 0x101e6490 open other: long chain of FindNextInstr checks not yet reconstructed
int __fastcall SwNoDefPossibleCollapseCount(casenode_st *node, Tuple *t)
{
    return 0;
}
