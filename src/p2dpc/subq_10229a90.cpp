// @ 0x10229a90 open 94% regalloc: the count is reloaded from [ebp+8] after the _Tidy call; the original pushes it from ecx
// basic_string<char>(count, ch): the string's cleanup and its assign stay calls in the original.
#include <string>

// The cleanup stays out of line in the original (it is called with (false, 0)).
template <> __declspec(noinline) void std::basic_string<char, std::char_traits<char>,
    std::allocator<char> >::_Tidy(bool, unsigned int);

template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
