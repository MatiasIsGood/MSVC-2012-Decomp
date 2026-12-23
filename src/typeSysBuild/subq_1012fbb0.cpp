// build: ltcg
// @ 0x1012fbb0 exact
// Library list node allocation from typeSysBuild.obj.
#include <list>
#include <utility>

// The compiler's pool allocator, as far as this function shows it. It has no construct
// member, so the library falls back to _Alloc_construct::_Fn for the node's value.
template <int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };

    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    pointer allocate(size_type n) const;
    void deallocate(pointer, size_type) const;
};

typedef std::pair<unsigned int const, unsigned int> Val;
typedef UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> > Alloc;
typedef std::_List_node<Val, void *> Node;

namespace std {
template<>
__declspec(noinline) void _Alloc_construct::_Fn<
    UTCPoolAllocator<37, Node>,
    Val,
    Val>(
        _Wrap_int,
        UTCPoolAllocator<37, Node> &,
        Val *_Ptr,
        Val &&_Val)
{   // construct the value at _Ptr; never throws
    ::new (static_cast<void *>(_Ptr)) Val(std::move(_Val));
}
}

template class std::_List_buy<Val, Alloc>;
template Node *std::_List_buy<Val, Alloc>::_Buynode<Val>(Node *, Node *, Val &&);
