// build: /GS /EHs-c-
// @ 0x1023c230 forced frame align pad
// std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::str
// from p2dpc.obj.  The original keeps every library call out of line except the
// temporary string's destructor, which is just its _Tidy call; inline_depth(0)
// stops the header's inline members and the forceinline dtor still expands.
#include <sstream>
#include "pool.h"

#pragma inline_depth(0)

template <> __forceinline
std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::~basic_string()
{	// destroy the string
    _Tidy(true, 0);
}

template class std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> >;
