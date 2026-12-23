// build: ltcg
// @ 0x1022a420 exact
// std::basic_stringstream<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::~basic_stringstream
#include <sstream>
#include "pool.h"

// The original has the stringbuf destructor expanded into the stringstream one: vftable store,
// _Tidy call, streambuf destructor call.
template <>
__forceinline std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::~basic_stringbuf()
{
    _Tidy();
}

template class std::basic_stringstream<char, std::char_traits<char>, UTCPoolAllocator<8, char> >;
