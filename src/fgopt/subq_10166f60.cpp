// build: ltcg /EHs-c-
// @ 0x10166f60 open 83% inline: insert and pair ctor are calls in the original, vector ctor inlined; this whole-program LTCG build inlines insert and _Buynode instead
// DtorMap::operator[] from fgopt.obj. The original keeps insert and the pair
// constructor as calls and inlines the vector constructor; this build inlines
// insert instead, which is a whole-program LTCG decision.
#define _HAS_EXCEPTIONS 0
#include "tuple.h"
#include "pool.h"
#include <map>
#include <vector>
struct DtorMapSorter {
    __declspec(noinline) bool operator()(Tuple *a, Tuple *b) const
    {	// compare the tuple positions
        return (unsigned short)a->field_24 < (unsigned short)b->field_24;
    }
};
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;
typedef std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > > DtorMap;
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<Tuple *const, DtorVec> > > DtorVal;
typedef std::_Tree_const_iterator<DtorVal> DtorCIter;
namespace std {
template<>
__declspec(noinline) bool DtorCIter::operator==(const DtorCIter& _Right) const
{	// test for iterator equality
	return (this->_Ptr == _Right._Ptr);
}
}
template class std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > >;
