// build: ltcg /EHs-c-
// Pool allocation of a std::map that uses the compiler's pool allocator, from vect.obj.
#include "pool.h"

class Tuple;

namespace std {

template<class T> struct less;

template<class _Ty, class _Alloc0>
struct _Tree_base_types {
    typedef _Alloc0 _Alloc;
};

template<bool _Al_has_storage, class _Alloc_types>
class _Tree_alloc {
public:
    typedef typename _Alloc_types::_Alloc _Alloc;
    __declspec(noinline) _Tree_alloc(const _Alloc & = _Alloc()) { _Myhead = (void *)1; }
    void *_Myhead;
    unsigned _Mysize;
};

template<class _Kty, class _Ty, class _Pr, class _Alloc>
class map : public _Tree_alloc<false, _Tree_base_types<pair<const _Kty, _Ty>, _Alloc> > {
public:
    map()
        : _Tree_alloc<false, _Tree_base_types<pair<const _Kty, _Ty>, _Alloc> >() {}
};

} // namespace std

template <int Pool, class T> T *__fastcall Allocate()
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T : 0;
}

typedef std::pair<int, std::pair<Tuple *, Tuple *> > IntTuplePair;
typedef std::map<int, std::pair<Tuple *, Tuple *>, std::less<int>,
    UTCPoolAllocator<33, IntTuplePair> > IntTuplePairMap;

// @ 0x10168c70 forced 0,1,3,2
template IntTuplePairMap *__fastcall Allocate<33, IntTuplePairMap>();
