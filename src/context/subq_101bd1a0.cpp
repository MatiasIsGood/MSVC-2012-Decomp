// build: /EHs-c- /Zc:wchar_t-
// @ 0x101bd1a0 exact
// basic_stringstream<unsigned short, char_traits<unsigned short>,
// UTCPoolAllocator<48, unsigned short> > destructor from context.obj.
// The iostream part is the real header hierarchy; the sstream part is
// hand-declared because the original's STL had ~basic_stringbuf inline
// (_Tidy, then the imported ~basic_streambuf).
#include <istream>

template<int Pool, class T> class UTCPoolAllocator {};

namespace std {

template<class E, class Tr, class Alloc>
class basic_stringbuf : public basic_streambuf<E, Tr> {
public:
    __forceinline virtual ~basic_stringbuf() { _Tidy(); }
protected:
    __declspec(noinline) void _Tidy();
    E *_Seekhigh;
    int _Mystate;
    Alloc _Al;
};

template<class E, class Tr, class Alloc>
class basic_stringstream : public basic_iostream<E, Tr> {
public:
    virtual ~basic_stringstream() {}
private:
    basic_stringbuf<E, Tr, Alloc> _Stringbuffer;
};

} // namespace std

template class std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> >;
