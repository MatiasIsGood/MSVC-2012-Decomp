// build: ltcg
// The counts of the blocks of a function, sorted, and the counts that split the blocks into parts of equal size.
#include "flow_counts.h"

__declspec(thread) ThreadBlock tls_0;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoUsingSweepDataOrPGCSpaceOverflowed;
extern "C" void *__cdecl memset(void *, int, unsigned);
struct tagPOGOCOUNTBUCKET {
    __int64 count;
    int number;                                         // 0x8: how many blocks have it
    int field_c;
};
tagPOGOCOUNTBUCKET *PogoFgGetCountBucket(tagPOGOCOUNTBUCKET **, tagPOGOCOUNTBUCKET *, __int64, int *);
CHECKED_READ(blockCount)

static __forceinline void Swap(tagPOGOCOUNTBUCKET &a, tagPOGOCOUNTBUCKET &b)
{
    __int64 count = a.count;
    int number = a.number;
    a.count = b.count;
    a.number = b.number;
    b.count = count;
    b.number = number;
}

// @ 0x1020dea0 open 89% regalloc: the original tests the loops at their top and computes &buckets[high] again for the last swap
void PogoFgQSortBuckets(tagPOGOCOUNTBUCKET *buckets, int low, int high)
{
    if (low >= high)
        return;
    int left = low;
    int right = high;
    int middle = (low + high) / 2;
    __int64 pivot = buckets[middle].count;
    Swap(buckets[high], buckets[middle]);
    for (;;) {
        while (buckets[left].count <= pivot && left < right)
            left++;
        while (buckets[right].count >= pivot && right > left)
            right--;
        if (left >= right)
            break;
        Swap(buckets[left], buckets[right]);
    }
    Swap(buckets[high], buckets[right]);
    PogoFgQSortBuckets(buckets, low, left - 1);
    PogoFgQSortBuckets(buckets, right + 1, high);
}

// @ 0x1020ed70 forced frame align on; reg _found$1 edx
void PogoFgThresholdComputation(tagFUNC *func)
{
    tagPOGOCOUNTBUCKET *byCount[256] = {0};
    tagPOGOCOUNTBUCKET *buckets =
        (tagPOGOCOUNTBUCKET *)getmem(8, tls_0.state.blockCount * sizeof(tagPOGOCOUNTBUCKET));
    int count;
    {
        tagBLOCK *block = func->graph->first;
        int found = 0;
        for (; block; block = block->next) {
            if (block->count < 0 && !PogoUsingSweepDataOrPGCSpaceOverflowed)
                tls_0.state.inconsistent = 1;
            PogoFgGetCountBucket(byCount, buckets, block->count, &found)->number++;
        }
        count = found;
    }
    if (count > 1)
        PogoFgQSortBuckets(buckets, 0, count - 1);
    tls_0.state.maximum = buckets[count - 1].count;

    int parts = 7;
    if (Read_blockCount(&tls_0.state) <= parts)
        parts = Read_blockCount(&tls_0.state);
    __int64 step = tls_0.state.maximum / parts;
    int sum = 0;
    int bucket = 0;
    int i;
    for (i = 0; i < parts - 1; i++) {
        int limit = tls_0.state.blockCount * (i + 1) / parts - 1;
        while (sum + buckets[bucket].number < limit) {
            sum += buckets[bucket].number;
            bucket++;
        }
        State()->thresholds[i] = buckets[bucket].count;
    }
    tls_0.state.thresholds[i] = tls_0.state.maximum;

    // Thresholds that are too close to the one before are dropped.
    int last = 0;
    i = 0;
    while (i < parts) {
        if (State()->thresholds[last] + step >= State()->thresholds[i]) {
            i++;
        } else {
            State()->thresholds[++last] = State()->thresholds[i];
            i++;
        }
    }
    tls_0.state.thresholdCount = 0;
    while (tls_0.state.thresholds[tls_0.state.thresholdCount++] != tls_0.state.maximum)
        ;
}
