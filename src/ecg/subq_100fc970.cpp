// @ 0x100fc970 exact
// std::list<WorkItem, UTCPoolAllocator<41, WorkItem> >::_Incsize (ecg.obj).
// The linker kept the count-1 clone of _Incsize: the body never reads its argument.
#include <stdexcept>
#include "pool.h"

struct WorkItem
{
    unsigned int field_0;
    unsigned int field_4;
};

namespace std {

template<class _Ty>
struct _List_node
{
    _List_node *_Next;
    _List_node *_Prev;
    _Ty _Myval;
};

template<class _Ty, class _Alloc>
class list
{
public:
    typedef unsigned int size_type;

    size_type max_size() const { return ((size_type)-1 / sizeof(_List_node<_Ty>)); }

    void _Incsize(size_type)
    {
        if (max_size() - this->_Mysize - 1 >= 1)
            this->_Mysize += 1;
        else
            _Xlength_error("list<T> too long");
    }

    _List_node<_Ty> *_Myhead;
    size_type _Mysize;
};

} // namespace std

template void std::list<WorkItem, UTCPoolAllocator<41, WorkItem> >::_Incsize(unsigned int);
