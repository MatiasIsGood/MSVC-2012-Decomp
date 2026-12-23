// build: ltcg
// Pool allocation of the rich-type list from typeSysInterface.obj.
#include "pool.h"

struct tagRICHTYPE;

namespace std {
template<class T, class A> struct _List_base_types;
template<bool, class Types> class _List_alloc;
template<class T, class A> class _List_alloc<false, _List_base_types<T, A> > {
public:
    struct Link { Link *next, *prev; T value; };
    Link *head;
    unsigned size;
    __declspec(noinline) _List_alloc(const A & = A()) { head = 0; size = 0; }
};
template<class T, class A> class list : public _List_alloc<false, _List_base_types<T, A> > {
public:
    list() : _List_alloc<false, _List_base_types<T, A> >() {}
};
}

template <int Pool, class T> T *__fastcall Allocate()
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T : 0;
}

typedef std::list<tagRICHTYPE *, UTCPoolAllocator<8, tagRICHTYPE *> > RichTypeList;

// @ 0x1018e5e0 forced 0,1,3,2
template RichTypeList *__fastcall Allocate<8, RichTypeList>();
