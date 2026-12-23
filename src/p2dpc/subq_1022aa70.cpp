// build: ltcg /Zc:wchar_t-
// Library stream template members from p2dpc.obj.
#include <sstream>
#include "pool.h"

// @ 0x1022aa70 exact
template class std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> >;
