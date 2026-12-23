// Saves the shrink-wrap region of one call: extends a wrap region with a new
// unwind opcode for the registers the call saves.
#include "tuple.h"

struct tagFUNCLOC {
    Tuple *tuple;
    int field_4;
    int field_8;
    int segment;
    int field_10;
};
struct tagWRAPRGN {
    char field_0[0x1c];
    tagFUNCLOC *start;                          // 1c
    tagFUNCLOC *end;                            // 20
    int field_24;                               // 24
    long mask;                                  // 28
    unsigned short field_2c;                   // 2c
    unsigned char slots;                       // 2e
    char field_2f[5];
    void *codes;                               // 34
    unsigned short *flatCodes;                 // 38
    char field_3c[0x1c];
    unsigned char flags;
    char field_5a[0x52];
    unsigned field_ac;                         // ac
};
struct tagFUNC {
    char field_0[0x1c];
    Tuple *first;                              // 1c
    Tuple *last;                               // 20
    int field_24;                              // 24
    char field_28[4];
    void *field_2c;                            // 2c
    char field_30[0x7c];
    unsigned field_ac;                         // ac
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                              // 1c
    Tuple *last;                               // 20
    int field_24;                              // 24
    char field_28[4];
    void *field_2c;                            // 2c
};
struct tagSYM {
    char field_0[0xc];
    void *field_c;                             // c
    char field_10[0x10];
    unsigned field_20;                         // 20
};
struct ThreadState { char pad_0[0x113f4]; char *field_113f4; };
extern __declspec(thread) ThreadState tls_0;

Tuple *FindNextOpcodeBB(Tuple *t, unsigned long opcode);
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);
tagFUNCLOC *UWGetFuncLoc(Tuple *t);
tagWRAPRGN *UWCreateNewWrapRegion(tagWRAPRGN *parent, tagFUNCLOC *start, long mask, int reuse);
void UWInsertUnwindOpcode(tagFUNC *func, Tuple *t, tagWRAPRGN *wrap, int a, int b);

// @ 0x10198670 open 50% partial: the signature and the XMM-slot mask arithmetic are
// reconstructed; the wrap-region extension and the unwind-opcode calls are sketched
tagWRAPRGN *__fastcall UWShrinkWrapSave(tagFUNC *func, tagBLOCK *block, tagWRAPRGN *region)
{
    Tuple *t = FindNextOpcodeBB(block->first, (unsigned long)func);
    Tuple *src = *(Tuple **)((char *)t + 0x30);
    tagSYM *reg = *(tagSYM **)((char *)src + 0x28);
    tagFUNCLOC *loc;
    unsigned mask;
    unsigned savedRegs = (unsigned)(unsigned long)block->field_24;

    if (*(unsigned char *)((char *)reg + 0xc) != 1)
        return 0;
    reg = MscGetCorrespondingXMMRegister(*(tagSYM **)((char *)reg + 0x28), 0);
    unsigned number = *(unsigned *)((char *)reg + 0x20);
    unsigned slot = number * 100;
    mask = 1u << (tls_0.field_113f4[slot + 0x2c] + (number > 0x10 ? 16 : 0));
    if (!(func->field_ac & mask))
        return 0;
    savedRegs &= ~mask;
    loc = UWGetFuncLoc(t);
    if (region->start != loc) {
        region->end = (tagFUNCLOC *)((char *)loc - 0x14);
        region = UWCreateNewWrapRegion(region, loc, mask, 0);
        *(unsigned *)((char *)region + 0x24) |= mask;
    } else
        region->start = 0;
    UWInsertUnwindOpcode(func, t, region, 0, 0);
    *(unsigned char *)((char *)region + 0x2d) = 0;
    return region;
}

