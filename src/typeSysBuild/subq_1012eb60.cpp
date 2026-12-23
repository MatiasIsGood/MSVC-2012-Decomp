// build: ltcg
// @ 0x1012eb60 open 86% inline: the original keeps _Umove/_Ufill/_Fill/_Copy_backward/_Xlen/_Grow_to/_Orphan_all as calls, ours inlines them (would need many per-site inline forces)
// std::vector<std::_List_unchecked_iterator<_List_val<_List_simple_types<pair<unsigned int const, pair<int, long> > > > >,
//     std::_Wrap_alloc<UTCPoolAllocator<36, std::_List_unchecked_iterator<...> > > >::_Insert_n
// from typeSysBuild.obj: the _Hash's bucket vector.
#include "pool.h"
#include <list>
#include <utility>
#include <vector>

typedef std::pair<unsigned int const, std::pair<int, long> > PairIPair;
typedef std::_List_simple_types<PairIPair> PairIPair_types;
typedef std::_List_val<PairIPair_types> PairIPair_list;
typedef std::_List_unchecked_iterator<PairIPair_list> PairIPair_iter;
typedef std::_Wrap_alloc<UTCPoolAllocator<36, PairIPair_iter> > PairIPair_iter_alloc;
typedef std::vector<PairIPair_iter, PairIPair_iter_alloc> PairIPair_iter_vec;
typedef std::_Vector_val<std::_Simple_types<PairIPair_iter> > PairIPair_iter_val;
typedef std::_Vector_const_iterator<PairIPair_iter_val> PairIPair_iter_citer;

template PairIPair_iter_vec::iterator PairIPair_iter_vec::_Insert_n(PairIPair_iter_citer, unsigned int, PairIPair_iter const &);
