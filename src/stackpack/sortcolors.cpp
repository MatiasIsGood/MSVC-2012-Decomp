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

// @ 0x101884a0 forced 0,15,16,1,2,3,4,6,12,13,14,5~,10,11,7,8,9; frame align pad; prio _first$1 25; reg t303#2 edi
void StackPack::QSortColors(int first, int last, int ascending)
{
    while (first < last) {
        SwapColors(first, (last + first) / 2);
        int split = first;
        for (int i = first + 1; i <= last; ++i) {
            StackColor *pivot = &colors[first];
            StackColor *item = &colors[i];
            if (pivot->group == item->group) {
                // Two tests in the original too: equal, then greater or equal.
                if (pivot->score * 1000 / pivot->size == item->score * 1000 / item->size
                    || pivot->score * 1000 / pivot->size >= item->score * 1000 / item->size)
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
