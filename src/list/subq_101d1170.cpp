// @ 0x101d1170 forced 0,1,2,4,3,5,6; inline ??8?$_String_const_iterator@V?$_String_val@U?$_Simple_types@D@std@@@std@@@std@@QBE_NABV01@@Z no; inline ??9?$_String_const_iterator@V?$_String_val@U?$_Simple_types@D@std@@@std@@@std@@QBE_NABV01@@Z no
// std::_Tree::erase(const_iterator, const_iterator) for the
// map<tagMOD*, set<LISTER_BUFFER*, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, ...> > >
// of list.obj. The std classes are declared by hand with the shapes of the
// compiler's own <xtree> so the iterator operators stay out-of-line calls.
#include "fleet/list_s050.h"

namespace std {

template<class _Kty, class _Pr, class _Alloc> class set {
};

template<class _Vt> struct _Tree_simple_types {
    typedef _Vt value_type;
};

template<class _Ty> class _Tree_val {
public:
    typedef typename _Ty::value_type value_type;
    typedef void *_Nodeptr;
    _Nodeptr _Myhead;
    unsigned _Mysize;
};

template<class _Mytree, class _Base> class _Tree_unchecked_const_iterator {
public:
    typedef _Tree_unchecked_const_iterator<_Mytree, _Base> _Myiter;
    typedef typename _Mytree::_Nodeptr _Nodeptr;
    _Myiter &operator++();
    _Nodeptr _Ptr;
};

template<class _Mytree> class _Tree_const_iterator
    : public _Tree_unchecked_const_iterator<_Mytree, _Iterator_base0> {
public:
    typedef _Tree_const_iterator<_Mytree> _Myiter;
    typedef typename _Mytree::_Nodeptr _Nodeptr;
    using _Tree_unchecked_const_iterator<_Mytree, _Iterator_base0>::operator++;
    _Tree_const_iterator() { this->_Ptr = 0; }
    _Tree_const_iterator(_Nodeptr _Pnode, const _Mytree *) { this->_Ptr = _Pnode; }
    bool operator==(const _Myiter &) const;
    bool operator!=(const _Myiter &) const;
    _Myiter operator++(int) { _Myiter _Tmp = *this; ++*this; return _Tmp; }
};

template<class _Mytree> class _Tree_iterator : public _Tree_const_iterator<_Mytree> {
public:
    _Tree_iterator() {}
    _Tree_iterator(_Nodeptr _Pnode, const _Mytree *_Plist)
        : _Tree_const_iterator<_Mytree>(_Pnode, _Plist) {}
};

template<class _Kty, class _Ty, class _Pr, class _Alloc, bool _Mfl> class _Tmap_traits {
public:
    typedef _Kty key_type;
    typedef _Ty mapped_type;
    typedef _Pr key_compare;
    typedef pair<const _Kty, _Ty> value_type;
    static const _Kty &_Kfn(const value_type &_Val) { return _Val.first; }
};

template<class _Value, class _Voidptr> struct _Tree_node {
    typedef _Tree_node<_Value, _Voidptr> *_Nodeptr;
    _Nodeptr _Left;
    _Nodeptr _Parent;
    _Nodeptr _Right;
    char _Color;
    char _Isnil;
    _Value _Myval;
};

template<class _Traits> class _Tree
    : public _Tree_val<_Tree_simple_types<typename _Traits::value_type> > {
public:
    typedef _Tree<_Traits> _Myt;
    typedef typename _Traits::value_type value_type;
    typedef _Tree_node<value_type, void *> *_Nodeptr;
    typedef _Tree_iterator<_Tree_val<_Tree_simple_types<value_type> > > iterator;
    typedef _Tree_const_iterator<_Tree_val<_Tree_simple_types<value_type> > > const_iterator;

    _Nodeptr _Lmost() const { return ((_Nodeptr)_Myhead)->_Left; }
    _Nodeptr _Root() const { return ((_Nodeptr)_Myhead)->_Parent; }
    iterator begin() { return iterator(_Lmost(), this); }
    iterator end() { return iterator((_Nodeptr)_Myhead, this); }

    void clear();
    iterator erase(const_iterator);
    iterator erase(const_iterator, const_iterator);
};

template<class _Traits>
typename _Tree<_Traits>::iterator
_Tree<_Traits>::erase(const_iterator _First, const_iterator _Last)
{
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _StrIter;
    if ((const _StrIter &)_First == (const _StrIter &)begin()
        && (const _StrIter &)_Last == (const _StrIter &)end()) {
        clear();
        return begin();
    } else {
        while ((const _StrIter &)_First != (const _StrIter &)_Last)
            erase(_First++);
        return iterator(_First._Ptr, this);
    }
}

} // namespace std

typedef std::_Tree<std::_Tmap_traits<tagMOD *, std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> >, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > > >, false> > ListerMapTree;

template ListerMapTree::iterator ListerMapTree::erase(ListerMapTree::const_iterator, ListerMapTree::const_iterator);
