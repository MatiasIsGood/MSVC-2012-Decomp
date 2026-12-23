// @ 0x10239f80 open 100% regalloc: the empty comparator base's address is kept in ebx across the less call; the original passes it in ecx without preserving it (c2 there knew the callee never reads the address)
// std::_Tree<_Tmap_traits<unsigned int, long, std::less<unsigned int>,
// UTCPoolAllocator<8, std::pair<unsigned int, long> >, false> >::_Lbound, reached
// from map::lower_bound. Walks left while the node's key is not less than the key,
// remembering the last such node. The comparator is an empty base, so the call
// passes `this` in ecx (no temporary is materialized), as the original does.

template<int Pool, class T> class UTCPoolAllocator;

namespace std {

template<class T> struct less {
    bool operator()(const T &_Left, const T &_Right) const { return _Left < _Right; }
};

template<class K, class V, class Pr, class Alloc, bool Mfl>
class _Tmap_traits {
public:
    typedef K key_type;
    typedef V mapped_type;
};

template<class A, class B> struct pair { A first; B second; };

template<class V, class Voidptr>
struct _Tree_node {
    _Tree_node *_Left;
    _Tree_node *_Parent;
    _Tree_node *_Right;
    char _Color;
    char _Isnil;
    V _Myval;
};

template<class Traits>
class _Tree : public less<typename Traits::key_type> {
public:
    typedef typename Traits::key_type key_type;
    typedef _Tree_node<pair<const key_type, typename Traits::mapped_type>, void *> *_Nodeptr;
protected:
    _Nodeptr _Lbound(const key_type &_Keyval);
    _Nodeptr _Myhead;
};

} // namespace std

typedef std::_Tmap_traits<unsigned int, long, std::less<unsigned int>,
                         UTCPoolAllocator<8, std::pair<unsigned int, long> >, false> _Traits_ij;

#pragma inline_depth(0)
std::_Tree<_Traits_ij>::_Nodeptr std::_Tree<_Traits_ij>::_Lbound(const unsigned int &_Keyval)
{
    _Nodeptr _Wherenode = _Myhead;	// end() if search fails
    _Nodeptr _Pnode = _Myhead->_Parent;
    while (!_Pnode->_Isnil)
        if ((*this)(_Pnode->_Myval.first, _Keyval))
            _Pnode = _Pnode->_Right;	// descend right subtree
        else
        {	// _Pnode not less than _Keyval, remember it
            _Wherenode = _Pnode;
            _Pnode = _Pnode->_Left;	// descend left subtree
        }
    return _Wherenode;
}
