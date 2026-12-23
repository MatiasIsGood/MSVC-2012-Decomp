// build: ltcg
// The counts of the blocks of a function, sorted.

struct tagPOGOCOUNTBUCKET {
    __int64 count;
    int number;                                         // 0x8
};

static __forceinline void Swap(tagPOGOCOUNTBUCKET &a, tagPOGOCOUNTBUCKET &b)
{
    __int64 count = a.count;
    int number = a.number;
    a.count = b.count;
    a.number = b.number;
    b.count = count;
    b.number = number;
}

// @ 0x1020dea0 open 88% regalloc: the original tests the loops at their top and computes &buckets[high] again for the last swap
void PogoFgQSortBuckets(tagPOGOCOUNTBUCKET *buckets, int low, int high)
{
    if (low >= high)
        return;
    int left = low;
    int right = high;
    int middle = (low + high) / 2;
    __int64 pivot = buckets[middle].count;
    Swap(buckets[high], buckets[middle]);
    do {
        while (buckets[left].count <= pivot && left < right)
            left++;
        while (buckets[right].count >= pivot && right > left)
            right--;
        if (left < right)
            Swap(buckets[left], buckets[right]);
    } while (left < right);
    Swap(buckets[right], buckets[high]);
    PogoFgQSortBuckets(buckets, low, left - 1);
    PogoFgQSortBuckets(buckets, right + 1, high);
}
