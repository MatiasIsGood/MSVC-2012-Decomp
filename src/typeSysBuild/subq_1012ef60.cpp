// build: ltcg
// @ 0x1012ef60 open 86% inline: the original keeps _Umove/_Ufill/_Fill/_Copy_backward/_Xlen/_Grow_to/_Orphan_all as calls, ours inlines them (would need many per-site inline forces)
// std::vector<std::_List_unchecked_iterator<_List_val<_List_simple_types<pair<unsigned int const, unsigned int> > > >,
//     std::_Wrap_alloc<UTCPoolAllocator<37, std::_List_unchecked_iterator<...> > > >::_Insert_n
// from typeSysBuild.obj: the _Hash's bucket vector.
#include "pool.h"
#include <list>
#include <utility>
#include <vector>

typedef std::pair<unsigned int const, unsigned int> PairII;
typedef std::_List_simple_types<PairII> PairII_types;
typedef std::_List_val<PairII_types> PairII_list;
typedef std::_List_unchecked_iterator<PairII_list> PairII_iter;
typedef std::_Wrap_alloc<UTCPoolAllocator<37, PairII_iter> > PairII_iter_alloc;
typedef std::vector<PairII_iter, PairII_iter_alloc> PairII_iter_vec;
typedef std::_Vector_val<std::_Simple_types<PairII_iter> > PairII_iter_val;
typedef std::_Vector_const_iterator<PairII_iter_val> PairII_iter_citer;

template PairII_iter_vec::iterator PairII_iter_vec::_Insert_n(PairII_iter_citer, unsigned int, PairII_iter const &);
#pragma inline_depth()
