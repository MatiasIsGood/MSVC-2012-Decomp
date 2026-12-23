// build: ltcg /EHs-c-
// @ 0x10191670 open 76% other: the original's profile build dropped the try/catch EH prolog of _Insert_n; the real header keeps it (LTCG does not remove it) 76%
// std::vector<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<
//     std::pair<unsigned long const, std::pair<tagMOD *, tagSYMBOL *> > > > >,
//     std::_Wrap_alloc<UTCPoolAllocator<34, std::_List_unchecked_iterator<...> > > >::_Insert_n
// from typeSysBuild.obj (the unordered_multimap<unsigned long, pair<tagMOD *, tagSYMBOL *> > bucket vector).
#include "pool.h"
#include <vector>
#include <list>
#include <utility>

struct tagMOD;
struct tagSYMBOL;

typedef std::pair<unsigned long const, std::pair<tagMOD *, tagSYMBOL *> > Value;
typedef std::_List_simple_types<Value> SimpleTypes;
typedef std::_List_val<SimpleTypes> ListVal;
typedef std::_List_unchecked_iterator<ListVal> ListIter;
typedef std::_Wrap_alloc<UTCPoolAllocator<34, ListIter> > WrapAlloc;
typedef std::vector<ListIter, WrapAlloc> VecIter;

template class std::vector<ListIter, WrapAlloc>;
