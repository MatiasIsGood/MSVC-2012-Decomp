// build: ltcg
// std::basic_string<char>::assign(unsigned, char) from p2dpc.obj: an LTCG
// constant-argument clone for count 1 (the count argument is never read).
#include <string>

// Both callees stay calls in the original. In the original _Grow's trim
// argument is false at every call, so the whole-program link drops it and
// leaves `push ecx` at the call (docs/codegen.md); _Newsize differs between
// callers, so it is still passed. A second caller with a runtime size keeps it
// that way here.
template <> __declspec(noinline) bool std::basic_string<char, std::char_traits<char>,
    std::allocator<char> >::_Grow(unsigned int _Newsize, bool)
{
    if (_Myres < _Newsize)
        _Myres = _Newsize;
    return _Newsize != 0;
}

bool grow_probe(std::string& _Str, unsigned _Newsize)
{
    return _Str._Grow(_Newsize);
}

bool (std::string::*g_grow_ptr)(unsigned, bool) = &std::string::_Grow;

template <> __declspec(noinline) void std::basic_string<char, std::char_traits<char>,
    std::allocator<char> >::_Chassign(unsigned int, unsigned int, char);

// @ 0x1023ad40 open 96% regalloc: _Grow's dead trim argument is push 0 in ours, push ecx in the original
template <> std::basic_string<char, std::char_traits<char>, std::allocator<char> >&
std::basic_string<char, std::char_traits<char>, std::allocator<char> >::assign(
    unsigned int, char _Ch)
{
    // count is always 1 at the single call site, so it is not read
    if (_Grow(1))
        _Chassign(0, 1, _Ch);
    _Eos(1);
    return *this;
}

template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;

// keeps the clone in the object
std::string& (std::string::*g_assign_ptr)(unsigned int, char) = &std::string::assign;
