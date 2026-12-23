// build: ltcg
// @ 0x10134180 forced 0,3,4,1,5,7,8,10,2,6,9
// std::_Hash<std::_Umap_traits<unsigned long, std::pair<tagMOD *, tagSYMBOL *>,
//     std::_Uhash_compare<unsigned long, std::hash<unsigned long>, std::equal_to<unsigned long> >,
//     UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > >, true> >::lower_bound
// from typeSysBuild.obj. The map is the pooled multimap of MOD/SYMBOL pairs.
#include <unordered_map>
#include <utility>
#include "pool.h"

struct tagMOD;
struct tagSYMBOL;

typedef std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > ModSymValue;
typedef std::_Umap_traits<unsigned long, std::pair<tagMOD *, tagSYMBOL *>,
    std::_Uhash_compare<unsigned long, std::hash<unsigned long>, std::equal_to<unsigned long> >,
    UTCPoolAllocator<34, ModSymValue>, true> ModSymTraits;
typedef std::_Hash<ModSymTraits> ModSymHash;

// The original keeps _End, the iterator comparison and the comparator as calls.
template <> __declspec(noinline)
ModSymHash::_Unchecked_iterator ModSymHash::_End(ModSymHash::size_type _Bucket)
{   // return end iterator for bucket _Bucket
    if (_Vec_lo(_Bucket) == _Unchecked_end())
        return (_Unchecked_end());
    ModSymHash::_Unchecked_iterator _Ans = _Vec_hi(_Bucket);
    return (++_Ans);
}

typedef std::pair<const unsigned long, std::pair<tagMOD *, tagSYMBOL *> > ModSymNodeValue;
typedef std::_List_val<std::_List_simple_types<ModSymNodeValue> > ModSymListVal;

template <> __declspec(noinline)
bool std::_List_unchecked_const_iterator<ModSymListVal>::operator!=(
    const std::_List_unchecked_const_iterator<ModSymListVal> &_Right) const
{   // test for iterator inequality
    return (!(*this == _Right));
}

template <> __declspec(noinline)
bool std::_Uhash_compare<unsigned long, std::hash<unsigned long>,
    std::equal_to<unsigned long> >::operator()(
        const unsigned long &_Keyval1, const unsigned long &_Keyval2) const
{   // test equivalence
    return (!std::equal_to<unsigned long>()(_Keyval1, _Keyval2));
}

template std::_Hash<ModSymTraits>::iterator
    std::_Hash<ModSymTraits>::lower_bound(const unsigned long &);
