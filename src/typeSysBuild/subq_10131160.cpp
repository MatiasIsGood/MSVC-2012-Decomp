// @ 0x10131160 open 5%
// partial: prologue and hash-map lookup only; the record dispatch and merge logic are stubbed
// build: /EHs-c-
// TypeSystem::Merger::MergeRecord from typeSysBuild.obj.
// Partial reconstruction: the prologue and the inlined hash-map lookup are written
// with the real VC11 <unordered_map>; the record dispatch that follows is stubbed.
#include <unordered_map>
#include <utility>
#include "pool.h"

struct tagBV;

namespace TypeSystem {

class TRP {
public:
    int field_0;
    int field_4;
    tagBV *indices;
    int field_c;
    void *field_10;
    void *field_14;
};

typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> > > Uu37;

class Merger {
public:
    int field_0;
    void *field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
private:
    unsigned int MergeRecord(TRP *, unsigned int, Uu37 *);
    friend struct Probe;
};

struct Probe {
    static unsigned int Run(Merger *m, TRP *trp, unsigned int index, Uu37 *map)
        { return m->MergeRecord(trp, index, map); }
};

unsigned int Merger::MergeRecord(TRP *trp, unsigned int index, Uu37 *map)
{
    if (map != 0)
        {
        Uu37::iterator it = map->find(index);
        if (it != map->end())
            return it->second;
        }
    return field_c;
}

} // namespace TypeSystem
