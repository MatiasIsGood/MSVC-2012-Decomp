// Moving a load into a register whose availability changed.
#include "recon_common.h"

struct tagNCOLTUPRGN;
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);
int NColTupInOtherRegion(tagNCOLREGION *, unsigned);
int NColPhysregInOprList(Tuple *, unsigned, tagSYM *);
void NColInsertTupRegion(tagNCOLREGION *, unsigned, unsigned);
void NColAddLoad(tagNCOLREGION *, unsigned, unsigned, unsigned, unsigned);

struct JumpTuple : Tuple {
    int field_38;
    void *field_3c;                                 // 0x3c
};

// A branch without a condition list still takes one when its opcode is 0x54d or a conditional machine jump.
static __forceinline int IsConditionalJump(unsigned opcode)
{
    if (opcode == 0x54d) return 1;
    if (opcode <= 0x5bb) return 0;
    if (opcode >= 0x71d) return 0;
    if (opcode == 0x627 || opcode == 0x63f || opcode == 0x6ae || opcode == 0x6af) return 0;
    return 1;
}

// @ 0x100c9a40 open 91% layout: the opcode tests stand after the return and in the cold piece; the original spills sym at entry and keeps the position in edi
int NColRepositionLoad(tagSYM *sym, unsigned position, unsigned a3, unsigned block,
                       tagNCOLLIFETIME *life, tagNCOLREGION *r1, tagNCOLREGION *r2)
{
    Tuple *t = tls_f654[position];
    if (!((1 << t->kind) & 0xa0000) || t->kind != 0x11)
        return 0;
    if (!((JumpTuple *)t)->field_3c && !IsConditionalJump(t->opcode))
        return 0;
    if (tls_f654[tls_f648[block].field_24 + 1]->kind != KIND_LABEL)
        return 0;
    if (!NColFindFirstOverlappingAvailRegion(sym, position, position))
        return 0;
    if (NColTupInOtherRegion((tagNCOLREGION *)life->field_8, position))
        return 0;
    if (NColTupInOtherRegion(r2, position))
        return 0;
    if (NColPhysregInOprList(t->src, position, sym))
        return 0;
    NColInsertTupRegion(r1, position, position);
    NColAddLoad(r1, position, 0, a3, 0x10);
    life->field_4c |= 0x100;
    return 1;
}
