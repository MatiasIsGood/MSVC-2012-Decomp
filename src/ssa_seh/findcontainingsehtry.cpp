// build: ltcg
// SsaFindContainingSehTry (ssa_seh.obj): the innermost __try region around a tuple.
class Tuple;
enum REGIONKIND { REGION_FUNCTION, REGION_1, REGION_TRY, REGION_EXCEPT };

struct tagREGION {
    int field_0;
    REGIONKIND kind;                // 0x04
    char field_8[8];
    tagREGION *parent;              // 0x10
};
struct RegionTuple {
    char field_0[0xc];
    unsigned char kind;             // 0x0c
    char field_d[0x1c - 0xd];
    tagREGION *region;              // 0x1c
};
__declspec(noreturn) void assert(const unsigned short *file, int line);

// As in rgn/rgn.cpp. It stands here because the whole-program link knows that it does not read its second argument.
__declspec(noinline) tagREGION *RgnFindParentKind(tagREGION *region, REGIONKIND)
{
    for (;;) {
        if (!region)
            break;
        if (region->kind == REGION_EXCEPT)
            break;
        region = region->parent;
    }
    return region;
}

// @ 0x101e52d0 exact
tagREGION *SsaFindContainingSehTry(Tuple *tuple)
{
    RegionTuple *t = (RegionTuple *)tuple;
    if (t->kind == 0x17)
        return 0;
    tagREGION *region = t->region;
    if (region) {
        if (region->kind > 3)
            region = RgnFindParentKind(region->parent->parent, REGION_EXCEPT);
        if (region) {
            if (region->kind != REGION_TRY && region->kind != REGION_EXCEPT) {
                assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\ssa_seh.c", 0xcc);
                __assume(0);
            }
            if (region->kind == REGION_TRY)
                region = 0;
        }
    }
    return region;
}
