// @ 0x1012f1b0 forced frame align pad
// TypeSystem::LookupContext::New(vector<MergedDec2Def> *, TRP *, tagMOD *) from typeSysBuild.obj.
// Builds a lookup context from the declaration/definition pairs: two pooled hash maps,
// the merged pairs go into the declaration -> definition map, and the TRP is kept.
#include "pool.h"
#include <unordered_map>
#include <vector>
#include <utility>

struct tagMOD;
struct tagRICHTYPE;

namespace TypeSystem {
class TRP;

struct MergedDec2Def {
    unsigned dec;
    unsigned def;
};

typedef std::unordered_map<unsigned, tagRICHTYPE *, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<37, std::pair<unsigned, tagRICHTYPE *> > > TypeMap;
typedef std::unordered_map<unsigned, unsigned, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<37, std::pair<unsigned, unsigned> > > MergeMap;
typedef std::vector<MergedDec2Def, UTCPoolAllocator<38, MergedDec2Def> > MergedDec2DefVector;

class LookupContext {
public:
    TypeMap *typeMap;
    MergeMap *mergeMap;
    TRP *trp;
    static LookupContext *New(MergedDec2DefVector *merged, TRP *trp, tagMOD *mod);
};
}

template <int Pool, class T> T *__fastcall Allocate()
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T : 0;
}

template <int Pool, class T, class Arg> T *__fastcall Allocate(Arg &&arg)
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T(arg) : 0;
}

TypeSystem::LookupContext *TypeSystem::LookupContext::New(TypeSystem::MergedDec2DefVector *merged,
    TypeSystem::TRP *trp, tagMOD *mod)
{
    LookupContext *ctx = (LookupContext *)getmem(37, sizeof(LookupContext));
    ctx->mergeMap = Allocate<37, TypeSystem::MergeMap>();
    ctx->typeMap = Allocate<37, TypeSystem::TypeMap>(17);
    for (unsigned i = 0; i < merged->size(); ++i) {
        TypeSystem::MergedDec2Def m = (*merged)[i];
        if (m.dec != m.def)
            ctx->mergeMap->insert(TypeSystem::MergeMap::value_type(m.dec, m.def));
    }
    ctx->trp = trp;
    (void)mod;
    return ctx;
}
