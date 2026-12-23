// Global-optimiser functions reconstructed from the disassembly of 17.00.61030.
// The declarations below are only what these functions use; the layouts are the
// offsets read off the code.

struct tagSYM;
struct tagBLOCK;
struct tagLOOP;

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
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
    union { tagBLOCK *block; unsigned operandFlags; };  // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union { int field_24; tagSYM *sym; };            // 0x24
    union { int field_28; tagSYM *reg; };            // 0x28
    int field_2c;                                   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    Tuple *field_3c;                                // 0x3c
    int field_40;                                   // 0x40
    int field_44;                                   // 0x44
    unsigned short field_48;                        // 0x48

    static int HasVolatile(Tuple *t);
    static void SetKind(Tuple *t, unsigned char kind);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *ChangeToReg(Tuple *t, tagSYM *reg);
    static Tuple *FindUse(Tuple *t, Tuple **out);
};

struct tagSYM {
    char field_0[0xc];
    void *field_c;                                  // 0x0c
    char field_10[8];
    Tuple *field_18;                                // 0x18
    void *field_1c;                                  // 0x1c
    char field_20[4];
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x00
    char field_4[0x18];
    Tuple *first;                                   // 0x1c
    Tuple *last;                                    // 0x20
};

struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *first;                                // 0x14
    tagBLOCK *last;                                 // 0x18
};

unsigned long __fastcall MapOpcode(unsigned long op);
int __fastcall InDPStubProcessing();
int __fastcall GdfSDSUInterfHelper(Tuple *a, Tuple *b, Tuple *c);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// The thread state starts 8 bytes into the thread block; the field read here is
// the one task.py shows as [eax + 0x123ec] after `add eax, 8`.
struct GoptThreadState {
    char field_0[0x123ec];
    int stubProcessing;                             // tls_123f4
};
extern __declspec(thread) GoptThreadState tls_8;
extern __declspec(thread) unsigned char tls_ec7c;

// The bit of the operand kind, masked; the mask itself is returned, 0 when it does not fit.
static __forceinline int MaskKind(const Tuple *t, unsigned mask)
{
    int bit = (1 << t->kind) & mask;
    if (!bit)
        return 0;
    return bit;
}

// Is the operand a register or symbol (kind 1 or 2)?
static __forceinline int IsReg(const Tuple *t)
{
    return MaskKind(t, 6);
}
