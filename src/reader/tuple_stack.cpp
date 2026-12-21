// build: /Oi
#include "tuple.h"
#include <string.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// RdrNewTupStack allocates seven words, including the two pending lists.
struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head, *tail;
    int field_c;
    Tuple *list;
    tagTUPSTACK *prelist, *postlist;
};
extern __declspec(thread) tagTUPSTACK *tls_108e8;
char *getmem(unsigned, unsigned);
Tuple *RdrTupStackGen(tagTUPSTACK *, Tuple *);
void RdrFreeTupStack(tagTUPSTACK *);

// @ 0x100be320 forced 0,1,3,2; frame align pad
tagTUPSTACK *RdrNewTupStack()
{
    tagTUPSTACK *stack;
    if (tls_108e8) {
        _ReadWriteBarrier(); // Test the free list in memory before loading its head.
        stack = tls_108e8;
        tls_108e8 = stack->next;
        Tuple *head = stack->head;
        memset(stack, 0, sizeof(*stack));
        stack->head = stack->tail = head;
    } else {
        stack = (tagTUPSTACK *)getmem(8, sizeof(tagTUPSTACK));
        stack->head = stack->tail = Tuple::MakeBlock();
    }
    return stack;
}

// @ 0x10113740 forced 0,2,4,1/3
Tuple *RdrTupStackPop(tagTUPSTACK **stack)
{
    tagTUPSTACK *s = *stack;
    Tuple *list = s->head->next;
    if (list)
        list->prev = 0;
    *stack = s->next;
    if (s->list)
        Tuple::FreeList(s->list);
    s->head->next = 0;
    s->tail = s->head;
    s->next = tls_108e8;
    tls_108e8 = s;
    return list;
}

// @ 0x10113480 open 96% frame: reserves 16 rather than 20 bytes and loads the old list before testing it
void RdrInsertPrelist(tagTUPSTACK *stack)
{
    Tuple *head = Tuple::MakeBlock();
    Tuple *tail = head;
    tagTUPSTACK *next;
    for (tagTUPSTACK *p = stack->prelist; p; p = next) {
        next = p->next;
        tail = RdrTupStackGen(p, tail);
        RdrFreeTupStack(p);
    }
    if (head->next) {
        if (stack->head->next)
            Tuple::InsertListAfter(tail, stack->head->next, 0);
        else
            stack->tail = tail;
        stack->head->next = head->next;
        stack->head->next->prev = 0;
    }
    stack->prelist = 0;
    Tuple::Free(head);
}

extern TupleType g_103ea4cc, g_103ea4bc;
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
TupleType type_aryth(TupleType, TupleType);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);

// @ 0x10164be0 open 92% frame: eight rather than twelve bytes and reloads the arithmetic type from its local rather than through eax
void RdrUnaryOp(tagTUPSTACK **stack, unsigned long opcode)
{
    TupleType type;
    tagTUPSTACK *s = *stack;
    Tuple *src = RdrTopStackDst(s, 0, g_103ea4cc);
    type = type_aryth(src->type, g_103ea4bc);
    RdrAddCvts(&src, type, &(*stack)->tail);
    (*stack)->tail = Tuple::MakeTmpUnary(opcode, src->type, src, Tuple::InsertListAfter, (*stack)->tail);
}

enum p1opcodes_e { Compare31 = 31, Compare32, Compare33, Compare34, Compare35 };
void RdrBinaryOp(tagTUPSTACK **, unsigned long, int);
struct ComparisonFlags {
    unsigned : 14;
    unsigned condition : 4;
};

// @ 0x10194c90 open 100% regalloc: forcing the stack reload to edx also puts the tail in edx instead of eax
void RdrCompareOps(tagTUPSTACK **stack, p1opcodes_e op)
{
    // The address passed to RdrBinaryOp is the upper word of an eight-byte frame.
    tagTUPSTACK *slots[2];
    tagTUPSTACK *&s = slots[1];
    s = *stack;
    unsigned char condition;
    switch (op) {
    case Compare31: condition = 2; break;
    case Compare32: condition = 1; break;
    case Compare33: condition = 4; break;
    case Compare34: condition = 6; break;
    case Compare35: condition = 3; break;
    default: condition = 5; break;
    }
    RdrBinaryOp(&s, 0x53d, 0);
    *stack = s;
    ((ComparisonFlags *)&s->tail->dst->operandFlags)->condition = condition;
}
