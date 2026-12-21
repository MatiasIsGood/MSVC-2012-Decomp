// Reference pairs in the vectoriser's data-dependence graph.
#include "vect.h"

struct tagBLOCK {
    char field_0[0xac];
    Tuple *loop;
};
struct tagDDReference {
    char field_0[8];
    Tuple *statement;
    tagBLOCK *block;
    int field_10;
};
class DataDependence {
    static bool DD_DetermineCommonLoops(tagDDReference *, tagDDReference *, Tuple **const, int *);
};

static VectInfo *info(Tuple *loop)
{
    return (VectInfo *)loop->field_3c;
}

static unsigned char &marked(Tuple *loop)
{
    return *(unsigned char *)&loop->field_24;
}

// References in different inner loops must share an enclosing loop.
// @ 0x100ed270 open 95% other: direct byte compares replace the two mark loads and tests, and the shared return moves
bool DataDependence::DD_DetermineCommonLoops(tagDDReference *a, tagDDReference *b,
                                              Tuple **const loops, int *common)
{
    Tuple *left = a->block->loop;
    Tuple *right = b->block->loop;
    int count;
    if (left == right) {
        count = 1;
        for (; left; left = info(left)->outer) {
            int level = info(left)->level;
            if (level >= 8)
                return false;
            loops[level] = left;
            ++count;
        }
    } else {
        for (Tuple *t = left; t; t = info(t)->outer)
            marked(t) = 0;
        for (Tuple *t = right; t; t = info(t)->outer)
            marked(t) = false;
        count = 1;
        for (; left; left = info(left)->outer)
            marked(left) = 1;
        for (; right; right = info(right)->outer)
            if (marked(right))
                break;
        if (marked(right)) {
            for (; right; right = info(right)->outer) {
                int level = info(right)->level;
                if (level >= 8)
                    return false;
                loops[level] = right;
                ++count;
            }
        } else {
            count = -1;
        }
    }
    *common = count - 1;
    return *common < 8;
}
