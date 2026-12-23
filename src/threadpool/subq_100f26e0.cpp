// build: ltcg
// @ 0x100f26e0 exact
// std::vector<ThreadPool::Thread *, UTCPoolAllocator<48, ThreadPool::Thread *> >::_Reallocate
// from threadpool.obj. threadpool.obj's pool allocator gets its memory from p2malloc and
// gives it back with free. The _Umove call goes to the
// vector<unsigned long, UTCPoolAllocator<4, unsigned long> > instantiation: identical
// bodies, one COMDAT kept by the original link.
// _Orphan_all is an import here, so _Container_base0 declares it out of line.

#include <new>

namespace ThreadPool { struct Thread; }
using ThreadPool::Thread;

void *__fastcall p2malloc(unsigned size);
extern "C" __declspec(dllimport) void __cdecl free(void *);

template <int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef unsigned size_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };

    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    pointer allocate(size_type n) const { return (pointer)p2malloc(n * sizeof(T)); }
    void deallocate(pointer p, size_type) const { free(p); }
};

namespace std {

struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};

template <class T, class A>
class vector : public _Container_base0 {
public:
    typedef T *pointer;
    typedef unsigned size_type;
protected:
    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
    A _Alval;

    template <class Iter> pointer _Umove(Iter _First, Iter _Last, pointer _Ptr);
    void _Reallocate(size_type _Count);
    template <class U, class B> friend class vector;
};

template <class T, class A>
template <class Iter>
__declspec(noinline) typename vector<T, A>::pointer vector<T, A>::_Umove(Iter _First, Iter _Last, pointer _Ptr)
{
    for (; _First != _Last; ++_First, ++_Ptr)
        new ((void *)_Ptr) T(*_First);
    return _Ptr;
}

template <class T, class A>
void vector<T, A>::_Reallocate(size_type _Count)
{
    pointer _Ptr = this->_Alval.allocate(_Count);
    reinterpret_cast<vector<unsigned long, UTCPoolAllocator<4, unsigned long> > *>(this)->_Umove(
        reinterpret_cast<unsigned long *>(this->_Myfirst),
        reinterpret_cast<unsigned long *>(this->_Mylast),
        reinterpret_cast<unsigned long *>(_Ptr));
    size_type _Size = this->_Mylast - this->_Myfirst;
    if (this->_Myfirst != pointer())
        this->_Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
    this->_Orphan_all();
    this->_Myend = _Ptr + _Count;
    this->_Mylast = _Ptr + _Size;
    this->_Myfirst = _Ptr;
}

} // namespace std

template void std::vector<Thread *, UTCPoolAllocator<48, Thread *> >::_Reallocate(unsigned);
