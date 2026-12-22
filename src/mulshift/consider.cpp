#include "accessors.h"

CHECKED_READ(next)

class Tuple {
public:
    void *vtable;
    Tuple *volatile next; // The original reloads the operand after checking its kind.
    int opcode;
    unsigned char kind;
    unsigned type;
    char field_14[0x14];
    unsigned __int64 value;
    Tuple *src;
    unsigned char Kind() const { return kind; }
    unsigned __int64 Value() const { return value; }
};

// @ 0x101a63b0 open 93% frame: the value stays in two registers; original spills the low word at ebp-8 and re-reads the member.
int MsIntConsiderDiv(Tuple *t)
{
    unsigned base = (t->type >> 12) & 31;
    unsigned mask = (1u << base) & 0x1e;
    if (mask) {
        Tuple *src = t->src;
        unsigned char kind = Read_next(src)->Kind();
        if (kind == 7 && src->Kind() != kind) {
            // Read the operand again for the second test, as MsIntConsiderMul does: the original re-reads the member.
            if ((Read_next(src)->Value() & 0xffffffff00000000ui64) == 0)
                return 1;
            if (base == 1 && (Read_next(src)->Value() & 0xffffffff80000000ui64) == 0xffffffff80000000ui64)
                return 1;
        }
    }
    return 0;
}

// @ 0x1004d9e0 open 89% frame: no low-word spill as in MsIntConsiderDiv; the constant 1 stays in a register (sub edx,ebx).
int MsIntConsiderMul(Tuple *t)
{
    unsigned base = (t->type >> 12) & 31;
    unsigned mask = (1u << base) & 0x1e;
    if (mask) {
        Tuple *src = t->src;
        unsigned char kind = Read_next(src)->Kind();
        if (kind == 7) {
            unsigned __int64 value = Read_next(src)->Value();
            if ((value & 0xffffffff00000000ui64) == 0)
                return 1;
            // The original re-reads the operand for the second test.
            if (base == 1 && ((Read_next(src)->Value() & 0xffffffff80000000ui64) == 0xffffffff80000000ui64))
                return 1;
            __int64 multiplier = (__int64)Read_next(src)->Value();
            if (!(multiplier & (multiplier - 1)))
                return 1;
        }
    }
    return 0;
}
