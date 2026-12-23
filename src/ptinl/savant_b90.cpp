// Functions from optimize.obj, ptinl.obj and bp.obj.

enum TyBaseType { TySigned = 1, TyUnsigned = 2 };
enum TyFEAlign { TyAlignDefault = 0 };

class Tuple;
__int64 __fastcall OptAndMask(Tuple *t);

// TupleType: bits 0..11 the size in bytes, bits 12..16 the base type.
class TupleType;
TupleType MakeMaskType(const TupleType &src);

class TupleType {
public:
    union {
        unsigned bits;
        struct {
            unsigned short size : 12;
            unsigned short base : 4;
            unsigned short upper : 16;
        };
    };
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
    friend TupleType MakeMaskType(const TupleType &src);
    friend __int64 __fastcall OptAndMask(Tuple *t);
};

class Tuple {
public:
    void *vtable;                                           // +0x00
    Tuple *next;                                            // +0x04
    unsigned long opcode;                                   // +0x08
    unsigned char kind;                                     // +0x0c
    unsigned char flags;                                    // +0x0d
    unsigned char field_e;                                  // +0x0e
    unsigned char condition;                                // +0x0f
    TupleType type;                                         // +0x10
    int field_14;                                           // +0x14
    union {
        int field_18;
        Tuple *prev;                                        // +0x18
    };
    unsigned operandFlags;                                  // +0x1c
    unsigned short line;                                    // +0x20
    unsigned short field_22;                                // +0x22
    union {
        int field_24;
        void *sym;
    };
    union {
        struct {
            int field_28;
            int field_2c;
        };
        __int64 ival;                                       // +0x28
    };
    Tuple *src;                                             // +0x30
    Tuple *dst;                                             // +0x34
    static __int64 FixIval(__int64 value, TupleType type);
};

enum { OPSHL = 0x530, OPSHR = 0x537 };

// The unsigned type of a shift's left operand, for its mask.
__forceinline TupleType MakeMaskType(const TupleType &src)
{
    TupleType tt(src);
    tt.Init(TyUnsigned, src.size, (TyFEAlign)(int)&tt);
    return tt;
}
