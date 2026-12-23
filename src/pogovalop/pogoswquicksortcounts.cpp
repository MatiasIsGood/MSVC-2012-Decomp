// Sorts the values of a probe by how often each was seen, most often first.
struct tagPROBEINFO { char field_0[0x10]; unsigned *count; __int64 **values; __int64 **counts; };

static __forceinline void Swap(tagPROBEINFO *info, long a, long b)
{
    __int64 count = (*info->counts)[a];
    (*info->counts)[a] = (*info->counts)[b];
    (*info->counts)[b] = count;
    long value = (long)(*info->values)[a];
    (*info->values)[a] = (*info->values)[b];
    (*info->values)[b] = value;
}
// @ 0x1021cb00 forced 0,10,1,2,3,4,5,6,7,8,9,11; frame align pad
void PogoSwQuickSortCounts(tagPROBEINFO *info, long low, long high)
{
    if (low < 0 || low >= high)
        return;
    Swap(info, low, (low + high) / 2);
    long last = low;
    for (long i = low + 1; i <= high; i++)
        if ((*info->counts)[i] > (*info->counts)[low])
            Swap(info, ++last, i);
    Swap(info, low, last);
    PogoSwQuickSortCounts(info, low, last - 1);
    PogoSwQuickSortCounts(info, last + 1, high);
}
