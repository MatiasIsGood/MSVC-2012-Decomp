// build: ltcg /EHs-c- /Zc:wchar_t-
#include <sstream>
#include "pool.h"

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> > Stream;
typedef std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> > Buf;

// @ 0x101bfaf0 exact
template<> Stream::basic_stringstream(std::ios_base::openmode)
    : std::basic_iostream<unsigned short, std::char_traits<unsigned short> >(&_Stringbuffer),
      _Stringbuffer(std::ios_base::in | std::ios_base::out) {}

void use_stream(std::ios_base::openmode mode)
{
    Stream s(3);
    s.rdbuf();
    Buf b(mode);
    b.str();
}
