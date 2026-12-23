// btopt.obj: turn the matched interval groups into split regions.
// Each record in the output array is a SPLIT_REGION: a [low, high] range with
// a cost and a leaf flag, consumed by BtCodeGen.

struct BTINTERVAL {
    __int64 low;                 // 0x00
    __int64 high;                // 0x08
    __int64 field_10;            // 0x10
};

struct SPLIT_REGION {
    __int64 low;                 // 0x00
    __int64 high;                // 0x08
    __int64 count;               // 0x10
    unsigned short isLeaf;       // 0x18
    int field_1c;                // 0x1c
};

class btopt {
    char field_0[0x5c];
    int isUnsigned;              // 0x5c
    char field_60[0x278 - 0x60];
    BTINTERVAL intervals[0x104];  // 0x278
    unsigned short count[2];     // 0x1ad8
    char field_1adc[0x1b00 - 0x1adc];
    SPLIT_REGION out[131];       // 0x1b00
    short outCount;              // 0x2b60
    unsigned short matchMap[2][131];  // 0x2b62
    char field_2d6e[0x2da8 - 0x2d6e];
    int hasProfile;              // 0x2da8

    int less(__int64 a, __int64 b);
    int lesseq(__int64 a, __int64 b);
    void BtCodeGenBasedOnMatch(short group);
};

unsigned __int64 __fastcall bitMasks(int low, int high);
extern "C" unsigned long long aullshr(unsigned long long, unsigned);

// @ 0x10043370 open 76% other: the merge path's 64-bit mask/cost computation is only approximated
void btopt::BtCodeGenBasedOnMatch(short group)
{
    int n = count[group];
    BTINTERVAL *iv = &intervals[group * 130];
    unsigned short *match = matchMap[group];

    for (int i = n; --i >= 0; ) {
        int x = match[i];
        SPLIT_REGION *r;
        if (x == i) {
            r = &out[++outCount];
            r->isLeaf = 0;
            r->count = iv[i].field_10;
            r->low = iv[i].low;
            r->high = iv[i].high;
        } else {
            __int64 diff = (__int64)0x3f - iv[i].high;
            __int64 mask = 0;
            __int64 cost = 0;
            __int64 lo;
            if (i >= x) {
                for (int j = i; j >= x; --j) {
                    mask |= (__int64)bitMasks((int)(iv[j].low + diff), (int)(iv[j].high + diff));
                    if (hasProfile)
                        cost += iv[j].field_10;
                    else if (cost < iv[j].field_10)
                        cost = iv[j].field_10;
                }
                if (!lesseq(0, iv[x].low) || !less(iv[i].high, 0x40))
                    continue;
                lo = (__int64)aullshr((unsigned long long)mask, (unsigned)diff);
            } else {
                lo = (__int64)aullshr((unsigned long long)mask, (unsigned)(diff + iv[x].low));
            }
            r = &out[++outCount];
            r->low = lo;
            r->high = 0;
            r->count = cost;
            r->isLeaf = 1;
        }
    }
}
