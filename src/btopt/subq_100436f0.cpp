// @ 0x100436f0 open 96% regalloc: same blocks and frame (0x128, /GS cookie, cost[131] DP over the kind's intervals); the profile build keeps this in edx then [ebp-0x118], count in edi and the interval walk in [ebp-0x114]/[ebp-0x110], ours uses ebx for this, edx for count and shifts the diff/j slot to [ebp-0x124]; forcing the block order changes nothing
// build: /GS

struct INTERVAL {
    __int64 low;
    __int64 high;
    __int64 cost;
};

class btopt {
public:
    char field_0[0x278];
    char intervalArea[0x1ad8 - 0x278];  // INTERVAL storage at 0x278, kind stride 0xc30 (130 intervals)
    unsigned short kindCounts[1];      // 0x1ad8
    char field_1ada[0x2b62 - 0x1ada];
    unsigned short splitArea[1];       // 0x2b62, kind stride 0x106 (131 words)
private:
    int getIntervalCost(INTERVAL interval);
    unsigned short BtOptimalSplit(unsigned short kind);
};

// Picks the cheapest split points of the intervals of one kind: a small dynamic program over the
// intervals, where a split costs five more than the interval it starts from when it is worth it.
unsigned short btopt::BtOptimalSplit(unsigned short kind)
{
    unsigned short count = kindCounts[kind];
    INTERVAL *interval = (INTERVAL *)intervalArea + kind * 130;
    unsigned short *split = splitArea + kind * 131;
    if (count == 1) {
        split[0] = 0;
        return getIntervalCost(interval[0]);
    }
    if (count == 2) {
        split[0] = 0;
        split[1] = 1;
        return getIntervalCost(interval[1]) + getIntervalCost(interval[0]);
    }
    unsigned short cost[131];
    cost[0] = 0;
    for (unsigned i = 0; i < count; i++) {
        unsigned j = 0;
        while (j <= i && (unsigned __int64)(interval[i].high - interval[j].low) >= 0x40)
            j++;
        unsigned short c = getIntervalCost(interval[i]) + cost[i];
        cost[i + 1] = c;
        if (j <= i && cost[j] + 5 < c) {
            cost[i + 1] = cost[j] + 5;
            split[i] = (unsigned short)j;
        } else {
            split[i] = (unsigned short)i;
        }
    }
    return cost[count];
}
