// @ 0x1012fee0 exact
// std::list<std::pair<unsigned int const, std::pair<int, long> >,
//     UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > >::_Incsize(unsigned)
// from typeSysBuild.obj. The original is the count-1 clone: it never reads its argument.
// Hand-declared so only the pieces this function needs are here, with the library's mangled names.
#include <stdexcept>
#include <utility>
#include "pool.h"

namespace std {

template<class _Ty, class _Voidptr>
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
    typedef _List_node<_Ty, void *> _Node;

    size_type max_size() const { return ((size_type)-1 / sizeof(_Node)); }

    void _Incsize(size_type)
    {   // the count-1 clone: the count is a constant 1 here
        if (max_size() - this->_Mysize - 1 >= 1)
        {
            this->_Mysize += 1;
            return;
        }
        _Xlength_error("list<T> too long");
    }

    _Node *_Myhead;
    size_type _Mysize;
};

}

template class std::list<std::pair<unsigned int const, std::pair<int, long> >,
    UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > >;
