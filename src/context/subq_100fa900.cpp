// The Tree::clear of the stream map from context.obj.
#include "pool.h"

struct _iobuf;

namespace std {

template <class _Elem> struct char_traits;
template <class _Elem, class _Traits, class _Alloc> class basic_stringstream;
template <class _T> struct less;

template <class _Kty, class _Ty, class _Pr, class _Alloc, bool _Mfl>
class _Tmap_traits {
public:
    typedef _Kty key_type;
    typedef _Ty mapped_type;
};

template <class _Value, class _Void>
struct _Tree_node {
    _Tree_node *_Left;
    _Tree_node *_Parent;
    _Tree_node *_Right;
};

template <class _Traits>
class _Tree {
public:
    typedef _Tree_node<pair<const typename _Traits::key_type, typename _Traits::mapped_type>, void *> _Node;
    _Node *_Myhead;
    unsigned _Mysize;
protected:
    void _Erase(_Node *);
public:
    void clear()
    {
        _Erase(_Myhead->_Parent);
        _Myhead->_Parent = _Myhead;
        _Myhead->_Left = _Myhead;
        _Myhead->_Right = _Myhead;
        _Mysize = 0;
    }
};

}

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> > Stream;
typedef std::_Tree<std::_Tmap_traits<_iobuf *, Stream, std::less<_iobuf *>, UTCPoolAllocator<48, std::pair<_iobuf *, Stream> >, false> > StreamMap;

// @ 0x100fa900 exact
template void StreamMap::clear();
