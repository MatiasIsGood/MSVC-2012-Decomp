// build: ltcg /Ob1
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "unwind.h"

enum _UNWIND_CODE_OPS;

// Each unwind code starts with a two-byte slot. Longer forms follow it
// with the low and then high halves of the operand.
// @ 0x1019d380 forced hold 0 11 < 16; hold 0 12 < 16
void UWMakeUnwindOp(tagWRAPRGN *region, int offset, _UNWIND_CODE_OPS op,
                    unsigned char info, const char *const)
{
    tagUWLIST *code = (tagUWLIST *)getmem(0, sizeof(tagUWLIST));
    code->slots = 1;
    code->offset = (unsigned char)offset;
    code->operation = (unsigned char)op;
    code->info = info;
    _ReadWriteBarrier(); // Finish the slot before reading and updating the list.
    code->next = region->codes;
    _ReadWriteBarrier();
    ++region->slots;
    region->codes = code;
}

// @ 0x1019d350 forced frame align pad
void UWMakeUnwindOpShort(tagWRAPRGN *region, int offset, _UNWIND_CODE_OPS op,
                         unsigned char info, const char *const name, unsigned value)
{
    UWMakeUnwindOp(region, offset, op, info, name);
    region->codes->operand[0] = (unsigned short)value;
    region->codes->slots = 2;
    ++region->slots;
}

// @ 0x1019d310 forced frame align pad
void UWMakeUnwindOpLong(tagWRAPRGN *region, int offset, _UNWIND_CODE_OPS op,
                        unsigned char info, const char *const name, unsigned value)
{
    UWMakeUnwindOp(region, offset, op, info, name);
    region->codes->operand[0] = (unsigned short)value;
    region->codes->operand[1] = (unsigned short)(value >> 16);
    region->codes->slots = 3;
    region->slots += 2;
}
