// build: /GS /EHs-c-
// std::locale::name() from p2dpc.obj.
// The original was compiled with inlining off except for the tiny string
// destructor, which appears as `_Tidy(true)`: every other STL member stays a
// call (the _Yarn one goes through the DLL import). Hand declarations keep
// exactly that: only the destructor has a body here.
namespace std {

template<class _Elem>
struct char_traits;

template<class _Ty>
class allocator;

template<class _Elem, class _Traits, class _Alloc>
class basic_string
{
public:
    basic_string();
    basic_string(const _Elem *);
    basic_string(basic_string&&);
    ~basic_string()
    {
        _Tidy(true);
    }
    void _Tidy(bool _Built = false, unsigned int _Newsize = 0);

private:
    union {
        _Elem _Buf[16];
        struct {
            _Elem *_Ptr;
            unsigned int _Size;
        };
    } _Bx;
    unsigned int _Mysize;
    unsigned int _Myres;
};

typedef basic_string<char, char_traits<char>, allocator<char> > string;

template<class _Elem>
class _Yarn
{
public:
    __declspec(dllimport) const _Elem *c_str() const;
};

class _Locimp
{
public:
    char _pad[0x18];
    _Yarn<char> _Name;
};

class locale
{
public:
    string name() const;

private:
    _Locimp *_Ptr;
};

} // namespace std

// @ 0x1023b420 forced frame align pad
std::string std::locale::name() const
{
    return (_Ptr == 0 ? string() : _Ptr->_Name.c_str());
}
