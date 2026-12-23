// cgintrin: the MM intrinsic shuffle handler (cgintrin.obj).
// Partial: the opcode/mode dispatch is reconstructed; the shared cold routines are sketched.
struct tagBV;
struct tagMOD;

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *vtable;                 // 0x00
    Tuple *next;                  // 0x04
    unsigned opcode;              // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;               // 0x10
    unsigned field_14;
    Tuple *prev;                  // 0x18
    unsigned operandFlags;        // 0x1c
    unsigned short line;          // 0x20
    unsigned short symbolTag;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
};

struct tagMOD {
    char field_0[0x363];
    unsigned char field_363;      // 0x363
};

extern TupleType g_103fa5b4;
extern TupleType g_103fa5c4;
extern TupleType g_103fa600;
extern TupleType g_103fa604;
extern __declspec(thread) char tls_0[];

Tuple *LoMakeTmpVarReg(TupleType);
Tuple *MakeUnary(unsigned, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
Tuple *MakeBinary(unsigned, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
Tuple *MakeIntConst(TupleType, long, int);
Tuple *ChangeLeafType(Tuple *, TupleType);
Tuple *MapOpcode(unsigned);
Tuple *LoMoveOpcode(Tuple *, Tuple *);
void AppendSrc(Tuple *, Tuple *);
void ReplaceSrc(Tuple *, Tuple *, Tuple *);
void InsertBefore(Tuple *, Tuple *);
void InsertAfter(Tuple *, Tuple *);

// The shuffle value is formatted into the tuple's leaf; shared by the 0x207/0x209/0x2b5 cases.
static void ShuffleCommon(Tuple *t, int value)
{
    (void)t;
    (void)value;
}

// @ 0x10150f00 open 12%
void __fastcall CgiMMIntrinShuffle(int op, Tuple *t, int mode)
{
    tagMOD *module = *(tagMOD **)(tls_0 + 0x850);
    if (mode == 0) {
        if (op == 0x2b2) {
            if (module->field_363 != 0) {
                Tuple *src = t->src->next;
                Tuple *tmp = LoMakeTmpVarReg(src->type);
                ChangeLeafType(src, g_103fa5b4);
                MakeUnary(0x13f, tmp->type, tmp, 0, InsertBefore, src);
            }
            return;
        }
        if (op == 0x207)
            ShuffleCommon(t, 0x1b);
        else if (op == 0x209)
            ShuffleCommon(t, 1);
        else if (op == 0x2b5)
            ShuffleCommon(t, 0);
        return;
    }
    if (op == 0x202) {
        return;
    }
    if (op == 0x204) {
        return;
    }
    if (op == 0x2a5) {
        return;
    }
    if (op == 0x2a6) {
        return;
    }
}
