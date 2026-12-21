// build: ltcg /Ob1 /EHs-c- /Zp16
// dbg.obj: StringOffsetMap::Lookup needs whole-program knowledge that lower_bound does not escape &text.
namespace Stl {
    class ByteStringHash;
    struct ByteStringEqualTo;
}
template <int Pool, class T> class UTCPoolAllocator;

namespace std {
template <class K, class V> struct pair {
    K first;
    V second;
    pair(K k, V v) : first(k), second(v) {}
    template <class K2, class V2> pair(const pair<K2, V2> &other) : first(other.first), second(other.second) {}
};
template <class T> struct _Simple_types {};
template <class Val> class _String_val : public _Simple_types<char> {};
template <class Val> struct _List_simple_types { typedef Val value_type; };
template <class Val> struct _List_val;
template <class Val> class _List_iterator;

template <class Val> class _String_const_iterator {
public:
    bool operator==(const _String_const_iterator &other) const;
    bool operator!=(const _String_const_iterator &other) const;
protected:
    void *_Ptr;
};

template <class _Val_types> class _List_val : public _Val_types {
public:
    typedef typename _Val_types::value_type value_type;
    struct _Node {
        _Node *_Next, *_Prev;
        value_type _Myval;
    };
};
template <class Val> class _List_iterator { void *_Ptr; };

template <class _Mylist> class _List_const_iterator : public _String_const_iterator<_String_val<_Simple_types<char> > > {
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Mybase;
public:
    typedef typename _Mylist::value_type value_type;
    typedef typename _Mylist::_Node *_Nodeptr;
    _List_const_iterator(_Nodeptr node) { _Mybase::_Ptr = node; }
    const value_type *operator->() const { return &static_cast<_Nodeptr>(_Mybase::_Ptr)->_Myval; }
};

template <class K, class H, class Keq> class _Uhash_compare {};
template <class K, class T, class H, class A, bool Multi> class _Umap_traits {
public:
    typedef K key_type;
    typedef pair<const K, T> value_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_const_iterator<_Mylist> const_iterator;
};

template <class Traits> class _Hash {
    typedef _List_val<_List_simple_types<typename Traits::value_type> > _Mylist;
    typename _Mylist::_Node *_Myhead;
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::const_iterator const_iterator;
    const_iterator end() const { return const_iterator(_Myhead); }
    __declspec(noinline) const_iterator lower_bound(const key_type &key) const;
};

// Stand-in for _Hash::lower_bound: reads *key without escaping &key so LTCG reuses the dead parameter home.
template <class Traits>
__declspec(noinline) typename _Hash<Traits>::const_iterator _Hash<Traits>::lower_bound(const key_type &key) const
{
    typename _Mylist::_Node *n = _Myhead;
    if (key)
        n = n->_Next;
    return const_iterator(n);
}
}

typedef std::_Hash<std::_Umap_traits<const char *, unsigned, std::_Uhash_compare<const char *, Stl::ByteStringHash,
                                     Stl::ByteStringEqualTo>, UTCPoolAllocator<4, std::pair<const char *, unsigned> >,
                                     false> > StringOffsets;

class StringOffsetMap {
    StringOffsets offsets;
public:
    unsigned Lookup(const char *text) const;
};

// @ 0x1018d0d0 exact
unsigned StringOffsetMap::Lookup(const char *text) const
{
    unsigned offset = ~0u;
    StringOffsets::const_iterator it = offsets.lower_bound(text);
    if (it != offsets.end())
        offset = it->second;
    return offset;
}
