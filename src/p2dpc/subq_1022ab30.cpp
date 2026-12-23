// build: ltcg /EHs-c-
// @ 0x1022ab30 exact
// std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char>>
// scalar deleting destructor (??_E, ICF-folded with ??_G): sets the vftable,
// calls _Tidy(), calls the imported basic_streambuf destructor, then deletes
// when bit 0 of the flags argument is set. Hand-declared with its real mangled
// names; the class-specific operator delete forwards to the CRT's imported
// operator delete so the deleting dtor calls the IAT slot.
#pragma warning(disable: 4483)
extern "C" __declspec(dllimport) void __cdecl __identifier("??3@YAXPAX@Z")(void *);

template<int _Pool, class _Ty> class UTCPoolAllocator {};

namespace std {

template<class _Elem> struct char_traits;

template<class _Elem, class _Traits>
class basic_streambuf
{
public:
    __declspec(dllimport) virtual ~basic_streambuf();
};

template<class _Elem, class _Traits, class _Alloc>
class basic_stringbuf : public basic_streambuf<_Elem, _Traits>
{
public:
    __forceinline virtual ~basic_stringbuf()
    {
        _Tidy();
    }

    __forceinline static void __cdecl operator delete(void *_Ptr)
    {
        __identifier("??3@YAXPAX@Z")(_Ptr);
    }

protected:
    void _Tidy();
};

}

void subq_1022ab30_probe(std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> > *_Ptr)
{
    delete _Ptr;
}

template class std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> >;
