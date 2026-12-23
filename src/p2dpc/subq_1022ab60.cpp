// @ 0x1022ab60 exact
// std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
// UTCPoolAllocator<8, unsigned short> > deleting destructor (??_E, ??_G folded).
// basic_streambuf comes from msvcp110.dll (import call); _Tidy and the vftable are
// this TU's own instantiation.

template<int Pool, class T> class UTCPoolAllocator {};

extern "C" __declspec(dllimport) void __cdecl free(void *);
extern void *g_block;

#pragma warning(disable:4483)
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
    __forceinline virtual ~basic_stringbuf() { _Tidy(); }	// vftable store, _Tidy, ~basic_streambuf
protected:
    __declspec(noinline) void _Tidy();
    Alloc _Al;
};

} // namespace std

template <>
__declspec(noinline) void std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
                                              UTCPoolAllocator<8, unsigned short> >::_Tidy()
{
    free(g_block);
}

template class std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
                                   UTCPoolAllocator<8, unsigned short> >;
