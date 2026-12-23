// build: ltcg
// @ 0x1018c820 exact
// std::vector<std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> >,
//     UTCPoolAllocator<4, std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > > >::_Umove
// instantiated by a reserve() (the reallocate path), as in src/misc/subq_101d5030.cpp.
#include <vector>
#include "pool.h"

typedef std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > ULongVector;
typedef std::vector<ULongVector, UTCPoolAllocator<4, ULongVector> > NestedVector;

void __fastcall growNestedVector(NestedVector &v)
{
    v.reserve(4);
}
