// @ 0x100fe1b0 open 50%
// RgnSetParentLocBlkSet(tagFUNC *, tagLOCBLK *, short) from rgn.obj: put the chain of
// enclosing blocks of a block into the region's parent set.
// partial: only the guard and the chain walk are approximated; the set construction is a
// stand-in and the struct offsets are read off the disassembly but unverified.
struct tagLOCBLK {
    short field_0;                           // 0x00
    char field_2[6];
    tagLOCBLK *field_8;                      // 0x08
};
struct tagFUNC {
    void *field_0;                           // 0x00
    char field_4[8];
    void *field_c;                           // 0x0c
};
struct RegionState {
    char field_0[0xdcec];
    int field_dcec;
    char field_dcf0[0x113f4 - 0xdcf0];
    void *field_113f4;                       // 0x113f4 of InlineState? (tls_8 at +8)
};
extern __declspec(thread) RegionState tls_8;
extern int FWvmSafe;
extern "C" void *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall RgnSetParentLocBlkSetInit(void *);

void __fastcall RgnSetParentLocBlkSet(tagFUNC *func, tagLOCBLK *block, short level)
{
    RegionState *state = &tls_8;
    if (block == 0)
        return;
    if (state->field_dcec == 0)
        return;
    if (FWvmSafe != 0)
        return;
    if ((*(unsigned *)((char *)func->field_0 + 8) & 0x400) == 0)
        return;
    void *set = getmem(0, 8);
    if (set == 0)
        return;
    RgnSetParentLocBlkSetInit(set);
    *(void **)((char *)state->field_113f4 + 0x54) = set;
    tagLOCBLK *p = block;
    while (p->field_0 != level)
        p = p->field_8;
    // the set insert of each enclosing block
    for (p = p; p != 0; p = p->field_8)
        if (p->field_0 >= level)
            break;
}
