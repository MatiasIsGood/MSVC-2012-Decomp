// build: ltcg /D_HAS_EXCEPTIONS=0
// @ 0x101cdf20 exact
// std::_Tree<std::_Tmap_traits<tagMOD *, std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter,
//     UTCPoolAllocator<8, LISTER_BUFFER *> >, std::less<tagMOD *>,
//     UTCPoolAllocator<8, std::pair<tagMOD *, std::set<...> > >, false> >::_Insert_nohint from list.obj.
#include "fleet/list_s050.h"
#include <map>
#include <set>
#include <utility>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
typedef std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > > ListerMap;
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<tagMOD * const, ListerSet> > > ListerVal;

// The original keeps the comparator and the iterator comparison as calls.
namespace std {

template <> __declspec(noinline) bool less<tagMOD *>::operator()(
    tagMOD * const &_Left, tagMOD * const &_Right) const
{
    return _Left < _Right;
}

template <> __declspec(noinline) bool _Tree_const_iterator<ListerVal>::operator==(
    const _Tree_const_iterator<ListerVal> &_Right) const
{
    return this->_Ptr == _Right._Ptr;
}

template <> __declspec(noinline) void _Tree<std::_Tmap_traits<tagMOD *, ListerSet,
    std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> >, false> >::_Destroy_if_not_nil(_Nodeptr _Newnode)
{   // node exists, destroy it
    this->_Getal().destroy(std::addressof(this->_Myval(_Newnode)));
    this->_Getal().deallocate(_Newnode, 1);
}

}

template class std::map<tagMOD *, ListerSet, std::less<tagMOD *>,
    UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > >;
