// Small global helpers of optdbg.obj.
struct DEFRANGESYMREGISTERREL {
    unsigned short reclen, rectyp, baseReg;
    unsigned short spilledUdtMember : 1, padding : 3, offsetParent : 12;
};

// @ 0x101dcf00 exact
void UnpackUdtMember(DEFRANGESYMREGISTERREL &rel, unsigned value)
{
    unsigned flag = (value >> 16) & 1;
    rel.baseReg = (unsigned short)value;
    rel.spilledUdtMember = flag;
    __assume(flag <= 1); // Keeps flag a value of its own: the original masks it here and again in the store.
    rel.offsetParent = value >> 17;
}
