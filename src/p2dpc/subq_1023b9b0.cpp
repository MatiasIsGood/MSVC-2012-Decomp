// @ 0x1023b9b0 forced frame align pad; conv ?construct@?$allocator@I@std@@QAEXPAIABI@Z dead=0
#include <memory>
#include <new>

class Tuple;

char *getmem(unsigned pool, unsigned size);

// The linker names the shared construct body after allocator<unsigned int>.
namespace std {
template<> __declspec(noinline)
void allocator<unsigned int>::construct(unsigned int *p, const unsigned int &v)
{
    ::new ((void *)p) unsigned(v);
}
}

template<int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;

    static pointer allocate(unsigned n) { return (pointer)getmem(Pool, n * sizeof(T)); }
    static void deallocate(pointer, unsigned) {}
    __declspec(noinline) static void __stdcall construct(pointer p, const T &v) { new ((void *)p) T(v); }
    static void destroy(pointer p) { p->~T(); }
};

namespace std {

template<class T, class A> class vector {
public:
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
    void push_back(T &&);
protected:
    void _Reserve(unsigned);
    bool _Inside(const T *) const;
};

template<class T, class A>
bool vector<T, A>::_Inside(const T *p) const
{
    return p < _Mylast && _Myfirst <= p;
}

template<class T, class A>
void vector<T, A>::_Reserve(unsigned n)
{
    if ((unsigned)(_Myend - _Mylast) < n) {
        unsigned size = (unsigned)(_Mylast - _Myfirst);
        T *p = A::allocate(size + n);
        for (unsigned i = 0; i < size; ++i)
            A::construct(p + i, _Myfirst[i]);
        _Myend = p + size + n;
        _Mylast = p + size;
        _Myfirst = p;
    }
}

template<class T, class A>
__declspec(noinline) void vector<T, A>::push_back(T &&v)
{
    std::allocator<unsigned int> _Al;
    if (_Inside(&v)) {
        unsigned idx = (unsigned)(&v - _Myfirst);
        if (_Mylast == _Myend)
            _Reserve(1);
        _Al.construct((unsigned int *)_Mylast, (const unsigned int &)_Myfirst[idx]);
    } else {
        if (_Mylast == _Myend)
            _Reserve(1);
        _Al.construct((unsigned int *)_Mylast, (const unsigned int &)v);
    }
    ++_Mylast;
}

template class vector<Tuple *, UTCPoolAllocator<8, Tuple *> >;

}
