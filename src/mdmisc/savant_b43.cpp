// mdmisc.obj and lur.obj functions reconstructed from their disassembly (batch 43).
#include <stddef.h>

// ---------------------------------------------------------------------------------------------------------------
// Declarations shared by the functions of this file. The layouts are read off 17.00.61030.

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

struct s_realt { float value; };
extern s_realt Flzero;

struct tagSYM;

class TupleType {
public:
    unsigned bits;                                  // 0x0
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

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
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    void *block;                                    // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union { int field_24; tagSYM *sym; };            // 0x24
    union { int field_28; tagSYM *reg; };            // 0x28
    union { int field_2c; tagSYM *indirectSym; };    // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static Tuple *__fastcall FindNextBB(Tuple *t, unsigned char kind);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *__fastcall MakeFloatConst(TupleType type, s_realt *r);
    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall RemoveSrc(Tuple *t, Tuple *src);
};

// lur.obj

struct tagCONS_CELL {
    Tuple *first;                                   // 0x0
    Tuple *copied;                                  // 0x4
    tagCONS_CELL *next;                             // 0x8
};

struct ReductionExit {
    char field_0[4];                                // 0x0
    Tuple *field_4;                                 // 0x4
    char field_8[4];                                // 0x8
    ReductionExit *next;                            // 0xc
};

struct tagBLOCK {
    char field_0[0x1c];                             // 0x0
    Tuple *field_1c;                                // 0x1c: first tuple
    Tuple *field_20;                                // 0x20: last tuple
};

struct tagLUR {
    char field_0[0x58];                             // 0x0
    ReductionExit *field_58;                        // 0x58
};

struct tagLOOP {
    char field_0[0x10];                             // 0x0
    tagBLOCK *field_10;                             // 0x10
    char field_14[0x2c];                            // 0x14
    tagLUR *lur;                                    // 0x40
};

// The thread's reduction-renaming lists: the array of per-exit lists starts 8 bytes into the
// thread-local object at 0xf054.
struct ReductionRenaming {
    int field_0;                                    // 0xf054
    int field_4;                                    // 0xf058
    tagCONS_CELL *lists[0x20];                       // 0xf05c
};

extern __declspec(thread) ReductionRenaming tls_f054;
