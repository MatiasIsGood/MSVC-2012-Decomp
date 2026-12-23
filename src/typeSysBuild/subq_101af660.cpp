// @ 0x101af660 open 86% layout: the plain vector instantiation has every piece, but the profile's cold blocks (shift/fill/copy_backward arm) are inline in ours and the frame is 4 bytes short; `counts ... fill` with `speed off` changed the entry instead of restoring the order.
// std::vector<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<
//     std::pair<unsigned short *const, TypeSystem::PdbTRP *>>>>,
//     std::_Wrap_alloc<UTCPoolAllocator<37, std::_List_unchecked_iterator<...>>>>::_Insert_n
// from typeSysBuild.obj: the fill insert of the map's bucket vector.
// build: ltcg
#include "pool.h"
#include <list>
#include <vector>
#include <utility>

namespace TypeSystem { class PdbTRP; }

typedef std::pair<unsigned short *const, TypeSystem::PdbTRP *> PdbPair;
typedef std::_List_val<std::_List_simple_types<PdbPair> > PdbVal;
typedef std::_List_unchecked_iterator<PdbVal> PdbIter;
typedef std::_Wrap_alloc<UTCPoolAllocator<37, PdbIter> > PdbAlloc;
typedef std::vector<PdbIter, PdbAlloc> PdbVec;

void use_insert(PdbVec &v, PdbVec::const_iterator where, unsigned count, const PdbIter &val)
{
    v.insert(where, count, val);
}

template class std::vector<PdbIter, PdbAlloc>;
