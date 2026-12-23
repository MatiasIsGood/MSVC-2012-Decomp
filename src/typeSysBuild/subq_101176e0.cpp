// build: ltcg
// @ 0x101176e0 forced frame align pad
// std::vector<TypeSystem::VftableSlot *, UTCPoolAllocator<34, TypeSystem::VftableSlot *> >::_Reallocate
// from typeSysBuild.obj.
// The _Uninit_move call goes to the vector<unsigned int, UTCPoolAllocator<38, unsigned int> >
// instantiation: identical bodies, one COMDAT kept by the original link.
// _Orphan_all is an import here, so _Container_base0 declares it out of line.
#include <new>

namespace TypeSystem { struct VftableSlot; }
using TypeSystem::VftableSlot;

char *__fastcall getmem(unsigned pool, unsigned size);

template <int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef unsigned size_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };

    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    pointer allocate(size_type n) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    void deallocate(pointer, size_type) const {}     // a pool is freed as a whole
    void construct(pointer p, const T &v) const { new ((void *)p) T(v); }
    void destroy(pointer) const {}
};

namespace std {

struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};

struct _Nonscalar_ptr_iterator_tag { };

template <class A>
struct _Wrap_alloc : public A { };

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

    void _Reallocate(size_type _Count);
};

template <class _InIt, class _FwdIt, class _Alloc, class _Valty>
__declspec(noinline) _FwdIt _Uninit_move(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &_Al, _Valty *, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        _Al.construct(_Dest, (_Valty &&)*_First);
    return (_Dest);
}

template <class T, class A>
void vector<T, A>::_Reallocate(size_type _Count)
{
    pointer _Ptr = this->_Alval.allocate(_Count);
    _Uninit_move((unsigned int *)this->_Myfirst, (unsigned int *)this->_Mylast, (unsigned int *)_Ptr,
        reinterpret_cast<_Wrap_alloc<UTCPoolAllocator<38, unsigned int> > &>(this->_Alval),
        (unsigned int *)0, _Nonscalar_ptr_iterator_tag());
    size_type _Size = this->_Mylast - this->_Myfirst;
    if (this->_Myfirst != pointer())
        {
        this->_Alval.destroy(this->_Myfirst);
        this->_Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
        }
    this->_Orphan_all();
    this->_Myend = _Ptr + _Count;
    this->_Mylast = _Ptr + _Size;
    this->_Myfirst = _Ptr;
}

} // namespace std

template void std::vector<VftableSlot *, UTCPoolAllocator<34, VftableSlot *> >::_Reallocate(unsigned);
