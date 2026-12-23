// build: ltcg
// @ 0x101b2980 forced 0,1,3,2
// Pool allocation of the WorkItem list from ecg.obj: getmem(41, 8), then construct the list.
#include "pool.h"

struct WorkItem { unsigned long field_0, field_4; };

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

typedef std::list<WorkItem, UTCPoolAllocator<41, WorkItem> > WorkItemList;

template WorkItemList *__fastcall Allocate<41, WorkItemList>();
