// The spelling of a type, for the emitted listing.
#include "fleet/mdlistw_s058.h"

// The letter of a type; a multi-byte type is followed by its size. Other types don't occur: the original has no test
// for them.
// @ 0x101f4810 forced shrinkwrap off
char *__fastcall WvmMdGetType2(TupleType type, long value)
{
    unsigned int kind = (type.bits >> 12) & 0x1f;
    if (kind == 6 || kind == 7) {                   // a multi-byte type
        char *buf = getmem(0, 20);
        sprintf_s(buf, 20, "M<%-3d>", value);
        return buf;
    }
    // The kind in bits 12 to 16, the size in bytes below it.
    switch (type.bits) {
    case 0x1001: return "I";                        // signed
    case 0x1002: return "I";
    case 0x1004: return "I";
    case 0x1008: return "J";
    case 0x2001: return "I";                        // unsigned
    case 0x2002: return "I";
    case 0x2004: return "I";
    case 0x2008: return "I";
    case 0x3004: return "P";                        // pointer
    case 0x5004: return "R";                        // floating point
    case 0x5008: return "D";
    case 0x8000: return "V";                        // void
    default:     __assume(0);
    }
}

// The same with longer names.
// @ 0x101f48c0 exact
char *__fastcall WvmMdGetType(TupleType type, long value, int managed)
{
    unsigned int kind = (type.bits >> 12) & 0x1f;
    if (kind == 6 || kind == 7) {
        char *buf = getmem(0, 20);
        sprintf_s(buf, 20, "mb%-3d", value);
        return buf;
    }
    if (managed)
        return "mptr";
    switch (type.bits) {
    case 0x1001: return "i1";
    case 0x1002: return "i2";
    case 0x1004: return "i4";
    case 0x1008: return "i8";
    case 0x2001: return "u1";
    case 0x2002: return "u2";
    case 0x2004: return "u4";
    case 0x2008: return "u8";
    case 0x3004: return "ptr";
    case 0x5004: return "r4";
    case 0x5008: return "r8";
    case 0x8000: return "void";
    default:     __assume(0);
    }
}
