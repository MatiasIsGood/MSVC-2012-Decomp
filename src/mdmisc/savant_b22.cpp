// Register restores of the machine-dependent lowering (mdmisc.obj) and a loop hoist (lur.obj).
//
// Each source file is compiled on its own, so this file carries its own snapshot
// of Tuple and TupleType; the signatures are the public names' ones.

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

struct tagSYM;
struct tagFUNC;

class Tuple {
public:
    void *vtable;                                   // +00
    Tuple *next;                                    // +04
    int opcode;                                     // +08
    unsigned char kind;                             // +0c
    unsigned char flags;                            // +0d
    unsigned char field_e;                          // +0e
    unsigned char condition;                        // +0f
    TupleType type;                                 // +10
    int field_14;                                   // +14
    union { Tuple *prev; Tuple *ud_link; };          // +18
    union { void *region; unsigned operandFlags; };  // +1c
    unsigned short line;                            // +20
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };            // +24
    union { int field_28; tagSYM *reg; };            // +28
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; }; // +2c
    Tuple *src;                                     // +30
    Tuple *dst;                                     // +34
    int field_38;

    static Tuple *__fastcall MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *__fastcall MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off,
                                       Tuple *a, Tuple *b, unsigned int n, unsigned char cc);
    static Tuple *__fastcall FindNextOpcode(Tuple *t, unsigned long opcode);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall Volatilize(Tuple *t, int n);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
};

struct tagSYM {
    unsigned char pad_0[8];
    unsigned char field_8;                          // 0x08: the symbol's class
    unsigned char pad_9[0x18 - 9];
    Tuple *field_18;                                // 0x18
    int pad_1c;
    unsigned long field_20;                         // 0x20: register number
};

// One 0x64-byte slot of the register table.
struct RegEntry {
    unsigned char pad_0[9];
    unsigned char field_9;                          // 0x09
    unsigned char pad_a[0x2c - 0xa];
    int field_2c;                                   // 0x2c: register encoding
    unsigned char pad_30[0x64 - 0x30];
};

// The thread's compiler state; the table of physical registers hangs at 0x113f4.
struct TlsState {
    unsigned char pad_0[0x113f4];
    RegEntry *regTable;                             // 0x113f4
};
extern __declspec(thread) TlsState tls_0;

extern TupleType g_103fa808;
extern TupleType g_103fa818;

tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);

struct tagBLOCK {
    unsigned char pad_0[0x1c];
    Tuple *first;                                   // 0x1c
};

struct BlockList {
    tagBLOCK *first;                                // 0x00
};

struct tagFUNC {
    unsigned char pad_0[8];
    BlockList *blocks;                              // 0x08
    unsigned char pad_c[0x4c - 0xc];
    int field_4c;                                   // 0x4c
    unsigned char pad_50[0x5c - 0x50];
    unsigned char field_5c;                          // 0x5c
    unsigned char pad_5d[0x74 - 0x5d];
    tagSYM *field_74;                               // 0x74
    tagSYM *field_78;                               // 0x78
    unsigned char pad_7c[0xac - 0x7c];
    int field_ac;                                   // 0xac
    unsigned char pad_b0[0xb8 - 0xb0];
    int field_b8;                                   // 0xb8
    int field_bc;                                   // 0xbc
    int field_c0;                                   // 0xc0
    unsigned char pad_c4[0xe4 - 0xc4];
    int field_e4;                                   // 0xe4
    int field_e8;                                   // 0xe8
};
