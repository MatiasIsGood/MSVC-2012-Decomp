// @ 0x10130c40 open 19%
// TypeSystem::Merger::MergeTypes(tagBV *, unsigned, Uu38 *, TRP *, tagMOD *) from typeSysBuild.obj.
#include "pool.h"
#include <unordered_map>
#include <vector>
#include <utility>

struct tagBV;
struct tagSBV {
    unsigned field_0;
    unsigned char field_4;
    void SetBit(unsigned);
};
struct tagSBVNEXTPOS { unsigned field_0; unsigned field_4; unsigned field_8; };
struct tagMOD {
    char field_0[0x3a0];
    int field_3a0;
};

tagSBV *BvAllocPbv(unsigned);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);

namespace TypeSystem {

class LookupContext;
class TRP;
struct OriginalTR { unsigned field_0, field_4, field_8; };
struct MergedTR;
struct MergedDec2Def;
class Merger;

typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> > > Uu38;
typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > > Uu35;
typedef std::vector<OriginalTR, UTCPoolAllocator<38, OriginalTR> > Records;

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

class Merger {
public:
    int field_0;             // 0x00
    LookupContext *field_4;  // 0x04
    int field_8;             // 0x08
    tagBV *field_c;          // 0x0c
    unsigned field_10;       // 0x10
    void MergeTypes(tagBV *, unsigned int, Uu38 *, TRP *, tagMOD *);
    unsigned MergeRecord(TRP *, unsigned int, Uu38 *, tagMOD *);
};

class LookupContext {
public:
    static LookupContext *New(Records *);
    void MergeDeclarationToDefinitionMap(Uu35 *, tagMOD *);
};

} // namespace TypeSystem

void CreateTypes(TypeSystem::Uu35 *, tagBV *);
void CreateTypes(TypeSystem::LookupContext *, tagBV *);

void TypeSystem::Merger::MergeTypes(tagBV *bv, unsigned closure, Uu38 *m1, TRP *trp, tagMOD *mod)
{
    if ((char *)bv + 4 > (char *)field_10)   // capacity of the closure bit vector
        {   // cold in the original
        unsigned size = ((unsigned)bv + 4 + 0xffff) & 0xffff0000;
        field_c = (tagBV *)getmem(0x25, size);
        field_10 = size;
        }

    tagSBV *set = BvAllocPbv(0x26);
    set->field_4 = 0x26;

    if (trp->field_4 == 0)
        {   // the inner map is created on first use
        Uu35 *&slot = *(Uu35 **)&trp->field_4;
        slot = Allocate<35>(*slot);
        }

    Uu35 *m2 = (Uu35 *)trp->field_4;
    Records *records = Allocate<38>(*(Records *)(void *)m2);

    tagSBVNEXTPOS pos;
    for (unsigned idx = SbvNextEx(bv, &pos); idx != ~0u; idx = SbvNextEx(0, &pos))
        {
        if (idx >= 0x1000)
            {   // a record: merge it and remember the result
            unsigned r = MergeRecord(trp, idx, m1, mod);
            if (r != 0)
                (*m1)[idx] = r;
            }
        else
            set->SetBit(idx);
        }

    for (unsigned i = 0; i < records->size(); ++i)
        m1->lower_bound((*records)[i].field_4);

    if (field_4)
        {
        field_4->MergeDeclarationToDefinitionMap(m2, mod);
        CreateTypes(m2, (tagBV *)set);
        }
    else
        {
        field_4 = LookupContext::New(records);
        CreateTypes(field_4, (tagBV *)set);
        }
}
