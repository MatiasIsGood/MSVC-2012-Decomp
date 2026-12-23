// @ 0x1012ffb0 forced 0,6,1,2,5,3,4; frame align on
// Library unordered_map member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned int, std::pair<int, long>,
//     std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
//     UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > >, false> >::_Check_size
//
// Same hand-declaration convention as subq_101e6fe0.cpp: names and layout shape the
// identical mangled names, load_factor/_Init/_Reinsert stay calls as in the original.
#include "pool.h"
#include <utility>

namespace Stl {
class ByteStringHash;
struct ByteStringEqualTo;
}

namespace std {

struct _Iterator_base0 {
    };

template<class _Ty> struct _List_simple_types {
    typedef _Ty value_type;
    };

template<class _Ty> class _List_val {
public:
    typedef typename _Ty::value_type value_type;
    typedef void *_Nodeptr;
    _Nodeptr _Myhead;                           // the list node before begin(), its end()
    unsigned int _Mysize;
    };

template<class _Mylist, class _Base = _Iterator_base0>
class _List_unchecked_const_iterator : public _Base {
public:
    typedef _List_unchecked_const_iterator<_Mylist, _Base> _Myiter;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    _List_unchecked_const_iterator() { }
    _List_unchecked_const_iterator(_Nodeptr _Pnode, const _Mylist *)
        { _Ptr = _Pnode; }

    _Nodeptr _Ptr;                              // pointer to node
    };

template<class _Mylist>
class _List_unchecked_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_unchecked_iterator<_Mylist> _Myiter;
    typedef _List_unchecked_const_iterator<_Mylist> _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    _Myiter(_Nodeptr _Pnode, const _Mylist *_Plist)
        : _Mybase(_Pnode, _Plist) { }
    };

template<class _Ty> class _Hash_vec {
public:
    unsigned int max_size() const
        { return (0xffffffffu / sizeof(_Ty)); }
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    };

template<class _Kty, class _Hasher, class _Keyeq>
class _Uhash_compare {
    };

template<class _Kty, class _Ty, class _Hasher, class _Alloc, bool _Multi>
class _Umap_traits {
public:
    typedef _Kty key_type;
    typedef pair<const _Kty, _Ty> value_type;
    };

typedef _Umap_traits<const char *, unsigned int,
    _Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo>,
    UTCPoolAllocator<4, pair<const char *, unsigned int> >, false> _PBDI_traits;

template<class _Traits> class _Hash {
public:
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef unsigned int size_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_unchecked_const_iterator<_Mylist> _Unchecked_const_iterator;
    typedef _Hash_vec<_Unchecked_iterator> _Myvec;

    size_type size() const
        { return (_List._Mysize); }

    size_type bucket_count() const
        { return (_Maxidx); }

    __declspec(noinline) float load_factor() const; // the folded body keeps the dbg pool-4 name, as in the original

    float max_load_factor() const
        { return (_Max_bucket_size); }

protected:
    void _Init(size_type _Buckets);
    void _Reinsert();

    void _Check_size()
        {   // grow table as needed
        double _Max = max_load_factor();
        if (_Max < ((_Hash<_PBDI_traits> *)this)->load_factor())
            {   // rehash to bigger table
            size_type _Newsize = bucket_count();
            if (_Newsize < 512)
                _Newsize *= 8;                  // multiply by 8
            else if (_Newsize < _Vec.max_size() / 2)
                _Newsize *= 2;                  // multiply safely by 2
            _Init(_Newsize);
            _Reinsert();
            }
        }

    _Mylist _List;                              // list of elements, must initialize before _Vec
    _Myvec _Vec;                                // vector of list iterators, begin() then end()-1
    size_type _Mask;                            // the key mask
    size_type _Maxidx;                          // current maximum key value
    float _Max_bucket_size;                     // current maximum bucket size
    };

} // namespace std

typedef std::_Umap_traits<unsigned int, std::pair<int, long>,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > >, false> Upl36_traits;
typedef std::_Hash<Upl36_traits> Upl36_hash;

// The original link kept the dbg pool-4 body as the name of the folded load_factor.
__declspec(noinline) float std::_Hash<std::_PBDI_traits>::load_factor() const
{
    return ((float)size() / (float)bucket_count());
}

template void Upl36_hash::_Check_size();
