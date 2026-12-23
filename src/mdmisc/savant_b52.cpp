// Functions of mdmisc.obj and lur.obj reconstructed from their disassembly.
// Every source file is compiled on its own, so this file carries its own snapshot of the
// compiler's types; the offsets are taken from the code of 17.00.61030.

class TupleType {
public:
    union {
        unsigned bits;                                  // 0x0
        unsigned short size;                            // 0x0, low half
    };
    TupleType() : bits(0) {}
    // A copy constructor of its own: TupleType arguments are copy-constructed into their stack slot.
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

enum tagMEMPOOL { MEMPOOL_0 = 0 };

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagLOOP;

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    unsigned field_14;                              // 0x14
    Tuple *iv;                                      // 0x18
    union { tagBLOCK *block; unsigned field_1c; };   // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union { int field_24; tagSYM *sym; };            // 0x24
    union { int field_28; tagSYM *reg; };            // 0x28
    union { int field_2c; tagSYM *indirectSym; };    // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38

    static Tuple *__fastcall MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *__fastcall MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off,
                                       Tuple *a, Tuple *b, unsigned int n, unsigned char cc);
    static Tuple *__fastcall MakeEa(unsigned long op, TupleType type, tagSYM *sym, long off,
                                    Tuple *a, Tuple *b);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall ReplaceSrcMemOpt(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall ReplaceDstMemOpt(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *__fastcall FindRegDefExtendedBB(Tuple *t, tagSYM *reg, Tuple **out);
    static void __fastcall Unlink(Tuple *t);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall Remove(Tuple *t, int how);
};

struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYM *field_4;                                // 0x04
    unsigned char field_8;                          // 0x08
    unsigned char field_9;                          // 0x09
    unsigned char field_a;                          // 0x0a
    char pad_b[1];                                  // 0x0b
    tagSYM *field_c;                                // 0x0c
    char pad_10[0x10];                              // 0x10
    unsigned long field_20;                         // 0x20
    tagSYM *field_24;                               // 0x24
    char pad_28[0xc];                               // 0x28
    tagSYM *field_34;                               // 0x34
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                                   // 0x1c
};

struct FlowGraph {
    tagBLOCK *first;                                // 0x00
    tagBLOCK *last;                                 // 0x04
};

struct tagFUNC {
    char pad_0[8];
    FlowGraph *graph;                               // 0x08
    char pad_c[0x2c - 0xc];
    tagSYM *field_2c;                               // 0x2c
    char pad_30[0xe4 - 0x30];
    unsigned field_e4;                              // 0xe4
};

struct tagLOOP {
    char pad_0[0x10];
    tagBLOCK *field_10;                             // 0x10
};

extern TupleType g_103fa808;
extern const unsigned long RegAttrib[];

int __fastcall MdmWillSavePrologBytes(tagFUNC *func, Tuple *t, Tuple *t2, unsigned long a,
                                      long b, long *out);
unsigned __fastcall ItfNewSymPAS(tagSYM *sym, unsigned pas);
unsigned __fastcall SSGetPASIndex(tagSYMBOL *symIndex);
unsigned __fastcall LoMoveOpcode(const TupleType type);
void __fastcall SymSetAddrTaken(tagSYM *sym);
Tuple *__fastcall LurFindInIvHash(Tuple *t, tagBLOCK *block, int action, int sr);
int __fastcall LurIsInstrInLoop(tagLOOP *loop, Tuple *t);

// A comparison that widens an induction variable: the type is an integer, the source a register or
// memory operand whose induction variable is known, and at least one source carries the loop's bit.