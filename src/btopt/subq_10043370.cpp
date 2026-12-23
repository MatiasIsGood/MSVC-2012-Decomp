// build: ltcg
// Generates the split entries of one kind from the optimal split points.
struct INTERVAL {
    __int64 low;
    __int64 high;
    __int64 cost;
};
struct BTEntry {
    int field_0, field_4, field_8, field_c, field_10, field_14;
    unsigned short field_18;
    char pad_1a[6];
};
class btopt {
public:
    char field_0[0x5c];
    int isUnsigned;                                 // 0x5c
    char field_60[0x278 - 0x60];
    INTERVAL intervalArea[1];                       // 0x278
    char field_290[0x1ad8 - 0x290];
    unsigned short kindCounts[1];                   // 0x1ad8
    char field_1ada[0x2b60 - 0x1ada];
    unsigned short entryCount;                      // 0x2b60
    unsigned short splitArea[1];                    // 0x2b62
    char field_2b64[0x2da8 - 0x2b64];
    int field_2da8;                                 // 0x2da8
private:
    int less(__int64 a, __int64 b);
    int lesseq(__int64 a, __int64 b);
    void BtCodeGenBasedOnMatch(short kind);
};
unsigned __int64 bitMasks(int low, int high);
unsigned __int64 __fastcall aullshr(unsigned __int64 value, unsigned shift);
typedef void (*InsertFn)(void *, void *);

// @ 0x10043370 open 74% regalloc: frame 0x24 vs 0x3c and register roles differ; bitMasks range walk and both entry emissions reconstructed, the signed/unsigned minimum tracking is still guesswork
void btopt::BtCodeGenBasedOnMatch(short kind)
{
    unsigned short count = kindCounts[kind];
    INTERVAL *interval = intervalArea + kind * 130;
    unsigned short *split = splitArea + kind * 131;
    int i = count - 1;
    while (i >= 0) {
        int s = split[i];
        if (s != i) {
            unsigned __int64 range = 0x3f - (unsigned __int64)interval[i].high;
            unsigned __int64 mask = 0;
            unsigned int minLo = 0, minHi = 0;
            INTERVAL *p = interval + i;
            int n = i - s + 1;
            do {
                unsigned __int64 m = bitMasks((int)(p->low + range), (int)(p->high + range));
                mask |= m;
                if (field_2da8 == 0) {
                    int hi = (int)(p->low >> 32);
                    if (minHi > hi || (minHi == hi && minLo >= (unsigned)p->low)) {
                        minLo = (unsigned)p->low;
                        minHi = hi;
                    }
                } else {
                    unsigned __int64 sum = ((unsigned __int64)minHi << 32 | minLo) + (unsigned __int64)p->low;
                    minLo = (unsigned)sum;
                    minHi = (unsigned)(sum >> 32);
                }
                p--;
            } while (--n);
            BTEntry *entry;
            if (lesseq(interval[s].low, 0) && less(interval[i].high, 0x40)) {
                unsigned __int64 m = mask >> (unsigned)range;
                entry = (BTEntry *)((char *)this + ((entryCount + 1 + 0xd8) << 5));
                entryCount++;
                entry->field_10 = minLo;
                entry->field_14 = minHi;
                entry->field_18 = 1;
                entry->field_0 = (int)m;
                entry->field_4 = (int)(m >> 32);
                entry->field_8 = 0;
                entry->field_c = 0;
            } else {
                unsigned __int64 m = mask >> (unsigned)(range + interval[s].low);
                entry = (BTEntry *)((char *)this + ((entryCount + 1 + 0xd8) << 5));
                entryCount++;
                entry->field_10 = minLo;
                entry->field_14 = minHi;
                entry->field_18 = 1;
                entry->field_0 = (int)m;
                entry->field_4 = (int)(m >> 32);
                entry->field_8 = 0;
                entry->field_c = 0;
            }
        } else {
            BTEntry *entry = (BTEntry *)((char *)this + ((entryCount + 1 + 0xd8) << 5));
            entryCount++;
            entry->field_18 = 0;
            entry->field_10 = (int)interval[i].cost;
            entry->field_14 = (int)(interval[i].cost >> 32);
            entry->field_0 = (int)interval[i].low;
            entry->field_4 = (int)(interval[i].low >> 32);
            entry->field_8 = (int)interval[i].high;
            entry->field_c = (int)(interval[i].high >> 32);
        }
        i = s - 1;
    }
}
