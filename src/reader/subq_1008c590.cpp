// RdrOpEq (reader.obj): a op= b: evaluate the lvalue once, then assign (lhs op rhs) to it.
#include "tuple.h"

struct tagTUPSTACK {
    tagTUPSTACK *next;      // +0
    void *held;             // +4
    Tuple *top;             // +8
    int flags;              // +0xc
};
struct tagSYM {
    int field_0;            // 0
    int field_4;            // 4
    unsigned char kind;     // +8
    unsigned char pad_9[3];
    int field_c;            // 0xc
    int field_10;           // 0x10
    int field_14;           // 0x14
    int def;                // +0x18
};
struct tagNODE {
    int field_0;
    unsigned field_4;       // 4
    char field_8[4];
    unsigned short field_c; // 0xc
    int field_10;           // 0x10
    char field_14[0x1c];
    unsigned char field_30; // 0x30
};

extern TupleType g_103ea4cc, g_103ea4bc;
extern int g_103ea4cc_value;

Tuple *RdrRegenTupVal(tagTUPSTACK *s);
void RdrTupStackPush(tagTUPSTACK **stack, Tuple *list);
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
void RdrExtract(tagTUPSTACK *, int, TupleType, unsigned short, int, unsigned char);
void RdrBinaryOp(tagTUPSTACK **, unsigned long, int);
void RdrAssign(tagTUPSTACK **, tagNODE *);
Tuple *CopyList(Tuple *);
Tuple *Copy(Tuple *t, int pool);
void Free(Tuple *t);
void *__fastcall allshl(unsigned long count, unsigned long low, unsigned long high);

// @ 0x1008c590 open 38% partial: the hot path follows the 2005 source with the 2012 helpers, but the 367-byte cold shift/copy path (allshl, MakeTmpBinary 0x530, Copy/Free) is not reconstructed and the TUPSTACK list surgery is approximated 38%
void __fastcall RdrOpEq(tagTUPSTACK **pstk, unsigned long op, tagNODE *n)
{
    tagTUPSTACK *s = *pstk;
    tagTUPSTACK *top = s->next;
    *pstk = top;
    Tuple *rhs = RdrRegenTupVal(top);
    RdrTupStackPush(pstk, rhs);
    if (top->flags & 4) {
        (*pstk)->flags = top->flags;
        if ((*pstk)->held != 0)
            (*pstk)->held = CopyList((Tuple *)top->held);
    }
    top = *pstk;
    *pstk = top->next;
    RdrExtract(*pstk, n->field_10, *(TupleType *)&n->field_4, n->field_c, n->field_4, n->field_30);
    if ((n->field_4 & 0x1f000) == 0x2000)
        g_103ea4cc_value = n->field_10;
    Tuple *lhs = RdrTopStackDst(*pstk, 0, g_103ea4cc);
    *pstk = (*pstk)->next;
    Tuple *lhs2 = RdrTopStackDst(*pstk, 0, g_103ea4cc);
    Tuple::InsertListAfter((*pstk)->next->top, lhs, 0);
    (*pstk)->next->top = lhs;
    Tuple::InsertListAfter((*pstk)->top, lhs2, 0);
    (*pstk)->top = lhs2;
    RdrBinaryOp(pstk, op, 0);
    RdrAssign(pstk, n);
    (*pstk)->flags |= 0x40;
}
