// @ 0x1018ca90 exact
// std::_Hash<std::_Umap_traits<const char *, unsigned int,
//     std::_Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo>,
//     UTCPoolAllocator<4, std::pair<const char *, unsigned int> >, false> >::_Reinsert
// from dbg.obj. The std pieces are hand-declared (as in subq_1018cbe0.cpp): the list
// iterators' comparisons are calls in the original, so they stay declarations here.
namespace Stl {
    class ByteStringHash;
    struct ByteStringEqualTo;
}
template <int Pool, class T> class UTCPoolAllocator;

namespace std {

template <class K, class V> struct pair {
    K first;
    V second;
};

template <class T> struct _Simple_types {};
template <class Val> class _String_val : public _Simple_types<char> {};

// The base of the list iterators: a pointer to a node, and the comparisons.
template <class Val> class _String_const_iterator {
public:
    bool operator==(const _String_const_iterator &_Right) const;
    bool operator!=(const _String_const_iterator &_Right) const;
protected:
    void *_Ptr;
};

template <class Val> struct _List_simple_types {
    typedef Val value_type;
};

// The comparisons stay calls in the original, but the compiler knew their bodies
// (they come from the real header): noinline keeps the call and the body's
// "does not write memory" lets --_Last reuse the cached node pointer.
template <class Val>
__declspec(noinline) bool _String_const_iterator<Val>::operator==(
    const _String_const_iterator<Val> &_Right) const
{
    return (_Ptr == _Right._Ptr);
}

template <class Val>
__declspec(noinline) bool _String_const_iterator<Val>::operator!=(
    const _String_const_iterator<Val> &_Right) const
{
    return (_Ptr != _Right._Ptr);
}

template <class Val> class _List_val {
public:
    typedef typename Val::value_type value_type;
    struct _Node {
        _Node *_Next, *_Prev;
        value_type _Myval;
    };
    typedef _Node *_Nodeptr;
    _Nodeptr _Myhead;
    unsigned _Mysize;
};

template <class _Mylist> class _List_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    typedef typename _Mylist::value_type &reference;
    _List_unchecked_const_iterator() { }
    _List_unchecked_const_iterator(_Nodeptr _Pnode) { this->_Ptr = _Pnode; }
    reference operator*() const
        { return (static_cast<_Nodeptr>(this->_Ptr)->_Myval); }
};

template <class _Mylist> class _List_unchecked_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_unchecked_iterator<_Mylist> _Myiter;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    _List_unchecked_iterator() { }
    _List_unchecked_iterator(_Nodeptr _Pnode)
        : _List_unchecked_const_iterator<_Mylist>(_Pnode) { }
    _Myiter &operator--()
        { this->_Ptr = static_cast<_Nodeptr>(this->_Ptr)->_Prev; return (*this); }
};

template <class _Mylist> class _List_iterator {
public:
    void *_Ptr;
};

template <class _Kty, class _Hasher, class _Keyeq> class _Uhash_compare {
};

template <class _Kty, class _Ty, class _Hasher, class _Alloc, bool _Multi> class _Umap_traits {
public:
    typedef _Kty key_type;
    typedef pair<const _Kty, _Ty> value_type;
};

template <class _Traits> class _Hash {
public:
    typedef typename _Traits::value_type value_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_iterator<_Mylist> iterator;
    typedef pair<iterator, bool> _Pairib;

protected:
    _Unchecked_iterator _Unchecked_begin()
        { return (_Unchecked_iterator(_List._Myhead->_Next)); }

    _Unchecked_iterator _Unchecked_end()
        { return (_Unchecked_iterator(_List._Myhead)); }

    template<class _Valty, class _Nodety>
    _Pairib _Insert(_Valty &&_Val, _Nodety _Pnode);

    void _Reinsert()
        {   // insert elements in [begin(), end())
        _Unchecked_iterator _Last = _Unchecked_end();
        if (_Unchecked_begin() != _Last)
            for (--_Last; ; )
                {   // reinsert elements in [begin(), _Last]
                _Unchecked_iterator _First = _Unchecked_begin();
                _Insert(*_First, _First);
                if (_First == _Last)
                    break;
                }
        }

    _Mylist _List;
};

} // namespace std

typedef std::_Umap_traits<const char *, unsigned int,
    std::_Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo>,
    UTCPoolAllocator<4, std::pair<const char *, unsigned int> >, false> StringOffsetTraits;
typedef std::_Hash<StringOffsetTraits> StringOffsetHash;

template void StringOffsetHash::_Reinsert();
