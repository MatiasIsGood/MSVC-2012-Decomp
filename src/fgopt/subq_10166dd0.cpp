// build: ltcg
// @ 0x10166dd0 open 93% layout: profile-rotated block order (loop body after the exit path); registers and joins differ
// Library tree member from fgopt.obj. The comparator and the iterator comparison are real calls in
// the original, so they are kept out of line here.
#define _HAS_EXCEPTIONS 0
#include "tuple.h"
#include "pool.h"
#include <map>
#include <utility>
#include <vector>

struct DtorMapSorter {
    __declspec(noinline) bool operator()(Tuple *a, Tuple *b) const
    {	// compare the tuple positions
        return (unsigned short)a->field_24 < (unsigned short)b->field_24;
    }
};
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;

namespace std {
typedef _Tree_simple_types<std::pair<Tuple *const, DtorVec> > DtorValTypes;
typedef _Tree_val<DtorValTypes> DtorVal;

template<>
bool _Tree_const_iterator<DtorVal>::operator==(const _Tree_const_iterator<DtorVal> &) const;
}

typedef std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > > DtorMap;
template class std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > >;
