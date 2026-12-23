// @ 0x1018d1f0 forced 0,2/1
// std::_Hash<std::_Umap_traits<const char *, unsigned int,
//     std::_Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo>,
//     UTCPoolAllocator<4, std::pair<const char *, unsigned int> >, false> >::_Hashval
// from dbg.obj, ICF-folded with the other pool instantiations at the address.
// The std pieces are hand-declared so only _Hashval is emitted.
#include "pool.h"
#include <utility>

unsigned long ModHashName(const char *);

namespace Stl {
class ByteStringHash {
public:
    unsigned long operator()(const char *const &name) const { return ModHashName(name); }
};
struct ByteStringEqualTo {
    bool operator()(const char *left, const char *right) const { return left == right; }
};
}

namespace std {

template <class _Key, class _Hash, class _Keyeq>
class _Uhash_compare : public _Hash, public _Keyeq {};

template <class _Kty, class _Ty, class _Traits, class _Alloc, bool _Maps>
class _Umap_traits : public _Traits {
public:
    typedef _Kty key_type;
};

template <class _Traits>
class _Hash {
public:
protected:
    unsigned int _Hashval(const typename _Traits::key_type &_Keyval) const
    {
        unsigned int _Mask_ = _Mask;
        unsigned int _Num = (unsigned int)_Traitsobj(_Keyval);
        _Num &= _Mask_;
        if (_Maxidx <= _Num)
            _Num -= (_Mask_ >> 1) + 1;
        return _Num;
    }

private:
    _Traits _Traitsobj;
    char _pad[0x14 - sizeof(_Traits)];
    unsigned int _Mask;
    unsigned int _Maxidx;
};

} // namespace std

typedef std::_Umap_traits<const char *, unsigned int,
    std::_Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo>,
    UTCPoolAllocator<4, std::pair<const char *, unsigned int> >, false> ByteStringTraits;

template unsigned int std::_Hash<ByteStringTraits>::_Hashval(const char *const &) const;
