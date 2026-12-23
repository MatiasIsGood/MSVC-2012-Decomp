// @ 0x101ce200 exact
// ListerString default constructor: the base zeroes _Mysize/_Myres, then _Tidy() is a call.
#include <string>
#include "pool.h"

// The pool string's _Tidy is a function of its own in the original (0x101d0ec0): declared here, not defined, so
// the constructor calls it instead of inlining it.
template <> __declspec(noinline) void std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >::_Tidy(bool, unsigned int);

template class std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >;
