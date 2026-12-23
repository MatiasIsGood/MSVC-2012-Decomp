// @ 0x10042350 open 56%
// btopt::BtFindMissingFloret: the first floret index between two bitmap positions that is missing.
struct btopt {
    char pad[0x40];
    unsigned long field_40;    // 0x40
    unsigned long field_44;    // 0x44
    char pad2[0x1abc];
    unsigned long field_1b00;  // 0x1b00
    unsigned long field_1b04;  // 0x1b04
    unsigned long field_1b08;  // 0x1b08
    unsigned long field_1b0c;  // 0x1b0c
    unsigned long field_1b10;  // 0x1b10
    unsigned long field_1b14;  // 0x1b14
private:
    int BtFindMissingFloret(unsigned __int64 a, unsigned __int64 b);
};
int PosOfHighBit(unsigned long, unsigned long);
unsigned long leftShiftOne(unsigned long);

int btopt::BtFindMissingFloret(unsigned __int64 a, unsigned __int64 b)
{
    unsigned long alo = (unsigned long)a, ahi = (unsigned long)(a >> 32);
    unsigned long blo = (unsigned long)b, bhi = (unsigned long)(b >> 32);
    if (alo == blo && ahi == bhi)
        return 0;
    unsigned long mlo = field_1b00 & blo;
    unsigned long mhi = field_1b04 & bhi;
    if (mlo | mhi) {
        unsigned long sh = leftShiftOne(PosOfHighBit(mlo, mhi));
        alo |= (unsigned long)(sh - 1);
        ahi |= (unsigned long)((sh ? (sh - 1) >> 32 : 0));
        blo &= ~field_1b00;
        bhi &= ~field_1b04;
        if (bhi < ahi || (bhi == ahi && blo < alo))
            return 0;
    }
    field_1b08 = field_1b10 + blo;
    field_1b0c = (field_1b14 + bhi) & field_44;
    field_1b08 &= field_40;
    return 1;
}
