// build: ltcg
// @ 0x101f1e10 exact
// std::_Deque_alloc<false, std::_Deque_base_types<unsigned int, std::allocator<unsigned int> > >::_Alloc_proxy.
// Hand-declared: the original's proxy allocator's _Allocate and construct stayed out of line (their
// calls fold to 0x101c9a40 / 0x100f2e10), which the plain <deque> instantiation inlines.
#include <new>

namespace std {

struct _Container_proxy;

template<class T> __declspec(noinline) T *_Allocate(unsigned int, T *)
{
    return (T *)::operator new(sizeof(T));
}

class _Container_base12 {
public:
    _Container_proxy *_Myproxy;
};

struct _Container_proxy {
    _Container_base12 *_Mycont;
    void *_Myfirstiter;
    _Container_proxy() : _Mycont(0), _Myfirstiter(0) {}
};

template<class T> class allocator;

template<> class allocator<_Container_proxy> {
public:
    typedef _Container_proxy value_type;
    typedef _Container_proxy *pointer;
    typedef unsigned int size_type;
    pointer allocate(size_type n) { return _Allocate(n, (pointer)0); }
    void deallocate(pointer, size_type) {}
    template<class U, class V> __declspec(noinline) void construct(U *p, V &&v)
    { ::new ((void *)p) U(static_cast<V &&>(v)); }
    void destroy(pointer) {}
};

template<class T> struct _Deque_simple_types {
    typedef T value_type;
    typedef unsigned int size_type;
    typedef int difference_type;
    typedef T *pointer;
    typedef T ** _Mapptr;
};

template<class _Ty, class _Alloc0> struct _Deque_base_types {
    typedef _Alloc0 _Alloc;
    typedef _Deque_simple_types<_Ty> _Val_types;
};

template<class _Val_types> class _Deque_val : public _Container_base12 {
public:
    typedef typename _Val_types::value_type value_type;
    typedef typename _Val_types::_Mapptr _Mapptr;
    _Mapptr _Map;
    unsigned int _Mapsize;
    unsigned int _Myoff;
    unsigned int _Mysize;
};

template<bool _Al_has_storage, class _Alloc_types>
class _Deque_alloc : public _Deque_val<typename _Alloc_types::_Val_types> {
public:
    void _Alloc_proxy();
};

template<bool _Al_has_storage, class _Alloc_types>
void _Deque_alloc<_Al_has_storage, _Alloc_types>::_Alloc_proxy()
{
    allocator<_Container_proxy> _Alproxy;
    this->_Myproxy = _Alproxy.allocate(1);
    _Alproxy.construct(this->_Myproxy, _Container_proxy());
    this->_Myproxy->_Mycont = this;
}

template class _Deque_alloc<false, _Deque_base_types<unsigned int, allocator<unsigned int> > >;

}
