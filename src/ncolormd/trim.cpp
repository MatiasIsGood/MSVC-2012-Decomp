// Remove the four restricted registers from a function or funclet's usable set.
#include "tuple.h"
struct tagBV;
struct tagREGION {
    int field_0;
    unsigned kind;
};
struct RegInfo {
    char pad_0[0x598];
    unsigned long index;
    char pad_59c[0x640 - 0x59c];
};
struct FuncState {
    char pad_0[0x80];
    int field_80;
    int field_84;
    char pad_88[0xe4 - 0x88];
    unsigned flags;
};
extern __declspec(thread) FuncState *tls_dccc;
extern __declspec(thread) RegInfo *tls_113f4;
void __fastcall SbvClrBit(tagBV *, unsigned long);
tagREGION *__fastcall RgnFindContainingFunclet(tagREGION *);

// @ 0x10069320 open 82% regalloc: with `reg t229 esi; prio t229 first; layout 0,7/1,2,3,4,5,6` 4 bytes differ: before the first SbvClrBit the original copies bv to ecx ahead of the table load, and the flag test jumps past that copy (ecx still holds bv there); here the load comes first
void __fastcall NColMdTrimUseableRegisters(tagBV *bv, Tuple *t, Tuple *)
{
    FuncState *fn = tls_dccc;
    if (fn->field_84 == fn->field_80)
        return;
    if (!(fn->flags & 0x80000)) {
        unsigned kind = RgnFindContainingFunclet((tagREGION *)t->block)->kind;
        if (kind != 5 && kind != 6 && kind != 7 && kind != 8)
            return;
    }
    SbvClrBit(bv, tls_113f4[0].index);
    SbvClrBit(bv, tls_113f4[1].index);
    SbvClrBit(bv, tls_113f4[2].index);
    SbvClrBit(bv, tls_113f4[3].index);
}
