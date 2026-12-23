// build: ltcg
// Runs the MIV data-dependence test by deriving required vector size, sorting loop levels, and calling DD_Try.
class Tuple;
struct tagDDReference;
struct Subscript;
struct DVLIST {
    int count;
    unsigned *directions;
};

class DataDependence {
    __declspec(noinline) static int DD_DeriveRequiredVectorSize(int n, char *const dirs);
    __declspec(noinline) static void DD_SortLoopLevels(int n, char *const dirs);
    static void DD_Try(int k, int n, char *const dirs, unsigned int vecSize, DVLIST *dvs, int c, Tuple **const tups, tagDDReference *r1, Subscript *s1, tagDDReference *r2, Subscript *s2);
    static bool DD_Test_MIV(int n, char *const dirs, int c, Tuple **const tups, tagDDReference *r1, Subscript *s1, tagDDReference *r2, Subscript *s2, DVLIST *dvs, int *out);
};

// Copies of the two callees (src/vect_dd/loops.cpp, sortlevels.cpp): the caller relies on both leaving edx alone.
int DataDependence::DD_DeriveRequiredVectorSize(int count, char levels[])
{
    int size = 0;
    for (int i = 0; i < count; ++i)
        if (levels[i] > size)
            size = levels[i];
    return size;
}

void DataDependence::DD_SortLoopLevels(int count, char *const levels)
{
    for (int i = 1; i < count; i++) {
        char level = levels[i];
        int j = i - 1;
        bool done = false;
        do {
            if (levels[j] > level) {
                levels[j + 1] = levels[j];
                j--;
                if (j < 0)
                    done = true;
            } else {
                done = true;
            }
        } while (!done);
        levels[j + 1] = level;
    }
}

// @ 0x100e9050 exact
bool DataDependence::DD_Test_MIV(int n, char *const levels, int depth, Tuple **const loops, tagDDReference *a,
    Subscript *x, tagDDReference *b, Subscript *y, DVLIST *result, int *)
{
    result->count = 0;
    unsigned vector = (DD_DeriveRequiredVectorSize(n, levels) & 7) << 28;
    DD_SortLoopLevels(n, levels);
    DD_Try(0, n, levels, vector, result, depth, loops, a, x, b, y);
    if (result->count)
        return true;
    return false;
}
