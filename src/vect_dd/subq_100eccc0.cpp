// build: ltcg
// @ 0x100eccc0 open 84% other: reconstructed from the listing; every dispatch path (ZIV/SIV/Symbolic/MIV) is present with the exact callee signatures, but the branch structure, argument lists and spills still differ and the original is profile-ordered
// The vectoriser's separable dependence test: dispatches to the ZIV/SIV/Symbolic/MIV tests.
#include "vect.h"

struct tagDDReference;
struct DVLIST {
    int count;
    unsigned *directions;
};

class DataDependence {
    static bool DD_IsZIV(Subscript *a, Subscript *b);
    static bool DD_SubscriptsFromCommonLoops(int count, char levels[], int common, Tuple *loops[]);
    static bool DD_Test_ZIV(Tuple **const nest, Subscript *a, Subscript *b);
    static bool DD_IsSIV(Subscript *, Subscript *, int *, Tuple **, int *, Tuple **, int *, Tuple **,
                         int *, Tuple **, int *, bool *);
    static bool DD_Test_SIV(int, int, Tuple **const, Subscript *, Subscript *, int, int, Tuple *, int, int,
                            Tuple *, int, DVLIST *, int *, bool *);
    static bool DD_Test_Symbolic_SIV(int, Tuple **const, Subscript *, Subscript *, int, Tuple *, int, Tuple *,
                                    int, Tuple *, int, Tuple *, int, DVLIST *, Tuple **);
    static DVLIST *DD_MergeDirectionVectors(DVLIST *, DVLIST *, int, char *const);
    static bool DD_Test_MIV(int, char *const, int, Tuple **const, tagDDReference *, Subscript *,
                            tagDDReference *, Subscript *, DVLIST *, int *);
    static bool __fastcall DD_TestSeparableDependence(int n, char *const dirs, int depth,
        tagDDReference *r1, Subscript *s1, tagDDReference *r2, Subscript *s2, int common,
        Tuple **const loops, DVLIST *dvs, DVLIST **out, unsigned *a, unsigned *b, Tuple **tup);
};

bool __fastcall DataDependence::DD_TestSeparableDependence(int n, char *const dirs, int depth,
    tagDDReference *r1, Subscript *s1, tagDDReference *r2, Subscript *s2, int common,
    Tuple **const loops, DVLIST *dvs, DVLIST **out, unsigned *a, unsigned *b, Tuple **tup)
{
    bool flag = false;
    Tuple *p14 = 0;
    Tuple *p10 = 0;
    bool ziv = DD_IsZIV(s1, s2);
    Tuple *p20;
    int l18;
    int l1c;
    int l24;
    int l28;
    dvs->count = 1;
    *dvs->directions = (common & 7) << 28;
    if (!DD_SubscriptsFromCommonLoops(n, dirs, common, (Tuple **)dvs->directions))
        return false;
    if (ziv) {
        if (DD_Test_ZIV(loops, s1, s2))
            return true;
    } else if (DD_IsSIV(s1, s2, (int *)&s1, &p20, &l1c, &p14, &l18, (Tuple **)&tup, &l24, &p10, &l28, &ziv)) {
        int dir = *dirs;
        s2 = (Subscript *)dir;
        *a = dir;
        if (common < depth)
            return false;
        if (!p14 && !p10 && !p20 && !tup) {
            if (s1 == (Subscript *)l18) {
                bool res = DD_Test_SIV(dir, common, loops, s1, s2, (int)s1, l1c, (Tuple *)&depth, l18,
                                       l24, (Tuple *)&depth, (int)&depth, dvs, &depth, &flag);                if (!res)
                    return false;
                *out = DD_MergeDirectionVectors(*out, dvs, n, dirs);
                return res;
            }
            if (l18 != 1) {
                DD_Test_Symbolic_SIV((int)loops, loops, s1, s2, (int)&depth, (Tuple *)tup,
                                     l1c, (Tuple *)&p14, l18, (Tuple *)&p20, 0, (Tuple *)&p10, 0, dvs,
                                     (Tuple **)&l24);
            }
        }
        if ((int)s1 > 1) {
            /* nothing */
        } else if (l18 > 1) {
            DD_Test_MIV(n, dirs, common, loops, r1, s1, r2, s2, dvs, (int *)dirs);
        }
    }
    if (depth == 1)
        *tup = 0;
    return false;
}
