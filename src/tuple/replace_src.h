#pragma once
// The members of a tuple that the operand replacement functions use.
class Tuple {
public:
    int field_0;
    Tuple *next;                   // 0x04
    int opcode;
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d: 0x80 on a memory operand: a garbage-collected pointer
    char field_e[0xe];
    unsigned operandFlags;         // 0x1c: 0x40 in use, 0x80 a register of a memory operand
    int field_20[4];
    Tuple *src;                    // 0x30: the sources; a memory operand's base
    Tuple *dst;                    // 0x34: the destinations; a memory operand's index

    void set_isGcPtrRef(unsigned char on);
    static Tuple *UseLeaf(Tuple *leaf);
    static Tuple *FindMemRef(Tuple *t, Tuple *leaf, Tuple **parent);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static void UnlinkMemRefRegs(Tuple *t, Tuple *mem);
    static void AppendSrcMemRefRegs(Tuple *t, Tuple *mem);
    static void ReplaceMemRefReg(Tuple *t, Tuple *from, Tuple *to);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static void Free(Tuple *t);
};

// The mask in a local, returned by value, keeps the full-width `and` of the original (as in operand_links.cpp).
static __forceinline int leafKindMask(unsigned kind)
{
    int mask = (1 << kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int memRefKindMask(unsigned kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}
