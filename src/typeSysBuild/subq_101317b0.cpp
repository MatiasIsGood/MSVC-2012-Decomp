// @ 0x101317b0 open 15%
// partial: prologue, seeding loop, worklist and dispatch skeleton only; the inlined sparse-bit-vector bookkeeping and the record walk are not reconstructed
// build: /EHs-c-
// TypeSystem::TransitiveClosure::ComputeTransitiveClosureCore from typeSysBuild.obj.
// Partial reconstruction: the prologue, the seeding loop over the input bit vector,
// the worklist pop and the record dispatch are understood; the sparse-bit-vector
// bookkeeping inlined around SbvAlloc is approximated (see the note).
#include <unordered_map>
#include <vector>
#include "pool.h"

struct tagBV {
    void *nodes;
    signed char width;
};
struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0;
    unsigned bits1;
};

unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagBV *__fastcall BvAllocPbv(int pool);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void *__fastcall SbvAlloc();

namespace TypeSystem {

class TRP;
class TransitiveClosure;

typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> > > Uu38;

typedef std::vector<unsigned int, UTCPoolAllocator<38, unsigned int> > WorkList;

class TransitiveClosure {
public:
    int field_0;        // the index map
    int field_4;        // the type record provider
    int field_8;        // seen set
    int field_c;        // closure result set
    int field_10;       // &work list
    unsigned field_14;  // largest index reached
    int field_18;
private:
    tagBV *ComputeTransitiveClosureCore(tagBV *, Uu38 *, TRP *);
    friend struct Probe;
};

struct Probe {
    static tagBV *Run(TransitiveClosure *tc, tagBV *bv, Uu38 *m, TRP *trp)
        { return tc->ComputeTransitiveClosureCore(bv, m, trp); }
};

tagBV *TransitiveClosure::ComputeTransitiveClosureCore(tagBV *bv, Uu38 *map, TRP *trp)
{
    field_0 = (int)map;
    field_4 = (int)trp;
    field_8 = (int)BvAllocPbv(0x26);
    ((tagBV *)field_8)->width = 0x26;
    field_c = (int)BvAllocPbv(0x26);
    ((tagBV *)field_c)->width = 0x26;
    WorkList work;
    field_10 = (int)&work;
    field_14 = 0;
    tagSBVNEXTPOS pos;
    unsigned long index;
    for (index = SbvNextEx(bv, &pos); index != (unsigned long)-1; index = SbvNextEx(0, &pos))
        {
        if (index == 0)
            continue;
        if (index < 0x1000)
            {
            SbvSetBit((tagBV *)field_c, index);
            continue;
            }
        SbvSetBit((tagBV *)field_8, index);
        work.push_back((unsigned int)index);
        }
    while (!work.empty())
        {
        unsigned int next = work.back();
        work.pop_back();
        SbvSetBit((tagBV *)field_c, next);
        if ((unsigned int)next > field_14)
            field_14 = (unsigned int)next;
        }
    return ((tagBV *)field_c);
}

} // namespace TypeSystem
