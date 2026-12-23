// std::basic_string<char>::_Grow from debug.obj. The bool argument is never read
// (an LTCG clone specialized for _Trim == false), and _Xlen/_Copy stay calls.
namespace std {

template<class _Elem>
struct char_traits
{
    static void assign(_Elem & _Left, const _Elem & _Right)
    {
        _Left = _Right;
    }
};

template<class _Ty>
class allocator;

template<class _Elem, class _Traits, class _Alloc>
class basic_string
{
public:
    typedef unsigned int size_type;

    static const size_type _BUF_SIZE = 16;

    size_type max_size() const
    {
        return (size_type)-2;
    }

    _Elem *_Myptr()
    {
        return (_BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf);
    }

    bool _Grow(size_type _Newsize, bool _Trim = false);
    void _Copy(size_type _Newsize, size_type _Oldlen);
    __declspec(noreturn) void _Xlen() const;
    void _Eos(size_type _Newsize)
    {
        _Traits::assign(_Myptr()[_Mysize = _Newsize], _Elem());
    }

    union {
        _Elem _Buf[_BUF_SIZE];
        _Elem *_Ptr;
    } _Bx;
    size_type _Mysize;
    size_type _Myres;
};

typedef basic_string<char, char_traits<char>, allocator<char> > string;

}

// @ 0x101bffb0 forced 0,1,2,3,4,5,6,7,8
template<> bool std::string::_Grow(std::string::size_type _Newsize, bool)
{
    if (max_size() < _Newsize)
        _Xlen();    // result too long
    if (_Myres < _Newsize)
        _Copy(_Newsize, _Mysize);    // reallocate to grow
    else if (_Newsize == 0)
        _Eos(0);    // new size is zero, just null terminate
    return (0 < _Newsize);
}

// The original object has this member out of line; taking its address keeps it.
typedef bool (std::string::*GrowFn)(std::string::size_type, bool);
struct StringAccess : std::string
{
    static GrowFn Grow()
    {
        return static_cast<GrowFn>(&StringAccess::_Grow);
    }
};
GrowFn volatile g_grow = StringAccess::Grow();
