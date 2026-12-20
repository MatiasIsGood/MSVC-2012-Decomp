// FgEliminateTailRecursions (fgopt.obj).
struct tagBLOCK;
struct tagFUNCInner {
    int field_0;
    tagBLOCK *block;              // 4
};
struct tagFUNC {
    char pad_0[4];
    int field_4;                  // 4
    tagFUNCInner *field_8;        // 8
    char pad_c[0xd8];
    unsigned field_e4;            // 0xe4
};

unsigned char __fastcall FgEliminateTailRecursionsInPredecessors(tagFUNC *f, tagBLOCK *b);

// @ 0x10189220 forced 0,1,2,4,5,3,6; reg t144 eax
unsigned char __fastcall FgEliminateTailRecursions(tagFUNC *f)
{
    if (f->field_4 == 0 && !(f->field_e4 & 0x800) &&
        ((f->field_e4 & 0x20) || !(f->field_e4 & 0x800000)) &&
        !(f->field_e4 & 0x4000000))
        return FgEliminateTailRecursionsInPredecessors(f, f->field_8->block);
    return 0;
}
