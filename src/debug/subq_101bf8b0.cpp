// @ 0x101bf8b0 open 96% regalloc: the _Insert_at return temp takes the _Val parameter slot (the original reuses the _Newnode slot); the less/iterator call targets are ICF aliases
// build: ltcg /D_HAS_EXCEPTIONS=0
// Library tree member from debug.obj. The stream type is declared here by hand (as in
// subq_101bf5f0.cpp) so that the map can be instantiated without the real non-copyable
// basic_stringstream; the comparator and the iterator comparison stay out-of-line calls.
#include "pool.h"
#include <map>
#include <utility>

struct _iobuf;

namespace std {

extern volatile int g_streamDtor;

template<class _Elem, class _Traits, class _Alloc> class basic_stringstream {
public:
    basic_stringstream() {}
    basic_stringstream(const basic_stringstream &) {}
    ~basic_stringstream();
};

template<class _Elem, class _Traits, class _Alloc>
basic_stringstream<_Elem, _Traits, _Alloc>::~basic_stringstream()
{
    g_streamDtor = 0;
}

}

volatile int std::g_streamDtor;

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > Stream;

typedef std::map<_iobuf *, Stream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, Stream> > > StreamMap;

typedef std::_Tree_val<std::_Tree_simple_types<std::pair<_iobuf * const, Stream> > > StreamTreeVal;
typedef std::_Tree<std::_Tmap_traits<_iobuf *, Stream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, Stream> >, false> > StreamTree;

namespace std {

template<>
__declspec(noinline) bool less<_iobuf *>::operator()(_iobuf *const &_Left, _iobuf *const &_Right) const
{
    return _Left < _Right;
}

template<>
__declspec(noinline) bool _Tree_const_iterator<StreamTreeVal>::operator==(
    const _Tree_const_iterator<StreamTreeVal> &_Right) const
{
    return this->_Ptr == _Right._Ptr;
}

template<>
__declspec(noinline) void _Tree<std::_Tmap_traits<_iobuf *, Stream, less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, Stream> >, false> >::_Destroy_if_not_nil(
    _Tree<std::_Tmap_traits<_iobuf *, Stream, less<_iobuf *>,
        UTCPoolAllocator<48, std::pair<_iobuf *, Stream> >, false> >::_Nodeptr _Newnode)
{
    _Newnode->_Myval.~value_type();
}

}

// An lvalue insert instantiates _Insert_nohint for a pair lvalue.
void InsertStream(StreamMap &_Map, StreamMap::value_type &_Val)
{
    _Map.insert(_Val);
}

template class std::map<_iobuf *, Stream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, Stream> > >;
