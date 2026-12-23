// Admissibility queries of the loop unroller and the tuple builders of the
// machine-dependent lowering (lur.obj and mdmisc.obj).
//
// Each source file is compiled on its own, so this file carries its own snapshot
// of Tuple and TupleType, as fleet's headers do; the signatures are the public
// names' ones.

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagLOOP;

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
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };          // +18
    union { tagBLOCK *block; unsigned operandFlags; void *region; };
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    union { int field_28; tagSYM *reg; };
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    union { int field_3c; Tuple *condSetterList; };
    int field_40;
    int field_44;
    union { unsigned short field_48; unsigned short intrinNum; };
    unsigned short field_4a;
    int field_4c;
    int field_50;
    int field_54;

    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *__fastcall MakeBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                                        void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *__fastcall MakeCodeAddr(unsigned long op, tagSYMBOL *sym);
    static Tuple *__fastcall AppendSrc(Tuple *a, Tuple *b);
    static Tuple *__fastcall AppendDst(Tuple *a, Tuple *b);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char flags);
    static Tuple *__fastcall FindNext(Tuple *t, unsigned char kind);
};

// A symbol: only the flag byte MdmInitParamShadowUsage reads.
struct tagSYM {
    char pad_0[9];
    unsigned char field_9;
};

extern TupleType g_103fa808;                        // TupleType of the instruction stream
extern TupleType g_103fa810;
extern char g_1001b3e8[];

Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
tagSYMBOL *__fastcall libentry(const char *name, int type, unsigned long flags);
int __fastcall MdmNeedChkstk(unsigned __int64 size);
Tuple *__fastcall LoMakeCall(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                             unsigned char cc, void (__fastcall *cb)(Tuple *, Tuple *), Tuple *tail);
extern __declspec(thread) char *tls_113f4;

struct MdmHead { char pad_0[0x20]; unsigned char field_20; };
struct MdmBlock { char pad_0[0x1c]; Tuple *field_1c; };
struct MdmTls { char pad_0[0x116b8]; int field_116b8; };
extern __declspec(thread) MdmTls tls_0;

struct MdmFunc {
    MdmHead *field_0;                              // +00
    char pad_4[4];
    void *field_8;                                 // +08
    char pad_c[0x5c - 0xc];
    unsigned char field_5c;                         // +5c
    char pad_5d[0x8c - 0x5d];
    int field_8c;                                  // +8c
    int field_90;                                  // +90
    int field_94;                                  // +94
    unsigned char field_9c;                        // +9c
    char pad_9d[0xe4 - 0x9d];
    unsigned long field_e4;                        // +e4
};

int __fastcall MdmUsesParamHomeLocations(tagFUNC *fn);
void __fastcall MdmAddDummyParams(tagFUNC *fn, Tuple *a, Tuple *b);
