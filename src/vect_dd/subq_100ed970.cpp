// DD_Test_SIV (vect_dd.obj): single-index-variable dependence test.
// Reconstructed from the listing; structs as in the neighbours (src/vect_dd/).

struct DVLIST;
struct Subscript;
struct VectInfo;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *field_0;                                 // 0x00
    Tuple *next;                                   // 0x04
    int opcode;                                    // 0x08
    unsigned char kind;                            // 0x0c
    char field_d[3];
    TupleType type;                                // 0x10
    int field_14;                                  // 0x14
    Tuple *prev;                                   // 0x18
    int field_1c;                                  // 0x1c
    char field_20[8];
    int field_28;                                  // 0x28
    int field_2c;                                  // 0x2c
    Tuple *src;                                    // 0x30
    Tuple *dst;                                    // 0x34
    void *field_38;
    void *field_3c;                                // 0x3c
};

struct VectInfo {
    Tuple *field_0;                                // 0
    Tuple *field_4;                                // 4
};

struct Subscript {
    Subscript *next;                               // 0
    void *terms;                                   // 4
    char pad_8[0x34];
    void *field_3c;                                // 0x3c
};

struct DVLIST {
    DVLIST *next;                                  // 0
    unsigned *directions;                          // 4
};

class DataDependence {
    static bool DD_Test_SIV(int, int, Tuple **const, Subscript *, Subscript *, int, int, Tuple *,
                            int, int, Tuple *, int, DVLIST *, int *, bool *);
public:
    static void DD_SetSepDirection(int, DVLIST *, int);
};

__int64 __fastcall FixIval(TupleType, int, int);
Subscript *__fastcall DD_SeperableAdjacentLoopForBounds(Subscript *, Subscript *);

// @ 0x100ed970 open 67% other: signature and the first half decoded (loops[level], VectInfo bounds, two FixIval conversions, idiv quotients/remainders, direction bit-vector updates on the DVLIST); the middle branches (which of the two spans picks '<'/'>'/'=' and the outDistance stores) are only partly recovered
bool __fastcall DataDependence::DD_Test_SIV(int level, int common, Tuple **const loops,
    Subscript *s1, Subscript *s2, int lo1, int hi1, Tuple *t1, int lo2, int hi2, Tuple *t2,
    int depth, DVLIST *list, int *outDistance, bool *outFlag)
{
    *outFlag = false;
    if (level > common)
        s1 = DD_SeperableAdjacentLoopForBounds(s1, s2);
    Tuple *loop = loops[level];
    VectInfo *info = (VectInfo *)loop->field_3c;
    int upper = 0x7fffffff;
    int lower = (int)0x80000000;
    int high = 0;
    Tuple *iv = info->field_4;
    if (((1 << iv->kind) & 0x180) != 0) {
        __int64 v = FixIval(iv->type, iv->field_28, iv->field_2c);
        upper = (int)v;
        high = (int)(v >> 32);
    }
    Tuple *iv2 = info->field_0;
    if (((1 << iv2->kind) & 0x180) != 0) {
        __int64 v = FixIval(iv2->type, iv2->field_28, iv2->field_2c);
        lower = (int)v;
        high = (int)(v >> 32);
    }
    int span = hi1 - lo1;
    if (lo1 == lo2) {
        int n = span / lo1;
        int rem = span % lo1;
        if ((rem < 0 ? -rem : rem) > upper - lower) {
            int d = span / (2 * lo1);
            outDistance[0] = d;
            *outFlag = true;
            if (d == upper || d == lower)
                return false;
            return true;
        }
        *outDistance = n;
        *outFlag = true;
        DD_SetSepDirection(n, list, level);
        return true;
    }
    if (lo1 != 0) {
        if (lo2 == 0) {
            int n = (hi1 - lo1) / lo1;
            if (upper <= n) {
                *outDistance = n;
                *outFlag = false;
                return false;
            }
        }
    }
    // direction bits of the dependence vector: three words per level
    int n = span / (2 * lo1);
    int m = span / lo1;
    unsigned mask = 3u << (2 * level);
    unsigned bit = 1u << (2 * level);
    int rem = span % lo1;
    bool same = rem == 0;
    if (m <= upper && m >= lower) {
        *outDistance = 2 * n;
        *outFlag = true;
        list->directions[0] = (list->directions[0] & ~mask) | mask;
        list->directions[1] = (list->directions[1] & ~mask) | bit;
        list->directions[2] = (list->directions[2] & ~mask) | (2u << (2 * level));
        if (n != upper && n != lower) {
            *outDistance = 2 * n;
            list->directions[0] = (list->directions[0] & ~mask) | mask;
            list->directions[1] = (list->directions[1] & ~mask) | bit;
            list->directions[2] = (list->directions[2] & ~mask) | (2u << (2 * level));
        }
    }
    if (!same)
        return false;
    *outDistance = n;
    *outFlag = true;
    DD_SetSepDirection(n, list, level);
    return true;
}
