// build: ltcg /D_HAS_EXCEPTIONS=0
// @ 0x1018b4f0 forced 0,4,5,6,7,8,13/1,2,3,9,10,11,12
// Library tree member from dbg.obj: _Tree::_Insert_nohint for the tagMOD -> unsigned long map.
// The comparator and the iterator comparison are real calls in the original, so they are
// kept out of line here.
#include "pool.h"
#include <map>
#include <utility>

struct tagMOD;

typedef std::map<tagMOD *, unsigned long, std::less<tagMOD *>,
    UTCPoolAllocator<4, std::pair<tagMOD *, unsigned long> > > ModMap;
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<tagMOD * const, unsigned long> > > ModVal;

// The original keeps both of these as calls instead of inlining them.
namespace std {
template <> __declspec(noinline) bool less<tagMOD *>::operator()(
    tagMOD *const &left, tagMOD *const &right) const
{
    return left < right;
}

template <> __declspec(noinline) bool _Tree_const_iterator<ModVal>::operator==(
    const _Tree_const_iterator<ModVal> &right) const
{
    return this->_Ptr == right._Ptr;
}
}

template class std::map<tagMOD *, unsigned long, std::less<tagMOD *>,
    UTCPoolAllocator<4, std::pair<tagMOD *, unsigned long> > >;
