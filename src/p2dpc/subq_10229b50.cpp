// @ 0x10229b50 forced frame align pad
// std::basic_string<unsigned short, ...>::basic_string(const unsigned short *, unsigned int):
// _String_val() zeroes _Mysize/_Myres, _Tidy() and assign() stay out of line.
#include <string>
#include "pool.h"

template <> __declspec(noinline) void std::basic_string<unsigned short,
    std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> >::_Tidy(bool, unsigned int);

template class std::basic_string<unsigned short, std::char_traits<unsigned short>,
                                 UTCPoolAllocator<8, unsigned short> >;
