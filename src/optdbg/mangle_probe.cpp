// Small global helpers of optdbg.obj.
struct DEFRANGESYMREGISTERREL {
    unsigned short field_0, field_2, field_4;
    unsigned short packed; // flag, three reserved bits, then the register
};

// @ 0x101dcf00 open 100% regalloc: only the final or and store differ; the build combines into ax instead of dx. swap 13 changes how the reserved bits are masked.
void UnpackUdtMember(DEFRANGESYMREGISTERREL &rel, unsigned value)
{
    unsigned flag = value >> 16;
    rel.field_4 = (unsigned short)value;
    flag &= 1;
    unsigned reg = value >> 17;
    // Keep the flag and register shifts separate before packing the word.
    __assume(flag <= 1);
    __assume(reg <= 0x7fff);
    unsigned fields = (reg << 4) | (flag & 1);
    __assume(fields < 0x80000);
    rel.packed = (unsigned short)((rel.packed & 0xe) | fields);
}
