// build: ltcg
// @ 0x1012ed10 open 86% inline: _Grow_to/_Xlen keep this vector's names instead of the folded vector<unsigned int>/vector<char> ones, and _Umove stays inlined where the original calls it
// Library vector member from typeSysBuild.obj:
// std::vector<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<
//     std::pair<unsigned int const, unsigned int> > > >,
//     std::_Wrap_alloc<UTCPoolAllocator<35, std::_List_unchecked_iterator<
//         std::_List_val<std::_List_simple_types<std::pair<unsigned int const, unsigned int> > > > > >
//     >::_Insert_n, the bucket vector of the unsigned int -> unsigned int hash map.
#include "pool.h"
#include <list>
#include <unordered_map>
#include <utility>
#include <vector>

typedef std::pair<const unsigned int, unsigned int> PairCI;
typedef std::_List_simple_types<PairCI> ListSimple;
typedef std::_List_val<ListSimple> ListVal;
typedef std::_List_unchecked_iterator<ListVal> BucketIter;
typedef std::_Wrap_alloc<UTCPoolAllocator<35, BucketIter> > BucketAlloc;
typedef std::vector<BucketIter, BucketAlloc> BucketVec;

template class std::vector<BucketIter, BucketAlloc>;
