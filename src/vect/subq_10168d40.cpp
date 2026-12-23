// build: ltcg /EHs-c-
// Pool allocation of a std::list that uses the compiler's pool allocator, from vect.obj.
#include "pool.h"

struct tagDDSortedReferences;

namespace std {

template<class _Ty, class _Alloc0>
struct _List_base_types {
    typedef _Alloc0 _Alloc;
};

template<bool _Al_has_storage, class _Alloc_types>
class _List_alloc {
public:
    typedef typename _Alloc_types::_Alloc _Alloc;
    __declspec(noinline) _List_alloc(const _Alloc & = _Alloc()) { _Myhead = (void *)1; }
    void *_Myhead;
    unsigned _Mysize;
};

template<class _Ty, class _Alloc>
class list : public _List_alloc<false, _List_base_types<_Ty, _Alloc> > {
public:
    list()
        : _List_alloc<false, _List_base_types<_Ty, _Alloc> >() {}
};

} // namespace std

template <int Pool, class T> T *__fastcall Allocate()
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T : 0;
}

typedef std::pair<tagDDSortedReferences *, tagDDSortedReferences *> DDRefPair;
typedef std::list<DDRefPair, UTCPoolAllocator<33, DDRefPair> > DDRefList;

// @ 0x10168d40 forced 0,1,3,2
template DDRefList *__fastcall Allocate<33, DDRefList>();
