// @ 0x1014a5a0 open 0% partial: 9827-byte function with a 12-parameter 2012 signature (tagILMAP*, tagTUPSTACK**, tagNODE*, int, tagFUNC*, int, tagSYMBOL*, int, tagRICHTYPE*, long, tagSYMBOL*); only the prologue and the first two guards are on disk, the body (and its 1486-byte cold area) needs a full 2005 reader.c adaptation that did not fit this session.
// reader.obj: read one function's tuples from the IL stream into tagFUNC.
#include "tuple.h"

struct tagNODE {
    char field_0[4];
    int field_4;              // 0x04
    char field_8[4];
    unsigned short field_c;   // 0x0c
};

struct tagTUPSTACK;
struct tagILMAP;
struct tagRICHTYPE;
struct tagSYMBOL;

// stack entry of the tuple reader
struct TupStack {
    char field_0[0x14];
    int field_14;             // 0x14
};

extern __declspec(thread) char tls_0[];

void __fastcall RdrFunction(tagILMAP *ilmap, tagTUPSTACK **pstk, tagNODE *n, int depth,
                            tagFUNC *f, int kind, tagSYMBOL *sym, int a8,
                            tagRICHTYPE *rt, long a10, tagSYMBOL *a11)
{
    TupStack *stack = *(TupStack **)pstk;
    (void)depth; (void)f; (void)kind; (void)sym; (void)a8;
    (void)rt; (void)a10; (void)a11; (void)ilmap;

    if (n->field_c & 0x1000)
        return;
    if (stack->field_14 != 0)
        return;
    *(int *)(tls_0 + 0xdcbc) = n->field_c;
}
