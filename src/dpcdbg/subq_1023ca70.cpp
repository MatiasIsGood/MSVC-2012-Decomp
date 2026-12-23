// @ 0x1023ca70 open 98% regalloc: the original keeps `this` in ebx and _Newnode in edi; here they swap (this=edi, _Newnode=ebx). Forcing prio/reg did not reproduce it.
// std::_Tree<_Tmap_traits<...> >::_Insert_at for the LocalSymInfo map from dpcdbg.obj.
// Hand-declared std pieces. The rebalancing helpers in the original were folded
// across tree instantiations by the link (ICF), so its calls carry the surviving
// names; they are declared on their own tree types here and called through them.
#include "pool.h"

class CompareUTFStrings;
struct LocalSymInfo {
    unsigned field_0;
    void *ranges[3];
};

namespace std {

template<class _Val, class _Void> struct _Tree_node {
    _Tree_node *_Left;
    _Tree_node *_Parent;
    _Tree_node *_Right;
    char _Color;
    char _Isnil;
    _Val _Myval;
};

template<class _Val> struct _Tree_simple_types {
    typedef _Tree_node<_Val, void *> _Node;
    typedef _Node *_Nodeptr;
};

template<class _Val_types> class _Tree_val {
public:
    typedef typename _Val_types::_Nodeptr _Nodeptr;
    _Nodeptr _Myhead;
    unsigned int _Mysize;
};

template<class _Mytree> class _Tree_iterator {
public:
    _Tree_iterator(typename _Mytree::_Nodeptr _Pnode) : _Ptr(_Pnode) {}
    typename _Mytree::_Nodeptr _Ptr;
};

template<class _Kty, class _Ty, class _Pr, class _Alloc, bool _Mfl> class _Tmap_traits {
public:
    typedef _Kty key_type;
    typedef _Ty mapped_type;
    typedef _Pr key_compare;
    typedef _Alloc allocator_type;
    typedef pair<const _Kty, _Ty> value_type;
};

template<class _Kty, class _Pr, class _Alloc, bool _Mfl> class _Tset_traits {
public:
    typedef _Kty key_type;
    typedef _Pr key_compare;
    typedef _Alloc allocator_type;
    typedef _Kty value_type;
};

__declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char *);

template<class _Traits> class _Tree
    : public _Tree_val<_Tree_simple_types<typename _Traits::value_type> > {
public:
    typedef typename _Traits::value_type value_type;
    typedef _Tree_node<value_type, void *> *_Nodeptr;
    typedef _Tree_iterator<_Tree_val<_Tree_simple_types<value_type> > > iterator;

    enum _Redbl { _Red, _Black };

    static _Nodeptr &_Left(_Nodeptr _Pnode) { return _Pnode->_Left; }
    static _Nodeptr &_Parent(_Nodeptr _Pnode) { return _Pnode->_Parent; }
    static _Nodeptr &_Right(_Nodeptr _Pnode) { return _Pnode->_Right; }
    static char &_Color(_Nodeptr _Pnode) { return _Pnode->_Color; }

    _Nodeptr &_Root() { return this->_Myhead->_Parent; }
    _Nodeptr &_Lmost() { return this->_Myhead->_Left; }
    _Nodeptr &_Rmost() { return this->_Myhead->_Right; }

    unsigned int max_size() const { return (unsigned int)-1 / sizeof(_Tree_node<value_type, void *>); }

protected:
    template<class> friend class _Tree;
    void _Destroy_if_not_nil(_Nodeptr);
    void _Lrotate(_Nodeptr);
    void _Rrotate(_Nodeptr);

    template<class _Valty, class _Nodety>
    iterator _Insert_at(bool _Addleft, _Nodeptr _Wherenode, _Valty &&_Val, _Nodety _Node);
};

typedef _Tmap_traits<unsigned int, long, less<unsigned int>, UTCPoolAllocator<8, pair<unsigned int, long> >, false> _SymTag_traits;
typedef _Tree<_SymTag_traits> _SymTag_tree;
typedef _Tset_traits<unsigned long, less<unsigned long>, UTCPoolAllocator<8, unsigned long>, false> _Range_traits;
typedef _Tree<_Range_traits> _Range_tree;

typedef _Tmap_traits<const unsigned char *, LocalSymInfo, CompareUTFStrings,
    UTCPoolAllocator<8, pair<const unsigned char *, LocalSymInfo> >, false> _LocalSym_traits;

