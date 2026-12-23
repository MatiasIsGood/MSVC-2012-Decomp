// @ 0x10229b00 exact
// basic_string<char> default ctor: _String_val() zeroes _Mysize/_Myres, then _Tidy() is a call.
#include <string>

// The string's cleanup stays out of line in the original (0x10229b00 calls it).
template <> __declspec(noinline) void std::basic_string<char, std::char_traits<char>,
    std::allocator<char> >::_Tidy(bool, unsigned int);

template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
