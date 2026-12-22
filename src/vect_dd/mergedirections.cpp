// Direction vectors encode one two-bit relation for each loop level.
struct DVLIST {
    int count;
    unsigned *directions;
};

char *getmem(unsigned pool, unsigned size);
class DataDependence {
    static DVLIST *DD_MergeDirectionVectors(DVLIST *, DVLIST *, int, char *const);
};

static __forceinline unsigned getDirection(unsigned vector, int shift)
{
    unsigned direction = (vector >> shift) & 3;
    // Keeps this mask and the one in setDirection apart, as in the original.
    __assume(direction <= 3);
    return direction;
}

static __forceinline unsigned setDirection(unsigned vector, int shift, unsigned direction)
{
    unsigned bits = direction & 3;
    vector &= ~(3u << shift);
    return vector | (bits << shift);
}

// The left vector supplies the unselected dimensions of each product.
// @ 0x100ed870 forced 0,1,2,3,4,5,7,8,9,10,11,12/6
DVLIST *DataDependence::DD_MergeDirectionVectors(DVLIST *left, DVLIST *right,
                                                int count, char *const levels)
{
    int m = right->count;
    int n = left->count;
    DVLIST *result = (DVLIST *)getmem(0x21, sizeof(DVLIST));
    result->directions = (unsigned *)getmem(0x21, m * n * sizeof(unsigned));
    int out = 0;
    for (int j = 0; j < m; ++j) {
        for (int i = 0; i < n; ++i) {
            unsigned a = left->directions[i];
            unsigned b = right->directions[j];
            for (int k = 0; k < count; ++k) {
                int level = levels[k];
                int shift = 2 * level;
                unsigned direction = getDirection(b, shift);
                a = setDirection(a, shift, direction);
                if (int((a >> 28) & 7) < level)
                    a = (a & 0xfffffff) | ((level & 7u) << 28);
            }
            result->directions[out++] = a;
        }
    }
    result->count = out;
    return result;
}
