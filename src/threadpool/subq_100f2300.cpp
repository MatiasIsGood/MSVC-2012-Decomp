// build: ltcg
// std::vector<ThreadPool::Thread *, UTCPoolAllocator<48, ThreadPool::Thread *> >::_Tidy
// from threadpool.obj. Pool 48 is the ordinary heap, so the storage goes back through
// free. Hand-declared: the original calls the imported _Container_base0::_Orphan_all,
// which the VC11 headers do not produce at _ITERATOR_DEBUG_LEVEL 0.
#include <cstdlib>

namespace ThreadPool {
struct Thread {};
}

template <int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef unsigned int size_type;
    void deallocate(pointer p, size_type) const { free(p); }
};

namespace std {

class _Container_base0 {
public:
    __declspec(dllimport) void _Orphan_all();
};

template<class T, class A> class vector : public _Container_base0 {
public:
    typedef T value_type;
    typedef A allocator_type;
    typedef unsigned int size_type;
protected:
    void _Tidy();
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
    A _Alval;
};

}

template<class T, class A> void std::vector<T, A>::_Tidy()
{
    if (this->_Myfirst != 0)
    {
        this->_Orphan_all();
        this->_Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
        this->_Myfirst = 0;
        this->_Mylast = 0;
        this->_Myend = 0;
    }
}

// @ 0x100f2300 exact
template class std::vector<ThreadPool::Thread *, UTCPoolAllocator<48, ThreadPool::Thread *> >;
