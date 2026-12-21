// Partition the stack colors on their class, then on the scaled
// score per unit of space within that class.
struct StackColor {
    char pad_0[8];
    int size;
    int score;
    char pad_10[8];
    unsigned char group;
};

class StackPack {
    void *automatics;
    StackColor *colors;

    __forceinline void SwapColors(int a, int b)
    {
        StackColor temp = colors[a];
        colors[a] = colors[b];
        colors[b] = temp;
    }
protected:
    void QSortColors(int, int, int);
};

// @ 0x101884a0 open 97% regalloc: partition index spills and array copies differ in the inner loop
void StackPack::QSortColors(int first, int last, int ascending)
{
    while (first < last) {
        SwapColors(first, (last + first) / 2);
        int split = first;
        for (int i = first + 1; i <= last; ++i) {
            StackColor *pivot = &colors[first];
            StackColor *item = &colors[i];
            if (pivot->group == item->group) {
                if (pivot->score * 1000 / pivot->size >= item->score * 1000 / item->size)
                    continue;
            } else if (pivot->group < item->group) {
                if (ascending)
                    continue;
            } else if (!ascending) {
                continue;
            }
            SwapColors(++split, i);
        }
        SwapColors(first, split);
        QSortColors(first, split - 1, ascending);
        first = split + 1;
    }
}
