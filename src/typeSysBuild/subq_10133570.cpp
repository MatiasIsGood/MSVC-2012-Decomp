// @ 0x10133570 forced 0,1,6,7,2,3/4,5
// typeSysBuild.obj: _Hash::_Insert_bucket of the unsigned -> unsigned map
// (std::unordered_map<unsigned int, unsigned int, ...>).
// The std classes are declared here by hand; what is a call in the original has no inline
// body. The two iterator comparisons carry the ICF-folded _String_const_iterator name, while
// the first one is a raw _Ptr compare in the original, so it is written that way.
namespace std {
template <class K, class V> struct pair {
    K first;
    V second;
};

template <class T> class _Vector {
public:
    T &operator[](unsigned _Pos) { return _Myfirst[_Pos]; }
    T *_Myfirst, *_Mylast, *_Myend;
};

template <class Val> struct _List_simple_types { typedef Val value_type; };
template <class Val> class _List_val;

template <class T> struct _Simple_types {};
template <class Val> class _String_val : public _Simple_types<char> {};

// The base of the list iterators: a pointer to a node, and the comparisons.
template <class Val> class _String_const_iterator {
public:
    bool operator==(const _String_const_iterator &_Right) const;
    bool operator!=(const _String_const_iterator &_Right) const;
    void *_Ptr;
};

template <class _Mylist> class _List_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    _List_unchecked_const_iterator() {}
    _List_unchecked_const_iterator(_Nodeptr _Pnode) { this->_Ptr = _Pnode; }
};

template <class _Mylist> class _List_unchecked_iterator : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_unchecked_iterator<_Mylist> _Myiter;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    _List_unchecked_iterator() {}
    _List_unchecked_iterator(_Nodeptr _Pnode)
        : _List_unchecked_const_iterator<_Mylist>(_Pnode) {}
    _Myiter &operator++() { this->_Ptr = static_cast<_Nodeptr>(this->_Ptr)->_Next; return *this; }
    _Myiter &operator--() { this->_Ptr = static_cast<_Nodeptr>(this->_Ptr)->_Prev; return *this; }
};

template <class Val> class _List_val : public _List_simple_types<Val> {
public:
    typedef typename _List_simple_types<Val>::value_type value_type;
    struct _Node {
        _Node *_Next, *_Prev;
        value_type _Myval;
    };
    typedef _Node *_Nodeptr;
};

template <class K, class H, class Keq> class _Uhash_compare {};
template <class K, class T, class H, class A, bool Multi> class _Umap_traits {
public:
    typedef K key_type;
    typedef T mapped_type;
    typedef pair<const K, T> value_type;
    typedef unsigned size_type;
};

template <class Kty> struct hash {};
template <class Ty> struct equal_to {};

template <class Traits> class _Hash {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::size_type size_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
protected:
    _Unchecked_iterator &_Vec_lo(size_type _Bucket) { return _Vec[2 * _Bucket]; }
    _Unchecked_iterator &_Vec_hi(size_type _Bucket) { return _Vec[2 * _Bucket + 1]; }
    _Unchecked_iterator _Unchecked_end() { return _Unchecked_iterator(_Myhead); }

    void _Insert_bucket(_Unchecked_iterator _Plist,
        _Unchecked_iterator _Where, size_type _Bucket)
        {   // fix iterators after inserting _Plist before _Where
        if (_Vec_lo(_Bucket)._Ptr == _Unchecked_end()._Ptr)
            {   // make bucket non-empty
            _Vec_lo(_Bucket) = _Plist;
            _Vec_hi(_Bucket) = _Plist;
            }
        else if (_Vec_lo(_Bucket) == _Where)
            _Vec_lo(_Bucket) = _Plist;           // move beginning back one element
        else if (++_Vec_hi(_Bucket) != _Plist)   // move end up one element
            --_Vec_hi(_Bucket);                 // or not
        }
private:
    typename _Mylist::_Node *_Myhead;
    size_type _Mysize;
    _Vector<_Unchecked_iterator> _Vec;
};
} // namespace std

template <int Pool, class T> class UTCPoolAllocator;

__declspec(noinline) bool std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > >::operator==(
    const _String_const_iterator &_Right) const
{
    return (_Ptr == _Right._Ptr);
}

__declspec(noinline) bool std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > >::operator!=(
    const _String_const_iterator &_Right) const
{
    return (!(*this == _Right));
}

typedef std::_Umap_traits<unsigned int, unsigned int,
                          std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
                          UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> >, false> UIntUIntTraits;

template void std::_Hash<UIntUIntTraits>::_Insert_bucket(
    std::_Hash<UIntUIntTraits>::_Unchecked_iterator,
    std::_Hash<UIntUIntTraits>::_Unchecked_iterator,
    std::_Hash<UIntUIntTraits>::size_type);
