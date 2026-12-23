// build: ltcg /D_HAS_EXCEPTIONS=0
// @ 0x1018b860 forced 0,4,1,3,5,10,11,8,13,2,6,7,9/12
// Library tree member from dbg.obj: _Tree::_Insert_nohint for the
// pair<tagMOD *, unsigned long> -> unsigned long map.
// The pair comparison spreads to the free operator< of pair, and the iterator
// comparison and operator-- are real calls in the original, so they are kept out of line here.
#include "pool.h"
#include <map>
#include <utility>

struct tagMOD;

typedef std::map<std::pair<tagMOD *, unsigned long>, unsigned long,
    std::less<std::pair<tagMOD *, unsigned long> >,
    UTCPoolAllocator<4, std::pair<std::pair<tagMOD *, unsigned long>, unsigned long> > > PairModMap;
typedef std::_Tree_val<std::_Tree_simple_types<
    std::pair<std::pair<tagMOD *, unsigned long> const, unsigned long> > > PairModVal;

namespace std {
template <> __declspec(noinline) bool operator<(
    const pair<tagMOD *, unsigned long> &_Left,
    const pair<tagMOD *, unsigned long> &_Right)
{
    return (_Left.first < _Right.first ||
        !(_Right.first < _Left.first) && _Left.second < _Right.second);
}

template <> __declspec(noinline) bool _Tree_const_iterator<PairModVal>::operator==(
    const _Tree_const_iterator<PairModVal> &_Right) const;

template <> __declspec(noinline) _Tree_unchecked_const_iterator<PairModVal> &
_Tree_unchecked_const_iterator<PairModVal>::operator--();
} // namespace std

template class std::map<std::pair<tagMOD *, unsigned long>, unsigned long,
    std::less<std::pair<tagMOD *, unsigned long> >,
    UTCPoolAllocator<4, std::pair<std::pair<tagMOD *, unsigned long>, unsigned long> > >;

void use_insert(PairModMap &m, PairModMap::value_type &v)
{
    m.insert(v);
}
