// @ 0x10131fd0 forced 0,1,2,4,5,7,8,9,11,12,13,15,10,14,6,3
// Library hash member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned int, unsigned int,
//     std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
//     UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> >, false> >::lower_bound
// The original has _Hashval inlined into lower_bound, so the specialization below spells it out.
#include "pool.h"
#include <unordered_map>
#include <utility>

typedef std::_Umap_traits<unsigned int, unsigned int,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> >, false> Uu37_traits;
typedef std::_Hash<Uu37_traits> Uu37_hash;

#pragma inline_depth(8)
template <>
Uu37_hash::iterator Uu37_hash::lower_bound(const unsigned int &_Keyval)
{   // find leftmost not less than _Keyval in mutable hash table
    // _Hashval spellt out: the original inlines std::_Hash_seq (FNV-1a over the key bytes)
    size_t _H = 0x811c9dc5;
    for (unsigned _I = 0; _I < sizeof(_Keyval); ++_I)
        _H = 0x1000193 * (_H ^ ((const unsigned char *)&_Keyval)[_I]);
    size_type _Bucket = (size_type)_H & _Mask;
    if (_Maxidx <= _Bucket)
        _Bucket -= (_Mask >> 1) + 1;
    for (_Unchecked_iterator _Where = _Begin(_Bucket);
        _Where != _End(_Bucket); ++_Where)
        if (!((Uu37_traits&)*this)(Uu37_traits::_Kfn(*_Where), _Keyval))
            return (((Uu37_traits&)*this)(_Keyval, Uu37_traits::_Kfn(*_Where)) ? end() : _Make_iter(_Where));
    return (end());
}

// lower_bound is public; odr-use the specialization through a member pointer
struct _Uu37 : Uu37_hash {
    static Uu37_hash::iterator (Uu37_hash::*lower_bound_ptr())(const unsigned int &)
    {
        return &_Uu37::lower_bound;
    }
};
Uu37_hash::iterator (Uu37_hash::*g_10131fd0_p)(const unsigned int &) = _Uu37::lower_bound_ptr();
