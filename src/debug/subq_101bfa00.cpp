// build: /Zc:wchar_t-
// @ 0x101bfa00 exact
// basic_string ctor from (const unsigned short*, count): _Tidy() and assign()
// stay out of line in the original.
#include <string>
#include "pool.h"

template <> __declspec(noinline) void std::basic_string<unsigned short,
    std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >::_Tidy(bool, unsigned);

template <> __declspec(noinline) std::basic_string<unsigned short,
    std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >&
    std::basic_string<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> >::assign(const unsigned short *, unsigned int);

template class std::basic_string<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> >;
