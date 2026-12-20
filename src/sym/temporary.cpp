#include "equiv_types.h"

// Alignment is encoded as one plus the exponent.
__forceinline unsigned char encodeAlignment(unsigned bytes)
{
    unsigned bits = 0;
    while (bytes >>= 1)
        ++bits;
    unsigned char result = (unsigned char)bits;
    return ++result;
}

// Returning a byte here keeps the saved alignment reload byte-sized.
__forceinline unsigned char restrictAlignment(unsigned char alignment, TupleType type)
{
    if ((type.BaseType() == 6 || type.BaseType() == 7) &&
        (1i64 << (unsigned char)(alignment - 1)) > 8)
        return encodeAlignment(8);
    return alignment;
}

__forceinline tagSYM *makeTemporary(TupleType &type, unsigned char pool)
{
    tagSYM *sym = SymAlloc(pool);
    sym->type = type;
    sym->size = type.bits & 0xfff;
    sym->storage = 3;
    sym->base = sym;
    // Test the size in the low word before extracting it for the loop.
    unsigned char alignment = ((unsigned short)type.bits & 0xfff)
        ? encodeAlignment((type.bits & 0xfff) * 2 - 1) : encodeAlignment(8);
    sym->alignment = restrictAlignment(alignment, type);
    return sym;
}

// @ 0x100a7370 forced 0,1,2,3,4,7,8,14,15,9,10,11,12,13,5,6
tagSYM *SymMakeTmpVar(TupleType type)
{
    return makeTemporary(type, 3);
}

// @ 0x100a8bc0 forced 0,1,2,3,4,7,8,14,15,5,6,9,10,11,12,13
tagSYM *SymMakeTmpReg(TupleType type)
{
    return makeTemporary(type, 3);
}

// @ 0x100a7410 forced 0,1,2,3,4,7,8,14,15,9,10,11,12,13,5/6
tagSYM *SymMakeHashVar(TupleType type)
{
    return makeTemporary(type, 15);
}
