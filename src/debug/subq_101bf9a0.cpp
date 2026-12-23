// @ 0x101bf9a0 exact
// basic_string<char> ctor from const char*: _Tidy() and assign() stay out of line in the original.
#include <string>

// Both callees are functions of their own in the original (0x101bf9a0 calls them): declared here as noinline
// specializations, so the constructor calls them instead of inlining them.
template <> __declspec(noinline) void std::basic_string<char, std::char_traits<char>,
    std::allocator<char> >::_Tidy(bool, unsigned int);

template <> __declspec(noinline) std::basic_string<char, std::char_traits<char>,
    std::allocator<char> >& std::basic_string<char, std::char_traits<char>,
    std::allocator<char> >::assign(const char *);

template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
