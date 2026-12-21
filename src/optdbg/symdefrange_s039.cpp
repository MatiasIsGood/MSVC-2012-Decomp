// build: /Ob1 /EHs-c-

struct CV_LVARFLAGS {
    unsigned short bits;
};

namespace CPPCollectionClasses {

template<int N> class PooledMemoryAllocator {};

template<int N, class A> class Buffer {
public:
    Buffer();
    char data[N + 0x10];
};

template<class A> class String : public Buffer<0x100, A> {
    int field_110;
public:
    __forceinline String() : field_110(0) { Append(""); }
    void Append(char const *s);
};

template<class T, int N, class A> class Array : public Buffer<N * sizeof(T), A> {
    unsigned count;
public:
    Array() : count(0) {}
};

} // namespace CPPCollectionClasses

namespace OptDbg {

struct ReachingNameRange {
    int fields[7];
};

struct SymDefRangeInfo {
    CPPCollectionClasses::String<CPPCollectionClasses::PooledMemoryAllocator<8> > name;
    unsigned int field_114;
    CV_LVARFLAGS field_118;
    CPPCollectionClasses::Array<ReachingNameRange, 0x40, CPPCollectionClasses::PooledMemoryAllocator<8> > ranges;
    SymDefRangeInfo(char const *n, unsigned long arg, CV_LVARFLAGS flags);
};

// @ 0x101dad30 forced frame align pad
SymDefRangeInfo::SymDefRangeInfo(char const *n, unsigned long arg, CV_LVARFLAGS flags)
    : field_114(arg), field_118(flags)
{
    name.Append(n);
}

} // namespace OptDbg
