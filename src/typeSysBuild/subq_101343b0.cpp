// @ 0x101343b0 forced 0,1,2,4,5,7,8,9,11,12,13,15,10,3,6,14
// Library hash member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned int, tagRICHTYPE *,
//     std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
//     UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> >, false> >::lower_bound
// The original has _Hashval inlined into lower_bound, so the specialization below spells it out.
#include "pool.h"
#include <unordered_map>
#include <utility>

struct tagRICHTYPE;

typedef std::_Umap_traits<unsigned int, tagRICHTYPE *,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> >, false> Uric35_traits;
typedef std::_Hash<Uric35_traits> Uric35_hash;

template <>
Uric35_hash::iterator Uric35_hash::lower_bound(const unsigned int &_Keyval)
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
        if (!((Uric35_traits&)*this)(Uric35_traits::_Kfn(*_Where), _Keyval))
            return (((Uric35_traits&)*this)(_Keyval, Uric35_traits::_Kfn(*_Where)) ? end() : _Make_iter(_Where));
    return (end());
}

// lower_bound is public; odr-use the specialization through a member pointer
struct _Uric35 : Uric35_hash {
    static Uric35_hash::iterator (Uric35_hash::*lower_bound_ptr())(const unsigned int &)
    {
        return &_Uric35::lower_bound;
    }
};
Uric35_hash::iterator (Uric35_hash::*g_101343b0_p)(const unsigned int &) = _Uric35::lower_bound_ptr();
