// @ 0x10166a50 forced 0,1,2,6/4,3,5
// std::_Tree<...>::erase(first, last) from fgopt.obj, the destructor map.
// Hand-declared scaffolding: only what erase touches, with the layout the original
// shows (_Myhead at +0, the node's _Left at +0, the value pair at node +0x10).
// The original link folded identical COMDATs: the iterator comparisons carry the
// std::_String_const_iterator<char> names. These minimal declarations give the
// same mangled names; nothing here runs.

class Tuple;

template<int Pool, class T> class UTCPoolAllocator;

namespace std {

template<class _Ty1, class _Ty2> struct pair {
    _Ty1 first;
    _Ty2 second;
    };

template<class _Ty, class _Alloc> class vector {
public:
    typedef _Ty value_type;
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    };

struct _Iterator_base0 {
    };

template<class _Ty> struct _Simple_types {
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef unsigned int size_type;
    };

template<class _Ty> class _String_val {
public:
    typedef _Ty value_type;
    };

template<class _Myval> class _String_const_iterator : public _Iterator_base0 {
public:
    typedef _String_const_iterator<_Myval> _Myiter;
    typedef typename _Myval::value_type value_type;

    _String_const_iterator(value_type *_Ptrarg = 0) : _Ptr(_Ptrarg) { }

    __declspec(noinline) bool operator==(const _Myiter &) const;
    __declspec(noinline) bool operator!=(const _Myiter &) const;

    value_type *_Ptr;
    };

template<class _Myval>
bool _String_const_iterator<_Myval>::operator==(const _Myiter &_Right) const
    {   // the original link kept one body for the tree and the string iterators
    return (_Ptr == _Right._Ptr);
    }

template<class _Myval>
bool _String_const_iterator<_Myval>::operator!=(const _Myiter &_Right) const
    {   // the original link kept one body for the tree and the string iterators
    return (!(*this == _Right));
    }

template<class _Value> struct _Tree_simple_types {
    typedef _Value value_type;
    };

template<class _Value, class _Alloc> struct _Tree_node {
    _Tree_node *_Left;
    _Tree_node *_Parent;
    _Tree_node *_Right;
    unsigned _Color;
    _Value _Myval;
    };

template<class _Val_types> class _Tree_val {
public:
    typedef typename _Val_types::value_type value_type;
    typedef _Tree_node<value_type, void *> *_Nodeptr;
    _Nodeptr _Myhead;
    unsigned _Mysize;
    };

template<class _Mytree, class _Base = _Iterator_base0> class _Tree_unchecked_const_iterator : public _Base {
public:
    typedef _Tree_unchecked_const_iterator<_Mytree, _Base> _Myiter;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    __declspec(noinline) _Myiter &operator++();

    _Nodeptr _Ptr;
    };

template<class _Mytree> class _Tree_const_iterator
    : public _Tree_unchecked_const_iterator<_Mytree> {
public:
    typedef _Tree_const_iterator<_Mytree> _Myiter;
    typedef _Tree_unchecked_const_iterator<_Mytree> _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Folded;

    _Tree_const_iterator() { }
    _Tree_const_iterator(_Nodeptr _Pnode, const _Mytree *_Plist)
        { this->_Ptr = _Pnode; }                     // unchecked iterators do not adopt the tree

    __forceinline bool operator==(const _Myiter &_Right) const
        {   // folded with _Folded::operator== in the original link
        return ((const _Folded &)*this == (const _Folded &)_Right);
        }

    __forceinline bool operator!=(const _Myiter &_Right) const
        {   // folded with _Folded::operator!= in the original link
        return ((const _Folded &)*this != (const _Folded &)_Right);
        }

    __forceinline _Myiter &operator++()
        { ++(*(_Mybase *)this); return *this; }

    __forceinline _Myiter operator++(int)
        { _Myiter _Tmp = *this; ++*this; return (_Tmp); }
    };

template<class _Mytree> class _Tree_iterator : public _Tree_const_iterator<_Mytree> {
public:
    typedef _Tree_iterator<_Mytree> _Myiter;
    typedef _Tree_const_iterator<_Mytree> _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    _Tree_iterator() { }
    _Tree_iterator(_Nodeptr _Pnode, const _Mytree *_Plist) : _Mybase(_Pnode, _Plist) { }
    };

template<class _Kty, class _Ty, class _Pr, class _Alloc, bool _Mfl> class _Tmap_traits {
public:
    typedef _Kty key_type;
    typedef _Ty mapped_type;
    typedef pair<const _Kty, _Ty> value_type;
    };

template<class _Traits> class _Tree : public _Tree_val<_Tree_simple_types<typename _Traits::value_type> > {
public:
    typedef _Tree_val<_Tree_simple_types<typename _Traits::value_type> > _Myt;
    typedef _Tree_iterator<_Myt> iterator;
    typedef _Tree_const_iterator<_Myt> const_iterator;

    iterator begin()
        { return iterator(this->_Myhead->_Left, this); }
    iterator end()
        { return iterator(this->_Myhead, this); }

    void clear();
    iterator erase(const_iterator _Where);
    iterator erase(const_iterator _First, const_iterator _Last);
    };

} // namespace std

struct DtorMapSorter {
    bool operator()(Tuple *, Tuple *) const;
};

typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;
typedef std::_Tree<std::_Tmap_traits<Tuple *, DtorVec, DtorMapSorter,
    UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> >, false> > DtorTree;

DtorTree::iterator DtorTree::erase(const_iterator _First, const_iterator _Last)
{   // erase [_First, _Last)
    if (_First == begin() && _Last == end())
        {   // erase all
        clear();
        return (begin());
        }
    while (_First != _Last)
        erase(_First++);
    return (iterator(_First._Ptr, this));
}

// Keeping the erase instantiated: it is a template member, so it is emitted only when used.
typedef DtorTree::iterator (DtorTree::*DtorErase)(DtorTree::const_iterator, DtorTree::const_iterator);
DtorErase g_dtorErase = &DtorTree::erase;
