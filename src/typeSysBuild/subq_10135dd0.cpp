// build: ltcg
// @ 0x10135dd0 open 86% inline: _Umove and _Xlen are inlined in ours and the folded _Grow_to name differs; the original calls them
// Library vector member from typeSysBuild.obj: _Insert_n of the vector of list iterators
// (bucket vector of the unsigned int -> tagRICHTYPE * hash map).
#include "pool.h"
#include <vector>
#include <list>
#include <memory>
#include <utility>

struct tagRICHTYPE;

typedef std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<
    std::pair<unsigned int const, tagRICHTYPE *> > > > ListIter;
typedef std::_Wrap_alloc<UTCPoolAllocator<37, ListIter> > ListIterAlloc;
typedef std::vector<ListIter, ListIterAlloc> ListIterVec;

template class std::vector<ListIter, ListIterAlloc>;

void InsertN(ListIterVec &v, ListIterVec::const_iterator where, unsigned count, const ListIter &val)
{
    v.insert(where, count, val);
}
