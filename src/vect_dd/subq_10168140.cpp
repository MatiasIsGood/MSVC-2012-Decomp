// build: ltcg
// @ 0x10168140 open 78%
// std::_Tree<std::_Tmap_traits<tagDDSortedReferences *, std::pair<int, int>,
//     std::less<tagDDSortedReferences *>,
//     UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > >, false> >::
//     _Insert_nohint from vect_dd.obj.
// The original link folded the calls, so the declarations below carry the kept names:
//  - the tree iterator's operator== with _String_const_iterator<_String_val<_Simple_types<char>>>'s,
//  - less<tagDDSortedReferences *> with less<unsigned int>'s,
//  - _Insert_at and operator-- are separate functions, declared here with stand-in bodies.
#include <utility>
#include "pool.h"

struct tagDDSortedReferences;

namespace std {

struct _Iterator_base0 {
    };

template<class _Ty> struct _Simple_types {
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef _Ty &reference;
    typedef const _Ty *const_pointer;
    typedef const _Ty &const_reference;
    typedef unsigned int size_type;
    typedef int difference_type;
    };

template<class _Ty> class _String_val {
public:
    typedef _Ty value_type;
    };

template<class _Myval> class _String_const_iterator : public _Iterator_base0 {
public:
    typedef _String_const_iterator<_Myval> _Myiter;
    typedef typename _Myval::value_type value_type;

    _String_const_iterator(void *_Ptrarg = 0) : _Ptr(_Ptrarg) { }

    __declspec(noinline) bool operator==(const _Myiter &) const;
    __declspec(noinline) bool operator!=(const _Myiter &) const;

    void *_Ptr;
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

// The original's less<tagDDSortedReferences *> call kept the name of the less<unsigned int> body.
template<> struct less<unsigned int> {
    __declspec(noinline) bool operator()(const unsigned int &, const unsigned int &) const;
    };

}

bool std::less<unsigned int>::operator()(const unsigned int &_Left, const unsigned int &_Right) const
    {
    return (_Left < _Right);
    }

namespace std {

template<class _Value_type, class _Voidptr> struct _Tree_node {
    _Voidptr _Left;
    _Voidptr _Parent;
    _Voidptr _Right;
    char _Color;
    char _Isnil;
    _Value_type _Myval;
    };

template<class _Value_type> struct _Tree_node<_Value_type, void *> {
    typedef _Tree_node<_Value_type, void *> *_Nodeptr;
    _Nodeptr _Left;
    _Nodeptr _Parent;
    _Nodeptr _Right;
    char _Color;
    char _Isnil;
    _Value_type _Myval;
    };

template<class _Ty> struct _Tree_simple_types : public _Simple_types<_Ty> {
    typedef _Tree_node<_Ty, void *> _Node;
    typedef _Node *_Nodeptr;
    };

template<class _Mytree> class _Tree_const_iterator;
template<class _Mytree> class _Tree_iterator;

template<class _Val_types> class _Tree_val {
public:
    typedef _Tree_val<_Val_types> _Myt;
    typedef typename _Val_types::value_type value_type;
    typedef typename _Val_types::size_type size_type;
    typedef typename _Val_types::difference_type difference_type;
    typedef typename _Val_types::pointer pointer;
    typedef typename _Val_types::const_pointer const_pointer;
    typedef typename _Val_types::reference reference;
    typedef typename _Val_types::const_reference const_reference;
    typedef typename _Val_types::_Nodeptr _Nodeptr;

    typedef _Tree_const_iterator<_Myt> const_iterator;
    typedef _Tree_iterator<_Myt> iterator;

    _Tree_val() : _Myhead(0), _Mysize(0) { }

    _Nodeptr _Myhead;
    size_type _Mysize;
    };

template<class _Mytree, class _Base = _Iterator_base0> class _Tree_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef _Tree_unchecked_const_iterator<_Mytree, _Base> _Myiter;
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    _Tree_unchecked_const_iterator() { }

    _Tree_unchecked_const_iterator(_Nodeptr _Pnode, const _Mytree *)
        { _Mybase::_Ptr = _Pnode; }

    _Nodeptr _Mynode() const
        { return ((_Nodeptr)_Mybase::_Ptr); }

