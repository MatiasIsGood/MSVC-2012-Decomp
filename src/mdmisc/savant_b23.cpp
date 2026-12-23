// Batch 23: functions of mdmisc.obj and finlower.obj.

// ---- Types shared by these functions -----------------------------------------------------------

struct tagSYM;
struct tagBLOCK;
struct tagFUNC;
struct tagFLOWGRAPH;

class TupleType {
public:
    union {
        unsigned bits;                                  // 0x0
        unsigned short size;                            // 0x0, low half
    };
    TupleType() : bits(0) {}
    TupleType(unsigned b) : bits(b) {}
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e;                              // 0x0e
    unsigned char condition;                            // 0x0f
    TupleType type;                                     // 0x10
    int field_14;                                       // 0x14
    union { Tuple *prev; Tuple *ud_link; };              // 0x18
    union { tagBLOCK *block; unsigned operandFlags; };   // 0x1c
    unsigned short line;                                // 0x20
    unsigned short field_22;                            // 0x22
    union { int field_24; tagSYM *sym; };                // 0x24
    union {
        __int64 ival;                                   // 0x28
        struct { int field_28; int field_2c; };
        tagSYM *reg;
        tagSYM *indirectSym;
    };
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    int field_38;                                       // 0x38
    union { int field_3c; Tuple *condSetterList; };      // 0x3c
    int field_40;                                       // 0x40
    int field_44;                                       // 0x44
    int field_48;                                       // 0x48
    int field_4c;                                       // 0x4c
    int field_50;                                       // 0x50
    int field_54;                                       // 0x54

    static Tuple *FindSrcRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *FindNextOpcode(Tuple *t, unsigned long opcode);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a, Tuple *b,
                            unsigned int n, unsigned char cc);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *ReplaceDst(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *Volatilize(Tuple *t, int n);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
};

#pragma pack(push, 1)
struct tagSYM {
    char pad_0[8];
    unsigned char field_8;                              // 0x08
    unsigned char field_9;                              // 0x09
    char pad_a[0x20 - 0xa];
    int field_20;                                       // 0x20
    char pad_24[0x2c - 0x24];
    int field_2c;                                       // 0x2c
    char pad_30[0x37 - 0x30];
    Tuple *label;                                       // 0x37, unaligned
    char pad_3b[0x64 - 0x3b];                            // the TLS register table has 0x64-byte entries
};
#pragma pack(pop)

struct TlsBlock {
    char pad_0[0xdcf4];
    int field_dcf4;                                     // 0xdcf4
    char pad_dcf8[0xdd08 - 0xdcf8];
    int field_dd08;                                     // 0xdd08
    char pad_dd0c[0x1073c - 0xdd0c];
    int field_1073c;                                    // 0x1073c
    char pad_10740[0x113f4 - 0x10740];
    char *ptr_113f4;                                    // 0x113f4
};
extern __declspec(thread) TlsBlock tls_0;

struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagBLOCK { char field_0[0x1c]; Tuple *marker; Tuple *last; };

struct RegState { char pad_0[0x20]; int field_20; };

struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;                                // 0x08
    char pad_c[0x4c - 0xc];
    int field_4c;                                       // 0x4c
    char pad_50[0x5c - 0x50];
    unsigned char byte_5c;                              // 0x5c
    char pad_5d[0x74 - 0x5d];
    RegState *field_74;                                 // 0x74
    int field_78;                                       // 0x78
    char pad_7c[0xac - 0x7c];
    unsigned field_ac;                                  // 0xac
    char pad_b0[0xb8 - 0xb0];
    int field_b8;                                       // 0xb8
    char pad_bc[0xc0 - 0xbc];
    int field_c0;                                       // 0xc0
    char pad_c4[0xe4 - 0xc4];
    unsigned field_e4;                                  // 0xe4
    unsigned field_e8;                                  // 0xe8
};

extern TupleType g_103fa64c;
extern TupleType g_103fa808;
extern TupleType g_103fa818;

unsigned long __fastcall MapOpcode(unsigned long op);
unsigned char __fastcall CCPTupCondcode(Tuple *t);
void __fastcall CCPChangeCC(Tuple *t, unsigned char cc);
int __fastcall LoCheckCCLiveness(Tuple *t);
tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *sym, int n);
int __fastcall MdmCountPrologSavings(tagFUNC *func, Tuple **list, int flags, int *out1, Tuple **out2,
                                     unsigned long reg);
int __fastcall MdmSavePrologBytes(tagFUNC *func, Tuple *t, Tuple *a, Tuple *b, unsigned long c, long d,
                                 int e);

// ---- finlower.obj ------------------------------------------------------------------------------

// Turn a compare against a single bit into a bit test: `test x, 1<<n` becomes `bt x, n`.