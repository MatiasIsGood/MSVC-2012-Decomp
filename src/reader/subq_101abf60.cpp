// A struct passed by value: copy it to a temp and pass its address.
#include "tuple.h"

struct tagSYM;
struct tagNODE;

struct tagSYMBase {
    char field_0[0x3f];
    unsigned char flags3f;      // 0x3f
};

// A symbol record as the reader sees it: the base record hangs off +4.
struct tagSSR {
    char field_0[4];
    tagSYMBase *base;           // +4
    char field_8[0x28];
    unsigned char alignCode;    // 0x30
};

struct tagNODE {
    char field_0[0xc];
    unsigned short flags6;      // 0xc
    char field_e[0x22];
    int field_30;               // 0x30
};

struct tagFUNC {
    char field_0[0x18];
    tagSYM **symtab;            // 0x18
};

extern const TupleType g_103ea4b0;

Tuple *__fastcall MakeUserAddr(tagSSR *addr);
void *__fastcall newnametab(tagSYM **symtab, int a, int size, int b, int c, int d, int e, int name);
Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                               void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
Tuple *__fastcall MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a, Tuple *b,
                            unsigned int n, unsigned char cc);
void __fastcall InsertListAfter(Tuple *where, Tuple *list);
void __fastcall InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
Tuple *__fastcall InsertAfterLeaf(Tuple *instr, Tuple *after, Tuple *leaf);
Tuple *__fastcall Copy(Tuple *t, int pool);
Tuple *__fastcall Init(unsigned long *p, int a, int b, Tuple *t);

// @ 0x101abf60 open 91% regalloc: the inlined byte compare of the cold name path, the Init argument arrangement (6 on the stack) and several register homes differ
Tuple *__fastcall RdrStrParam(tagFUNC *f, Tuple *call, unsigned long size, tagNODE *n)
{
    Tuple *addr;
    Tuple *asg;

    addr = MakeUserAddr((tagSSR *)newnametab(f->symtab, 6, size, 1, 0, 4, 0,
                                            (n->flags6 & 0x2000) ? n->field_30 : 0));
    ((tagSSR *)addr->sym)->base->flags3f |= 0x80;

    asg = MakeTmpUnary(0x50d, g_103ea4b0, addr, InsertListAfter, call->prev);
    InsertAfterLeaf(call, call->src, Copy(asg->dst, 0));

    call->dst->type = g_103ea4b0;
    Init(&size, 6, size < 0x1000 ? size : 0, call->dst);

    Tuple *ind = MakeIndir(0x4fe, *(TupleType *)&size, 0, 0, Copy(call->dst, 0), 0, 0,
                           ((tagSSR *)addr->sym)->alignCode);
    InsertListAfter(call, ind, 0);
    return ind;
}
