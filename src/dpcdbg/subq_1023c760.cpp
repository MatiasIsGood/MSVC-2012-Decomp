// @ 0x1023c760 exact
// build: ltcg /Ob1 /EHs-c-
// Allocate<8, TupleBytecodeSet>: pool allocation of the TupleBytecodeInfo set in dpcdbg.obj.
// The pool allocator is spelled out here because this translation unit calls getmem
// with its arguments in registers (__fastcall), unlike the plain declaration in pool.h.
#include <set>

char *__fastcall getmem(unsigned pool, unsigned size);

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
    pointer allocate(size_type n) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    pointer allocate(size_type n, const void *) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    void deallocate(pointer, size_type) const {}
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
    pointer address(reference r) const { return &r; }
    const_pointer address(const_reference r) const { return &r; }
    void construct(pointer p, const T &v) const { new ((void *)p) T(v); }
    template <class U> void construct(pointer p, U &&v) const { new ((void *)p) T(std::forward<U>(v)); }
    void destroy(pointer p) const { p->~T(); }
};

namespace DebugInfoClasses {

class CDPCDbgInfoGenerator {
public:
    // Only the type identity matters for this function; the members are not seen here.
    struct TupleBytecodeInfo {
        unsigned field_0;
    };
};

}

typedef DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo TupleBytecodeInfo;
typedef UTCPoolAllocator<8, TupleBytecodeInfo> TupleBytecodeAlloc;
typedef std::set<TupleBytecodeInfo, std::less<TupleBytecodeInfo>, TupleBytecodeAlloc> TupleBytecodeSet;

template <int Pool, class T>
T *__fastcall Allocate()
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T : 0;
}

// Inline the outer layers of set's constructor, but keep the tree allocator's call.
#pragma inline_depth(4)
template TupleBytecodeSet *__fastcall Allocate<8, TupleBytecodeSet>();
