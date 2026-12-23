// build: ltcg /EHs-c-
// Pool allocation of a Tuple list from vect_dd.obj.
#include "pool.h"

class Tuple;

namespace std {

template<class _Ty, class _Alloc0>
struct _List_base_types;

template<bool _Al_has_storage, class _Alloc_types>
class _List_alloc;

// Defined out of line and never inlined: the original calls this constructor
// (??0?$_List_alloc@...QAE@ABV?$UTCPoolAllocator@...@Z) instead of expanding it.
template<class _Ty, class _Alloc>
class _List_alloc<false, _List_base_types<_Ty, _Alloc> > {
public:
    struct _Node { _Node *_Next, *_Prev; _Ty _Myval; };
    _Node *_Myhead;
    unsigned _Mysize;
    __declspec(noinline) _List_alloc(const _Alloc &);
};

template<class _Ty, class _Alloc>
_List_alloc<false, _List_base_types<_Ty, _Alloc> >::_List_alloc(const _Alloc &)
    : _Myhead(0), _Mysize(0)
{
}

template<class _Ty, class _Alloc>
class list : private _Alloc, public _List_alloc<false, _List_base_types<_Ty, _Alloc> > {
public:
    list() : _List_alloc<false, _List_base_types<_Ty, _Alloc> >(static_cast<const _Alloc &>(*this)) {}
};

}

template <int Pool, class T> T *__fastcall Allocate()
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T : 0;
}

typedef std::list<Tuple *, UTCPoolAllocator<33, Tuple *> > TupleList;

// @ 0x101a9470 forced 0,1,3,2
template TupleList *__fastcall Allocate<33, TupleList>();
