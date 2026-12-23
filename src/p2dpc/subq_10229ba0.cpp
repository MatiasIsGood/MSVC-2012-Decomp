// build: ltcg /EHs-c-
// Library stream template member from p2dpc.obj.
// Hand-declared: the original's STL is older than the VC11 headers, so the base
// streambuf constructor is a call through the import table.
#pragma warning(disable: 4483)

template<int Pool, class T> class UTCPoolAllocator {};

namespace std {
template<class T> struct char_traits;

template<class E, class Tr>
class __declspec(dllimport) basic_streambuf {
public:
    virtual ~basic_streambuf();
protected:
    basic_streambuf();
};

template<class E, class Tr, class Alloc>
class basic_stringbuf : public basic_streambuf<E, Tr> {
public:
    explicit basic_stringbuf(int _Mode) { _Init(0, 0, _Getstate(_Mode)); }
private:
    int _Getstate(int);
protected:
    void _Init(const char *, unsigned, int);
};

int __declspec(noinline) basic_stringbuf<char, char_traits<char>, UTCPoolAllocator<8, char> >::_Getstate(int)
{
    return 0;
}

} // namespace std

// @ 0x10229ba0 forced frame align pad
template class std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> >;
