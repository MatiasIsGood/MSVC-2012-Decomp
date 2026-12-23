// @ 0x1014e600 open 81% other: reconstructed from the listing only (no 2005 reference); the aligned frame (and esp,-8) and the MakeBinary/MakeIntConst argument shapes in the middle still differ
// CgiStringEndMain: lowers the string-end intrinsic (memchr-like scan) into tuples.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class Tuple;
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;
    char field_3b[0xc];
    unsigned short flags;
};
#pragma pack(pop)
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line;
    short field_22;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; tagSYMBOL *label; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagSYM {
    char field_0[0x18];
    Tuple *field_18;
};
extern TupleType g_103fa5cc;
extern TupleType g_103fa5c8;
extern TupleType g_103fa5bc;
extern TupleType g_103fa608;
extern int FWvmSafe;
struct CgiTLS {
    char pad0[0xdcf4];
    int field_dcf4;
    char pad1[0x113f4 - 0xdcf8];
    void *field_113f4;
};
extern __declspec(thread) CgiTLS tls_0;
void __fastcall InsertBefore(Tuple *, Tuple *);
unsigned __fastcall LoMOVorLEA(Tuple *t);
Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeTmpVar(TupleType);
Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeIntConst(TupleType, __int64);
Tuple *__fastcall MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
Tuple *__fastcall MakeTmpReg(TupleType);
Tuple *__fastcall MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeLabel(tagSYMBOL *);
tagSYMBOL *__fastcall newlabel();
unsigned __fastcall MscGetSrcPasIndex(Tuple *);

Tuple *__fastcall CgiStringEndMain(Tuple *a, Tuple *b, int c)
{
    TupleType type = g_103fa5cc;
    int size = 1;
    if (c != 0) {
        type = g_103fa5c8;
        size = 2;
    }
    unsigned op = LoMOVorLEA(b);
    Tuple *t = MakeTmpUnary(op, b->type, b, InsertBefore, a);
    Tuple *tmp = MakeTmpVar(b->type);
    Tuple *u = MakeUnary(0x13b, b->type, t->dst, tmp, InsertBefore, a);
    Tuple *k = MakeIntConst(g_103fa5bc, size);
    Tuple *bin = MakeBinary(0x29e, b->type, u, k, 0, InsertBefore, a);
    tagSYMBOL *lab = newlabel();
    Tuple *label = MakeLabel(lab);
    label->label->flags |= 4;
    InsertBefore(a, label);
    Tuple *k2 = MakeIntConst(g_103fa5bc, size);
    Tuple *bin2 = MakeBinary(3, b->type, bin, k2, 0, InsertBefore, a);
    Tuple *u2 = MakeTmpUnary(0x13b, b->type, bin2, InsertBefore, a);
    Tuple *dst = u2->dst;
    if (tls_0.field_dcf4 != 0 && FWvmSafe == 0) {
        unsigned pas = MscGetSrcPasIndex(a);
        Tuple *ind = MakeIndir(0x4fe, type, 0, 0, dst, 0, pas, 0xff);
        Tuple *reg = MakeTmpReg(g_103fa608);
        reg->field_28 = (int)tls_0.field_113f4 + 0x89e4;
        Tuple *k3 = MakeIntConst(g_103fa5bc, (int)reg);
        Tuple *bin3 = MakeBinary(0x32, type, reg, ind, k3, InsertBefore, a);
        reg->sym->field_18 = bin3;
        MakeBranch(0xff, 2, bin3->dst, bin3, reg, InsertBefore, a);
    }
    Tuple *last = MakeTmpUnary(0x13b, b->type, dst, InsertBefore, a);
    return last->dst;
}
