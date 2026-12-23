// build: ltcg
// @ 0x102405b0 forced frame align pad
// std::set<TupleBytecodeInfo, ...>::_Buyheadnode (std::_Tree_alloc member) from dpcdbg.obj.
// The allocator's allocate stays out of line in this object, so it is rebuilt locally with the
// same public name; getmem is not inlined here.
#include <set>
#include <utility>

char *getmem(unsigned pool, unsigned size);

template<int Pool, class T>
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
    __declspec(noinline) pointer allocate(size_type n) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    __declspec(noinline) pointer allocate(size_type n, const void *) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    void deallocate(pointer, size_type) const {}     // a pool is freed as a whole
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
    pointer address(reference r) const { return &r; }
    const_pointer address(const_reference r) const { return &r; }
    void construct(pointer p, const T &v) const { new ((void *)p) T(v); }
    template <class U> void construct(pointer p, U &&v) const { new ((void *)p) T(std::forward<U>(v)); }
    void destroy(pointer p) const { p->~T(); }
};

template <int P, class T, int Q, class U>
inline bool operator==(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return true; }
template <int P, class T, int Q, class U>
inline bool operator!=(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return false; }

namespace DebugInfoClasses {
struct CDPCDbgInfoGenerator {
    struct TupleBytecodeInfo { unsigned int a, b, c; bool operator<(const TupleBytecodeInfo &) const; };
};
}
typedef std::set<DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo, std::less<DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo>, UTCPoolAllocator<8, DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo> > TbiSet;
template class std::set<DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo, std::less<DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo>, UTCPoolAllocator<8, DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo> >;
