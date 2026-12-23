// build: ltcg /EHs-c- /Zc:wchar_t-
#include <sstream>
#include "pool.h"

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> > Stream;

// @ 0x10229c60 forced frame align pad
template class std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> >;

void use_stream()
{
    Stream s(3);
    s.rdbuf();
}
