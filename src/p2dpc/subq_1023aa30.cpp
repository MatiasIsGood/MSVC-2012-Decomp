// build: ltcg /Ob0
// @ 0x1023aa30 exact
// std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
// UTCPoolAllocator<8, unsigned short> >::_Tidy from p2dpc.obj. The original imports the
// unsigned short streambuf members from msvcp110.dll as it does the char ones
// (streambuf header's dllimport instantiation), so declare that import first.
#include <sstream>
#include "pool.h"

namespace std {
template class __declspec(dllimport) basic_streambuf<unsigned short, char_traits<unsigned short> >;
}

template class std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<8, unsigned short> >;
