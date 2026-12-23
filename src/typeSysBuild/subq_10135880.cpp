// @ 0x10135880 open 13%
// TypeSystem::Builder::CreateLocalTI2TypeMap(tagBV *, LookupContext *, TRP *, Uu35 *) from typeSysBuild.obj.
#include "pool.h"
#include <unordered_map>
#include <utility>

struct tagBV;
struct tagSBVNEXTPOS { unsigned field_0; unsigned field_4; unsigned field_8; };
struct tagRICHTYPE { int field_0; int field_4; int field_8; int field_c; };
struct tagMOD;

unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);

namespace TypeSystem {

class TRP;
class LookupContext;
class Builder;

typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > > Uu35;
typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> > > Ti2TypeMap;

template<int Pool, class T> T *Allocate(T &);

class TRP {
public:
    virtual void slot_0() = 0;
    virtual void Begin() = 0;
    virtual void slot_8() = 0;
    virtual void End() = 0;
    int field_4;
    tagBV *indices;
    int field_c;
};

class LookupContext {
public:
    Uu35 *field_0;
    int field_4;
    unsigned field_8;
    unsigned field_c;
};

class Builder {
public:
    int field_0;
    LookupContext *field_4;
    void CreateLocalTI2TypeMap(tagBV *, LookupContext *, TRP *, Uu35 *);
};

} // namespace TypeSystem

void TypeSystem::Builder::CreateLocalTI2TypeMap(tagBV *bv, LookupContext *ctx, TRP *trp, Uu35 *m2)
{
    if (trp->field_c == 0)
        trp->field_c = (int)Allocate<35>(*(Ti2TypeMap **)&trp->field_c);
    Ti2TypeMap *ti2 = (Ti2TypeMap *)trp->field_c;
    Uu35 *decls = ctx->field_0;

    tagSBVNEXTPOS pos = { 0, 0, 0 };
    for (unsigned idx = SbvNextEx(bv, &pos); idx != ~0u; idx = SbvNextEx(0, &pos))
        {
        Ti2TypeMap::iterator it = ti2->find(idx);
        if (it == ti2->end())
            continue;
        tagRICHTYPE *rt = it->second;
        Uu35::iterator dit = decls->find((unsigned)rt->field_c);
        if (dit == decls->end())
            continue;
        unsigned d = dit->second;
        if (d == 0)
            continue;
        (*m2)[idx] = d;
        }
}
