// build: /EHs-c-
// @ 0x10135cd0 exact
// Allocate a hash map from the type-system pool (typeSysBuild.obj).
// The map's constructor stays a call in the original, so only its declaration is here.
#include <new>

char *__fastcall getmem(unsigned pool, unsigned size);

namespace std {

template <class T> struct hash;
template <class T> struct equal_to;
template <class T1, class T2> struct pair;

template <class K, class V, class H, class E, class A>
class unordered_map {
public:
    typedef unsigned size_type;

    explicit unordered_map(size_type _Buckets);

private:
    int _Pad[8];    // 32 bytes: the original allocates 0x20
};

} // namespace std

template <int Pool, class T>
class UTCPoolAllocator;

struct tagRICHTYPE;

typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>,
    UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> > > RichMap;

template <int Pool, class T, class Arg>
T *__fastcall Allocate(Arg &&arg)
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T(arg) : 0;
}

template RichMap *__fastcall Allocate<35, RichMap, unsigned int>(unsigned int &&);
