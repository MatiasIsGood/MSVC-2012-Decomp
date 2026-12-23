// build: ltcg
// std::_List_buy::_Buynode (rvalue pair) for the sorted-reference list from
// vect_dd.obj: allocates a node, then constructs the value through the
// allocator's fallback _Alloc_construct::_Fn (the pool allocator has no
// construct member of its own here).
#include <list>
#include <utility>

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

struct tagDDSortedReferences;

typedef std::pair<tagDDSortedReferences *, tagDDSortedReferences *> DDRefPair;
typedef UTCPoolAllocator<33, DDRefPair> DDRefAlloc;
typedef std::_List_node<DDRefPair, void *> DDRefNode;
typedef UTCPoolAllocator<33, DDRefNode> DDRefNodeAlloc;

namespace std {
template<>
__declspec(noinline)
void _Alloc_construct::_Fn<DDRefNodeAlloc, DDRefPair, DDRefPair>(
    _Wrap_int,
    DDRefNodeAlloc &,
    DDRefPair *_Ptr,
    DDRefPair &&_Val)
{   // construct the value at _Ptr
    ::new (static_cast<void *>(_Ptr)) DDRefPair(std::move(_Val));
}
}

template class std::_List_alloc<false, std::_List_base_types<DDRefPair, DDRefAlloc> >;

// @ 0x10168ea0 exact
template DDRefNode *std::_List_buy<DDRefPair, DDRefAlloc>::_Buynode<DDRefPair>(
    DDRefNode *, DDRefNode *, DDRefPair &&);
