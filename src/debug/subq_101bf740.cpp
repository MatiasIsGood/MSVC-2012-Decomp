// @ 0x101bf740 open 85% regalloc: this in ebx vs edi, shrink-wrapped esi save and _Val kept in memory in the original
// Library tree member from debug.obj.
// build: ltcg /Zc:wchar_t- /D_HAS_EXCEPTIONS=0
#include <map>
#include <sstream>
#include <ostream>
#include "pool.h"

struct _iobuf;

typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, UTCPoolAllocator<48, wchar_t> > WStream;

namespace std {

typedef _Tree_val<_Tree_simple_types<std::pair<_iobuf *const, WStream> > > StreamVal;
typedef _Tree_unchecked_const_iterator<StreamVal, _Iterator_base0> StreamUncheckedIt;
typedef _Tree_const_iterator<StreamVal> StreamConstIt;
typedef _Tree_iterator<StreamVal> StreamIt;
typedef _Tree_node<std::pair<_iobuf *const, WStream>, void *> StreamNode;
typedef _Tmap_traits<_iobuf *, WStream, less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, WStream> >, false> StreamTraits;
typedef _Tree<StreamTraits> StreamTree;

// Keep the small helpers as calls, as the original does.
template<> struct less<_iobuf *> {
    __declspec(noinline) bool operator()(_iobuf *const &_Left, _iobuf *const &_Right) const
    { return _Left < _Right; }
};
template<> __declspec(noinline) bool StreamConstIt::operator==(const StreamConstIt &) const;
template<> __declspec(noinline) StreamUncheckedIt &StreamUncheckedIt::operator--();
template<> __declspec(noinline) StreamUncheckedIt &StreamUncheckedIt::operator++();

#pragma inline_depth(0)
// The instantiation the original keeps as its own function.
template StreamIt StreamTree::_Insert_hint<std::pair<_iobuf *const, WStream> &, StreamNode *>(
    StreamConstIt, std::pair<_iobuf *const, WStream> &, StreamNode *);
#pragma inline_depth()

}

typedef std::map<_iobuf *, WStream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, WStream> > > StreamMap;

void use_insert_hint(StreamMap &m, StreamMap::const_iterator where, StreamMap::value_type &v)
{
    m.insert(where, static_cast<StreamMap::value_type &&>(v));
}
