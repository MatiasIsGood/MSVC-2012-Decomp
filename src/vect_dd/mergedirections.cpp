// Direction vectors encode one two-bit relation for each loop level.
struct DVLIST {
    int count;
    unsigned *directions;
};

char *getmem(unsigned pool, unsigned size);
class DataDependence {
    static DVLIST *DD_MergeDirectionVectors(DVLIST *, DVLIST *, int, char *const);
};

static unsigned setDirection(unsigned vector, int shift, unsigned direction)
{
    return (vector & ~(3u << shift)) | ((direction & 3) << shift);
}

// The left vector supplies the unselected dimensions of each product.
// @ 0x100ed870 open 98% other: duplicate two-bit mask folds away at +0x97 and depth growth stays in the main body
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
                unsigned direction = (b >> shift) & 3;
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
