// @ 0x1014f260 open 11% other: no 2005 source exists for this function; only the prologue's source-list pass (CgiEnsureAlignedArg over the src leaves) and the first two LoMakeTmpVarReg/LoMOVorLEA/MakeUnary sequences are reproduced, the 64-bit memcmp unrolling and the cold tail are not
// CgiMemcmpUnroll: expands a memcmp intrinsic into unrolled compares.
struct tagBV;
struct tagSYM;
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    unsigned lflags2;               // 0x1c
    int line;                       // 0x20
    union { tagSYM *sym; unsigned char size; };  // 0x24
    union { int field_28; tagSYM *reg; };        // 0x28
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;
    int field_3c;
};
struct tagSYM {
    unsigned type;                  // 0x00
    char field_4[4];
    unsigned char storage;          // 0x08
    unsigned char flags_9;          // 0x09
    unsigned char flags_a;          // 0x0a
    unsigned char flags_b;          // 0x0b
    tagSYM *base;                   // 0x0c
    tagSYM *nextEquiv;              // 0x10
    unsigned field_14;
    Tuple *definition;              // 0x18
    unsigned field_1c;
    unsigned long number;           // 0x20
    long size;                      // 0x24
    long offset;                    // 0x28
    long frameOffset;               // 0x2c
};

extern TupleType g_103fa5bc, g_103fa608;
Tuple *__fastcall CgiEnsureAlignedArg(Tuple *def, Tuple *arg);
Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
Tuple *__fastcall LoMOVorLEA(Tuple *t);
Tuple *__fastcall MakeUnary(int opcode, Tuple *dst, TupleType type, Tuple *src, void *insert, Tuple *where);
int __fastcall MscGetSrcPasIndex(Tuple *t);
int __fastcall MscGetSrcNPasIndex(Tuple *t, int n);
void __fastcall InsertBefore(Tuple *where, Tuple *t);

Tuple *__fastcall CgiMemcmpUnroll(Tuple *t, Tuple **pp, int len, int x, int y, Tuple *a, Tuple *b)
{
    TupleType type = t->type;
    Tuple **cursor = pp;

    for (Tuple *l = t->src; l; l = l->next) {
        if (((1 << l->kind) & 6) && l->sym->definition != 0)
            *cursor = CgiEnsureAlignedArg(l->sym->definition, *cursor);
        cursor++;
    }
    {
        Tuple *tmp = LoMakeTmpVarReg(g_103fa5bc);
        Tuple *mov = MakeUnary(0x13b, tmp, g_103fa5bc, LoMOVorLEA(*pp), InsertBefore, t);
        int pas = MscGetSrcPasIndex(t);
        Tuple *tmp2 = LoMakeTmpVarReg(g_103fa5bc);
        Tuple *mov2 = MakeUnary(0x13b, tmp2, g_103fa5bc, LoMOVorLEA(pp[1]), InsertBefore, t);
        int npas = MscGetSrcNPasIndex(t, 2);
        (void)mov;
        (void)mov2;
        (void)pas;
        (void)npas;
        (void)len;
        (void)x;
        (void)y;
        (void)a;
        (void)b;
        (void)type;
        return tmp2;
    }
}
