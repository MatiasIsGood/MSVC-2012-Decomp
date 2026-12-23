// typeSysBuild.obj: TypeSystem::ILTRP::New, the factory that fills a fresh ILTRP.
#include "pool.h"
#include <vector>
#include <unordered_map>
#include <utility>

struct tagBV;
struct tagMOD;

namespace TypeSystem {
struct OriginalTR;
class ILTRP;
}

template<int Pool, class T> T *Allocate();   // 0x101abe10, kept out of line

namespace TypeSystem {
class ILTRP {
public:
    char field_0[4];
    void *field_4;
    void *field_8;
    void *field_c;
    void *field_10;
    void *field_14;
    void *field_18;
    void *field_1c;
    int field_20;
    int field_24;

    static ILTRP *__fastcall New(
        std::vector<OriginalTR, UTCPoolAllocator<38, OriginalTR> > *,
        std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>,
            std::equal_to<unsigned int>,
            UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > > *,
        tagBV *, int, int, tagMOD *);
};
}

// @ 0x101abdd0 open 92% regalloc: the original keeps _p in ebx and the two pointer args in edi/esi; store order differs too (profile build)
TypeSystem::ILTRP *__fastcall TypeSystem::ILTRP::New(
    std::vector<TypeSystem::OriginalTR, UTCPoolAllocator<38, TypeSystem::OriginalTR> > *types,
    std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>,
        std::equal_to<unsigned int>,
        UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > > *map,
    tagBV *bv, int a, int b, tagMOD *mod)
{
    ILTRP *p = Allocate<36, ILTRP>();
    p->field_4 = 0;
    p->field_c = 0;
    p->field_14 = types;
    p->field_8 = bv;
    p->field_18 = map;
    p->field_1c = mod;
    p->field_20 = a;
    p->field_24 = b;
    return p;
}
