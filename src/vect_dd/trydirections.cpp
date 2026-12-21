// Enumerate feasible directions for a group of dependent dimensions.
#include "vect.h"

struct tagDDReference;
struct DVLIST {
    int count;
    unsigned *directions;
};
class DataDependence {
    static bool DD_Trapezoidal_Banerjee(unsigned, tagDDReference *, Subscript *,
                                        tagDDReference *, Subscript *, int, Tuple **const);
    static void DD_Try(int, int, char *const, unsigned, DVLIST *, int, Tuple **const,
                       tagDDReference *, Subscript *, tagDDReference *, Subscript *);
};

static unsigned setDirection(unsigned vector, int level, unsigned direction)
{
    int shift = level * 2;
    return (vector & ~(3u << shift)) | (direction << shift);
}

// @ 0x100eafd0 open 95% frame: loop rotation duplicates the Banerjee call and uses 12 local bytes rather than 16
void DataDependence::DD_Try(int index, int n, char *const levels, unsigned vector,
                            DVLIST *result, int depth, Tuple **const loops,
                            tagDDReference *a, Subscript *x, tagDDReference *b, Subscript *y)
{
    if (!DD_Trapezoidal_Banerjee(vector, a, x, b, y, depth, loops))
        return;
    if (index < n) {
        vector = setDirection(vector, levels[index], 1);
        DD_Try(index + 1, n, levels, vector, result, depth, loops, a, x, b, y);
        vector = setDirection(vector, levels[index], 3);
        DD_Try(index + 1, n, levels, vector, result, depth, loops, a, x, b, y);
        vector = setDirection(vector, levels[index], 2);
        DD_Try(index + 1, n, levels, vector, result, depth, loops, a, x, b, y);
    } else {
        result->directions[result->count++] = vector;
    }
}