    __declspec(noinline) _Myiter &operator--();
    };

template<class _Mytree, class _Base>
__declspec(noinline) _Tree_unchecked_const_iterator<_Mytree, _Base> &
_Tree_unchecked_const_iterator<_Mytree, _Base>::operator--()
    {   // stand-in: the real decrement walks the red-black tree
    _Nodeptr _Pnode = _Mynode();
    if (_Pnode->_Parent)
        _Pnode = _Pnode->_Parent;
    _Mybase::_Ptr = _Pnode;
    return (*this);
    }

template<class _Mytree> class _Tree_const_iterator
    : public _Tree_unchecked_const_iterator<_Mytree> {
public:
    typedef _Tree_const_iterator<_Mytree> _Myiter;
    typedef _Tree_unchecked_const_iterator<_Mytree> _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    _Tree_const_iterator() { }

    _Tree_const_iterator(_Nodeptr _Pnode, const _Mytree *_Plist)
        : _Mybase(_Pnode, _Plist) { }

    _Myiter &operator--()
        { --(*(_Mybase *)this); return (*this); }
    };

template<class _Mytree> class _Tree_iterator
    : public _Tree_const_iterator<_Mytree> {
public:
    typedef _Tree_iterator<_Mytree> _Myiter;
    typedef _Tree_const_iterator<_Mytree> _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    _Tree_iterator() { }

    _Tree_iterator(_Nodeptr _Pnode, const _Mytree *_Plist)
        : _Mybase(_Pnode, _Plist) { }

    _Myiter &operator--()
        { --(*(_Mybase *)this); return (*this); }
    };

template<class _Kty, class _Ty, class _Pr, class _Alloc, bool _Mfl> class _Tmap_traits {
public:
    typedef _Kty key_type;
    typedef _Ty mapped_type;
    typedef pair<const _Kty, _Ty> value_type;
    typedef _Pr key_compare;
    typedef _Alloc allocator_type;
    };

template<class _Traits> class _Tree
    : public _Tree_val<_Tree_simple_types<typename _Traits::value_type> > {
public:
    typedef _Tree<_Traits> _Myt;
    typedef _Tree_val<_Tree_simple_types<typename _Traits::value_type> > _Mybase;
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef typename _Mybase::_Nodeptr _Nodeptr;
    typedef typename _Mybase::iterator iterator;
    typedef typename _Mybase::const_iterator const_iterator;
    typedef pair<iterator, bool> _Pairib;

    static const key_type &_Key(_Nodeptr _Pnode)
        { return (_Pnode->_Myval.first); }

    static const key_type &_Kfn(const value_type &_Val)
        { return (_Val.first); }

    _Nodeptr &_Root() const
        { return (this->_Myhead->_Parent); }

    char &_Isnil(_Nodeptr _Pnode) const
        { return (_Pnode->_Isnil); }

    _Nodeptr &_Left(_Nodeptr _Pnode) const
        { return (_Pnode->_Left); }

    _Nodeptr &_Right(_Nodeptr _Pnode) const
        { return (_Pnode->_Right); }

    iterator begin()
        { return (iterator(this->_Myhead->_Left, this)); }

protected:
    template<class _Valty, class _Nodety>
    _Pairib _Insert_nohint(bool _Leftish, _Valty &&_Val, _Nodety _Newnode)
        {   // try to insert node, on left if _Leftish; every instantiation here
            // is called with false, which the original's whole-program link folded
        _Nodeptr _Trynode = _Root();
        _Nodeptr _Wherenode = this->_Myhead;
        bool _Addleft = true;	// add to left of head if tree empty

        while (!_Isnil(_Trynode))
            {	// look for leaf to insert before (_Addleft) or after
            _Wherenode = _Trynode;
            _Addleft = less<unsigned int>()(
                *(const unsigned int *)&_Kfn(_Val),
                *(const unsigned int *)&_Key(_Trynode));	// favor right end
            _Trynode = _Addleft ? _Left(_Trynode)
                : _Right(_Trynode);
            }

        {	// insert only if unique
        iterator _Where = iterator(_Wherenode, this);
        if (!_Addleft)
            ;	// need to test if insert after is okay
        else if (_Where == begin())
            return (_Pairib(_Insert_at(true, _Wherenode,
                std::forward<_Valty>(_Val), _Newnode).first, true));
        else
            --_Where;	// need to test if insert before is okay

        if (less<unsigned int>()(
            *(const unsigned int *)&_Key(_Where._Mynode()),
            *(const unsigned int *)&_Kfn(_Val)))
            return (_Pairib(_Insert_at(_Addleft, _Wherenode,
                std::forward<_Valty>(_Val), _Newnode).first, true));
        else
            {	// duplicate, don't insert
            return (_Pairib(_Where, false));
            }
        }
        }

    template<class _Valty, class _Nodety>
    __declspec(noinline) _Pairib _Insert_at(bool _Addleft, _Nodeptr _Wherenode, _Valty &&_Val, _Nodety _Node);
    };

template<class _Traits>
template<class _Valty, class _Nodety>
__declspec(noinline) typename _Tree<_Traits>::_Pairib _Tree<_Traits>::_Insert_at(
    bool _Addleft, _Nodeptr _Wherenode, _Valty &&_Val, _Nodety _Node)
    {   // stand-in: the real body is a separate function (and does not always read _Val)
    _Pairib _Result(iterator(_Wherenode, this), true);
    if (_Node == 0)
        _Result.second = false;
    return (_Result);
    }

} // namespace std

typedef std::pair<tagDDSortedReferences *, std::pair<int, int> > SortedRefValue;
typedef std::pair<tagDDSortedReferences *const, std::pair<int, int> > SortedRefEntry;
typedef std::_Tmap_traits<tagDDSortedReferences *, std::pair<int, int>, std::less<tagDDSortedReferences *>,
    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > >, false> SortedRefTraits;
typedef std::_Tree<SortedRefTraits> SortedRefTree;

// odr-use the member template so its one instantiation is emitted
struct _SortedRefTreeAccess : SortedRefTree {
    void InsertNohint(bool _Leftish, value_type &_Val, _Nodeptr _Newnode)
    { this->_Insert_nohint(_Leftish, _Val, _Newnode); }
};
void insert_nohint_10168140(SortedRefTree *tree, SortedRefEntry &val, SortedRefTree::_Nodeptr node)
{
    ((_SortedRefTreeAccess *)tree)->InsertNohint(false, val, node);
}
