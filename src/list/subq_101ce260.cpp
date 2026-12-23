// std::map<tagMOD *, ListerSet>::operator[](tagMOD *&&) from list.obj.
// build: ltcg /EHs-c-
// The original c2.dll was built with exceptions off in the STL.
#define _HAS_EXCEPTIONS 0
#include "fleet/list_s050.h"
#include <set>
#include <map>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
typedef std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > > ListerMap;

// c2 inlines these in the plain header build; the original keeps the calls, so leave them out of line.
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<tagMOD *const, ListerSet> > > ListerMapVal;
template<> __declspec(noinline) bool std::_Tree_const_iterator<ListerMapVal>::operator==(
    const std::_Tree_const_iterator<ListerMapVal> &_Right) const
{
    return this->_Ptr == _Right._Ptr;
}
template<> __declspec(noinline) bool std::less<tagMOD *>::operator()(tagMOD *const &_Left, tagMOD *const &_Right) const
{
    return _Left < _Right;
}
template<> __declspec(noinline) std::_Tree_alloc<false, std::_Tree_base_types<LISTER_BUFFER *,
    UTCPoolAllocator<8, LISTER_BUFFER *> > >::_Tree_alloc(const UTCPoolAllocator<8, LISTER_BUFFER *> &);
template<> __declspec(noinline) void ListerSet::_Tidy();

// @ 0x101ce260 open 78% inline: pair ctor and insert<_Valty> inlined; original STL revision differs
template<> ListerSet &ListerMap::operator[](tagMOD *&&_Keyval)
{
    iterator _Where = this->lower_bound(_Keyval);
    if (_Where == this->end() || this->_Getcomp()(_Keyval, this->_Key(_Where._Mynode())))
        _Where = this->insert(_Where, std::pair<tagMOD *, ListerSet>(_Keyval, ListerSet()));
    return _Where->second;
}
template class std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > >;
