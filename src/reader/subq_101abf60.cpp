// RdrStrParam from reader.obj: builds the address and the indirection for a struct
// parameter passed by value (2005: c2/reader.c line 5251).
#include "pool.h"

struct tagSYMTAB;
enum tagMEMPOOL { MEMPOOL_0 = 0 };
struct tagSSR { char field_0[0x3f]; unsigned char field_3f; };
struct tagSYM { int field_0; tagSSR *field_4; char field_8[0x28]; unsigned char field_30; };
struct tagNODE;
struct tagFUNC;
class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    void Init(int, unsigned, Tuple *);
};

class Tuple {
public:
    void *field_0;                  // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    int line;                       // 0x20
    union { tagSYM *sym; unsigned char size; };              // 0x24
    union { int field_28; tagSYM *reg; };                    // 0x28
    union { int field_2c; tagSYM *indirect; };               // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *,
                               void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *,
                            unsigned, unsigned char);
    static Tuple *Copy(Tuple *, int);
    static Tuple *InsertAfterLeaf(Tuple *, Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
};

struct tagSYMBOL {
    char field_0[4];
    tagSYM *field_4;                // 0x04
    char field_8[0x28];
    unsigned char field_30;         // 0x30
    char field_31[0xe];
    unsigned char field_3f;         // 0x3f
};
struct tagNODE {
    char field_0[0xc];
    unsigned short field_c;         // 0x0c
    char field_e[0x22];
    unsigned char field_30;         // 0x30
};
struct tagFUNC {
    char field_0[0x18];
    tagSYMTAB *symtab;              // 0x18
};

extern TupleType g_103ea4b0;

tagSYMBOL *__fastcall newnametab(tagSYMTAB *, unsigned, unsigned long, unsigned short,
                                tagMEMPOOL, int, unsigned long, unsigned char);
Tuple *__fastcall MakeUserAddr(tagSYMBOL *);
void __fastcall InsertListAfter(Tuple *, Tuple *, Tuple *);

// @ 0x101abf60 open 88%
Tuple *__fastcall RdrStrParam(tagFUNC *f, Tuple *call, unsigned long size, tagNODE *n)
{
    TupleType type;
    Tuple *addr = MakeUserAddr(newnametab(f->symtab, 6, size, 1, (tagMEMPOOL)0, 4, 0,
                                          (n->field_c & 0x2000) ? n->field_30 : 0));
    addr->sym->field_4->field_3f |= 0x80;
    Tuple *asg = Tuple::MakeTmpUnary(0x50d, g_103ea4b0, addr, Tuple::InsertListAfter, call->prev);
    Tuple::InsertAfterLeaf(call, call->src, Tuple::Copy(asg->dst, 0));
    call->dst->type = g_103ea4b0;
    type.Init(6, size < 0x1000 ? size : 0, call->dst);
    Tuple *copy = Tuple::Copy(call->dst, 0);
    Tuple *ind = Tuple::MakeIndir(0x4fe, type, 0, 0, copy, 0, 0, addr->sym->field_30);
    InsertListAfter(call, ind, 0);
    return ind;
}
