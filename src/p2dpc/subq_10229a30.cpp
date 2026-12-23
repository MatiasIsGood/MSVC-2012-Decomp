// @ 0x10229a30 forced frame align pad
#include <string>
#include "pool.h"

// The string's cleanup stays out of line in the original (the ctor calls it).
template <> __declspec(noinline) void std::basic_string<char, std::char_traits<char>,
    UTCPoolAllocator<8, char> >::_Tidy(bool, unsigned int);

template class std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> >;
