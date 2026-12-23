// @ 0x10175390 open 77% regalloc: the body is decoded from the listing (match(opcode,type,width)&0xffff, VECT_CgVectorizeType, MakeTmpUnary 0x50d for src and src->next via VECT_CgGetVectorSource, MakeIntrinsicNoDst, then the dst handling: EquivType against g_103e7370/6c/68 or kind 0xc/0xd/0xe with size <= 16 unlinks and removes, else MakeTmpReg + SymSetSyDef + AppendDst + AppendSrc of both temps); the intrinsic-number dispatch at the end is a guess (the original's cases around 0x81b/0x81c/0x1c1/0x1c3/0x4dd/0x4e7 only sometimes call VECT_CgMdGenErrorTerm and end with t->field_24 = 1), and c2 assigns registers differently; the profile's cold-block split is not reproduced
enum ISA_AVAILABILITY { ISA_NONE = 0 };
enum TyBaseType { VectorFloat = 12, VectorDouble, VectorInteger };
enum TyFEAlign { DefaultAlign = 0 };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    __forceinline void Init(TyBaseType base, unsigned short size) { Init(base, size, DefaultAlign); }
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned Kind() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    static bool EquivType(const TupleType &, const TupleType &);
};
class Tuple;
struct Definition {
    char field_0[0x18];
    Tuple *instr;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    char field_9[3];
    tagSYM *base;                   // 0x0c
    char field_10[0x10];
    unsigned number;                // 0x20
};
class Tuple {
public:
    void *vtable;                   // 0
    Tuple *next;                    // 4
    unsigned long opcode;           // 8
    unsigned char kind;             // c
    unsigned char flags;            // d
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    unsigned field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    tagSYM *sym;                    // 0x24
    tagSYM *reg;                    // 0x28
    tagSYM *indirect;               // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;
    unsigned short field_48;        // 0x48: intrinsic number
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                               void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeIntrinsicNoDst(unsigned long opcode, TupleType type, Tuple *where);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *AppendDst(Tuple *a, Tuple *b);
    static Tuple *AppendSrc(Tuple *t, Tuple *a);
    static Tuple *UnlinkDst(Tuple *t, Tuple *dst);
    static void Remove(Tuple *t, int how);
};
Tuple *__fastcall VECT_CgGetVectorSource(Tuple *);
TupleType __fastcall VECT_CgVectorizeType(TupleType, int, TupleType *);
void __fastcall VECT_CgMdGenErrorTerm(Tuple *, Tuple *);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);
unsigned __fastcall match(unsigned, TupleType, int);
extern TupleType g_103e7368, g_103e736c, g_103e7370;

void __fastcall VECT_GenOpIntrinsic(Tuple *t, int width, ISA_AVAILABILITY isa)
{
    unsigned m = match(t->opcode, t->type, width) & 0xffff;
    TupleType vt = VECT_CgVectorizeType(t->type, width, 0);
    Tuple *a = 0, *b = 0;
    Tuple *src = t->src;
    if (src != 0) {
        a = Tuple::MakeTmpUnary(0x50d, vt, VECT_CgGetVectorSource(src), Tuple::InsertBefore, t);
        if (src->next != 0)
            b = Tuple::MakeTmpUnary(0x50d, vt, VECT_CgGetVectorSource(src->next), Tuple::InsertBefore, t);
    }
    Tuple *instr = Tuple::MakeIntrinsicNoDst(m, vt, t);
    Tuple *d = t->dst;
    bool removed = false;
    if (d != 0) {
        if (TupleType::EquivType(d->type, g_103e7370) || TupleType::EquivType(d->type, g_103e736c) ||
            TupleType::EquivType(d->type, g_103e7368) ||
            (d->type.Kind() == 0xc && d->type.Size() <= 16) ||
            (d->type.Kind() == 0xd && d->type.Size() <= 16) ||
            (d->type.Kind() == 0xe && d->type.Size() <= 16)) {
            // vector type: drop the destination
            Tuple::UnlinkDst(t, d);
            Tuple::Remove(t, 0);
            removed = true;
        } else {
            Tuple *reg = Tuple::MakeTmpReg(vt);
            tagSYM *s = reg->sym;
            if (s->base->field_10 != 0)
                SymSetSyDef(s, reg);
            s->field_4 = 0;
            s->field_0 = (int)(size_t)reg;
            Tuple::AppendDst(instr, reg);
            if (((1 << reg->kind) & 6) && reg->sym->field_4 != 0)
                SymSetSyDef(reg->sym, instr);
        }
    }
    if (a != 0)
        Tuple::AppendSrc(instr, a->dst);
    if (b != 0)
        Tuple::AppendSrc(instr, b->dst);
    unsigned n = instr->field_48;
    if (n > 0x81c || (n >= 0x81b) || n == 0x1c1 || n == 0x1c3 || n == 0x4dd)
        ;
    else
        VECT_CgMdGenErrorTerm(instr, t);
    if (!removed)
        t->kind = 1;
}

