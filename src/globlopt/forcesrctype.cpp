// Forcing a tuple's source type, copying it first when it is not already compatible.
enum tagMEMPOOL { MEMPOOL_TEMP = 0 };

class TupleType {
public:
    unsigned bits;                                 // 0

    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}

    int __thiscall IsCompatibleWith(TupleType other) const;
};

class Tuple {
public:
    void *vtable;                                  // 0
    Tuple *next;                                   // 4
    int opcode;                                    // 8
    unsigned char kind;                            // 0xc
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                // 0x10
    char pad_14[0x14];
    __int64 ival;                                  // 0x28

    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static __int64 __fastcall FixIval(__int64 value, TupleType type);
};

enum { KIND_CONST_7 = 7, OPCODE_0x514 = 0x514 };

// @ 0x1015da70 forced 0,1,5/2,3,4; reg t171 eax
Tuple *__fastcall LoptForceSrcType(unsigned long opcode, Tuple *t, TupleType type)
{
    Tuple *result = t;
    if (opcode != OPCODE_0x514 && !t->type.IsCompatibleWith(type)) {
        Tuple *copy = Tuple::Copy(t, MEMPOOL_TEMP);
        if (copy->kind == KIND_CONST_7)
            copy->ival = Tuple::FixIval(copy->ival, type);
        copy->type = type;
        result = copy;
    }
    return result;
}
