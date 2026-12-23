// @ 0x10044390 open 42%
// btopt::BtSunflowerCheck: decides whether a set of intervals is a sunflower
// (all pairwise offsets equal), and records the overlapping mask when it is.

struct BTINTERVAL {
    __int64 low;                // 0x00
    __int64 high;               // 0x08
    __int64 field_10;           // 0x10
};

class btopt {
    char field_0[0x40];
    unsigned maskLow;           // 0x40
    unsigned maskHigh;          // 0x44
    char field_48[0x278 - 0x48];
    BTINTERVAL intervals[0x104]; // 0x278
    unsigned short count;       // 0x1ad8
    char field_1ada[0x1b00 - 0x1ada];
    unsigned outLow;            // 0x1b00
    unsigned outHigh;           // 0x1b04
    char field_1b08[8];
    unsigned field_1b10;        // 0x1b10
    unsigned field_1b14;        // 0x1b14

    int isPowerOfTwo(unsigned __int64 n);
    int lesseq(__int64 a, __int64 b);
    int BtIsSunflower(__int64 a, __int64 b);
    int BtFindMissingFloret(__int64 low, __int64 high);
    short BtSunflowerCheck();
};

unsigned __int64 leftShiftOne(unsigned short n);
unsigned __fastcall PosOfHighBit(unsigned __int64);

// Population count of one 32-bit word, written the way the original expands it.
static __forceinline unsigned CountBits(unsigned x)
{
    x = (x & 0x55555555) + ((x >> 1) & 0x55555555);
    x = (x & 0x33333333) + ((x >> 2) & 0x33333333);
    x = (x & 0x0f0f0f0f) + ((x >> 4) & 0x0f0f0f0f);
    x = (x & 0x00ff00ff) + ((x >> 8) & 0x00ff00ff);
    return (x & 0xffff) + (x >> 16);
}

short btopt::BtSunflowerCheck()
{
    short result = -1;
    for (int found = 0; found < 2; found++) {
        unsigned short countHere = *((unsigned short *)((char *)this + 0x1ad8) + found);
        BTINTERVAL *array = (BTINTERVAL *)((char *)this + 0x278 + found * 0xc30);
        if (countHere <= 1)
            break;
        unsigned __int64 total = 0;
        for (unsigned i = 0; i < countHere; i++)
            total += (unsigned __int64)(array[i].high - array[i].low + 1);
        if ((unsigned)total != 2 || (total >> 32) == 0) {
            if (!isPowerOfTwo(total) && !isPowerOfTwo(total + 1))
                break;
            if (BtIsSunflower(array[0].low, array[0].high))
                return (short)found;
            break;
        }
        // The first interval against the rest.
        __int64 low = array[0].low;
        __int64 high = array[0].high;
        unsigned overlapLow = 0;
        unsigned overlapHigh = 0;
        BTINTERVAL *p = array;
        for (unsigned i = 0; i < countHere; i++, p++) {
            if (lesseq(p->low, 0)) {
                p = array;
                bool split = false;
                for (unsigned j = 0; j < countHere && !split; j++, p++) {
                    unsigned lo = (unsigned)(p->low - low) & maskLow;
                    unsigned hi = (unsigned)(p->high - low) & maskHigh;
                    unsigned lo2 = (unsigned)(p->high - high) & maskLow;
                    unsigned hi2 = (unsigned)(p->high - high) & maskHigh;
                    (void)lo2;
                    (void)hi2;
                    overlapLow |= lo;
                    overlapHigh |= hi;
                    if ((lo | hi) != 0)
                        split = true;
                }
                if (!split)
                    break;
            }
        }
        unsigned a = maskLow & overlapLow;
        unsigned b = maskHigh & overlapHigh;
        if ((a & b) == 0xffffffff)
            break;
        unsigned bits = CountBits(a) + CountBits(b);
        unsigned shift = PosOfHighBit((unsigned __int64)overlapLow | ((unsigned __int64)overlapHigh << 32));
        unsigned long long one = leftShiftOne((unsigned short)(shift + 1));
        unsigned __int64 span = one - 1;
        found++;
        total = (unsigned __int64)(span | ((unsigned __int64)a | ((unsigned __int64)b << 32)));
        (void)bits;
        (void)total;
    }
    return result;
}