template<class _Traits>
template<class _Valty, class _Nodety>
typename _Tree<_Traits>::iterator
_Tree<_Traits>::_Insert_at(bool _Addleft, _Nodeptr _Wherenode, _Valty &&_Val, _Nodety _Node)
{   // add node with value next to _Wherenode, to left if _Addleft
    unsigned int _Size = this->_Mysize;  // the original kept the count in a register across the check
    if (max_size() - 1 <= _Size)
        {   // tree would get too big, fail
        _Destroy_if_not_nil(_Node);
        _Xlength_error("map/set<T> too long");
        }
    _Nodeptr _Newnode = _Node;   // the original's whole-program link proved _Node is never nil here
    this->_Mysize = _Size + 1;
    _Newnode->_Parent = _Wherenode;

    if (_Wherenode == this->_Myhead)
        {   // first node in tree, just set head values
        _Root() = _Newnode;
        _Lmost() = _Newnode;
        _Rmost() = _Newnode;
        }
    else if (_Addleft)
        {   // add to left of _Wherenode
        _Left(_Wherenode) = _Newnode;
        if (_Wherenode == _Lmost())
            _Lmost() = _Newnode;
        }
    else
        {   // add to right of _Wherenode
        _Right(_Wherenode) = _Newnode;
        if (_Wherenode == _Rmost())
            _Rmost() = _Newnode;
        }

    for (_Nodeptr _Pnode = _Newnode;
        _Color(_Parent(_Pnode)) == _Red; )
        if (_Parent(_Pnode) == _Left(_Parent(_Parent(_Pnode))))
            {   // fixup red-red in left subtree
            _Wherenode = _Right(_Parent(_Parent(_Pnode)));
            if (_Color(_Wherenode) == _Red)
                {   // parent has two red children, blacken both
                _Color(_Parent(_Pnode)) = _Black;
                _Color(_Wherenode) = _Black;
                _Color(_Parent(_Parent(_Pnode))) = _Red;
                _Pnode = _Parent(_Parent(_Pnode));
                }
            else
                {   // parent has red and black children
                if (_Pnode == _Right(_Parent(_Pnode)))
                    {   // rotate right child to left
                    _Pnode = _Parent(_Pnode);
                    // ICF: the link kept the map<unsigned int, long> name for this helper.
                    ((_SymTag_tree *)this)->_Lrotate((_SymTag_tree::_Nodeptr)_Pnode);
                    }
                _Color(_Parent(_Pnode)) = _Black;   // propagate red up
                _Color(_Parent(_Parent(_Pnode))) = _Red;
                // ICF: the link kept the set<unsigned long> name for this helper.
                ((_Range_tree *)this)->_Rrotate((_Range_tree::_Nodeptr)_Parent(_Parent(_Pnode)));
                }
            }
        else
            {   // fixup red-red in right subtree
            _Wherenode = _Left(_Parent(_Parent(_Pnode)));
            if (_Color(_Wherenode) == _Red)
                {   // parent has two red children, blacken both
                _Color(_Parent(_Pnode)) = _Black;
                _Color(_Wherenode) = _Black;
                _Color(_Parent(_Parent(_Pnode))) = _Red;
                _Pnode = _Parent(_Parent(_Pnode));
                }
            else
                {   // parent has red and black children
                if (_Pnode == _Left(_Parent(_Pnode)))
                    {   // rotate left child to right
                    _Pnode = _Parent(_Pnode);
                    // ICF: the link kept the set<unsigned long> name for this helper.
                    ((_Range_tree *)this)->_Rrotate((_Range_tree::_Nodeptr)_Pnode);
                    }
                _Color(_Parent(_Pnode)) = _Black;   // propagate red up
                _Color(_Parent(_Parent(_Pnode))) = _Red;
                // ICF: the link kept the map<unsigned int, long> name for this helper.
                ((_SymTag_tree *)this)->_Lrotate((_SymTag_tree::_Nodeptr)_Parent(_Parent(_Pnode)));
                }
            }
    _Color(_Root()) = _Black;   // root is always black
    return iterator(_Newnode);
}

} // namespace std

struct LocalSymMap : std::_Tree<std::_LocalSym_traits> {
    void insert(value_type &_Val) { this->_Insert_at(false, this->_Rmost(), _Val, this->_Rmost()); }
};

void InsertLocalSym(LocalSymMap &symmap, LocalSymMap::value_type &entry)
{
    symmap.insert(entry);
}





