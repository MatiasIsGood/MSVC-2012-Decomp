// build: /Zc:wchar_t-
// @ 0x101bfa30 exact
// basic_string default ctor: _String_val() zeroes _Mysize/_Myres, then _Tidy() is called.
#include <sstream>
#include "pool.h"

// The pool string's cleanup stays out of line in the original (0x101bfa30 calls it).
template <> __declspec(noinline) void std::basic_string<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> >::_Tidy(bool, unsigned);

template class std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >;
