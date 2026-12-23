// build: /EHs-c-
// Scalar deleting destructor of basic_stringbuf<unsigned short,
// std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> > from context.obj.
// Hand-declared: the original's STL is older than the VC11 headers, so the base
// streambuf destructor and operator delete are calls through the import table.
#pragma warning(disable: 4483)

template<int Pool, class T> class UTCPoolAllocator {};

extern "C" __declspec(dllimport) void __cdecl __identifier("??3@YAXPAX@Z")(void *);
__forceinline void __cdecl operator delete(void *p) throw() { __identifier("??3@YAXPAX@Z")(p); }

namespace std {

template<class T> struct char_traits;

template<class E, class Tr>
class __declspec(dllimport) basic_streambuf {
public:
    virtual ~basic_streambuf();
};

template<class E, class Tr, class Alloc>
class basic_stringbuf : public basic_streambuf<E, Tr> {
public:
    __forceinline virtual ~basic_stringbuf() { _Tidy(); } // vftable store, _Tidy, ~basic_streambuf
protected:
    __declspec(noinline) void _Tidy();
};

} // namespace std

// @ 0x101bd210 exact
template class std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> >;
