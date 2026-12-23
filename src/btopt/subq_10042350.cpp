// Finding the first missing bit of a floret (a word of the branch bitmap).
class btopt {
    char field_0[0x40];
    unsigned __int64 field_40;      // 0x40: mask of the bits in use
    char field_48[0x1b00 - 0x48];
    unsigned __int64 field_1b00;    // 0x1b00: floret bitmap
    unsigned __int64 field_1b08;    // 0x1b08: result
    unsigned __int64 field_1b10;    // 0x1b10: base
private:
    int BtFindMissingFloret(unsigned __int64 a, unsigned __int64 b);
};

unsigned __fastcall PosOfHighBit(unsigned __int64 v);
unsigned __int64 __fastcall leftShiftOne(unsigned short n);

// @ 0x10042350 open 79% regalloc: the floret halves, `this` and the 64-bit temporaries have different register homes and the frame holds one extra temporary; the algorithm itself is fully reconstructed
int btopt::BtFindMissingFloret(unsigned __int64 a, unsigned __int64 b)
{
    if (a == b) {
        field_1b08 = (field_1b10 + a) & field_40;
        return 1;
    }

    unsigned __int64 t = field_1b00 & b;
    if (t == 0) {
        field_1b08 = (field_1b10 + a) & field_40;
        return 1;
    }

    int k = PosOfHighBit(t);
    unsigned __int64 q = ~field_1b00 & (b | (leftShiftOne(k) - 1));
    unsigned qHi = (unsigned)(q >> 32), aHi = (unsigned)(a >> 32);
    unsigned qLo = (unsigned)q, aLo = (unsigned)a;

    if (qHi == aHi) {
        if (qLo < aLo)
            return 0;
    } else if (qHi < aHi) {
        field_1b08 = (field_1b10 + q) & field_40;
        return 1;
    }
    if ((field_1b00 & a) == 0) {
        field_1b08 = (field_1b10 + a) & field_40;
        return 1;
    }
    return 0;
}
