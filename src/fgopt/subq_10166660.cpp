// build: ltcg
// @ 0x10166660 open 93% regalloc: this and the new node take ebx/edi swapped from the original, plus profile block order
// Library tree member from fgopt.obj.
#include "tuple.h"
#include "pool.h"
#include <map>
#include <vector>
struct DtorMapSorter { bool operator()(Tuple *, Tuple *) const; };
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;
typedef std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > > DtorMap;
typedef std::_Tree<std::_Tmap_traits<Tuple *, DtorVec, DtorMapSorter,
    UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> >, false> > DtorTree;
namespace std {
template<>
void DtorTree::_Destroy_if_not_nil(DtorTree::_Nodeptr);
}
template class std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > >;
