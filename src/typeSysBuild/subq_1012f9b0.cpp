// Library container member from typeSysBuild.obj.
// std::_Hash<_Umap_traits<unsigned int, unsigned int, ...> >::_Buynode_if_nil,
// hand-declared because a class instantiation never instantiates a member template.
#include "pool.h"
#include <list>
#include <utility>

namespace std {

template<class T> struct hash;
template<class T> struct equal_to;

template<class K, class H, class Eq> class _Uhash_compare {};

template<class K, class T, class H, class A, bool Multi> class _Umap_traits {
public:
    typedef K key_type;
    typedef T mapped_type;
    typedef A _Alloc;
};

template<class _Traits> class _Hash {
public:
    typedef list<pair<const typename _Traits::key_type, typename _Traits::mapped_type>,
        typename _Traits::_Alloc> _Mylist;

    _Mylist _List;

    void _Force()
        {   // call the member template so it is emitted
        pair<const unsigned int, unsigned int> _V;
        _Buynode_if_nil(_STD move(_V), _Nil());
        }

protected:
    template<class _Valty>
    __declspec(noinline)
    typename _Mylist::_Unchecked_iterator _Buynode_if_nil(_Valty&& _Val, _Nil);
};

} // namespace std

typedef std::_Umap_traits<unsigned int, unsigned int,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> >, false> UIntUIntTraits37;

template<class _Traits>
template<class _Valty>
typename std::_Hash<_Traits>::_Mylist::_Unchecked_iterator
std::_Hash<_Traits>::_Buynode_if_nil(_Valty&& _Val, std::_Nil)
{
    _List.push_front(std::forward<_Valty>(_Val));
    return (_List._Unchecked_begin());
}

// @ 0x1012f9b0 exact
template class std::_Hash<UIntUIntTraits37>;
