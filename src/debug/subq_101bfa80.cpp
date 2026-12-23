// build: ltcg /EHs-c- /Zc:wchar_t-
// Library stringstream move ctor from debug.obj.
#include <sstream>
#include "pool.h"

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> > Stream;

namespace std {
// @ 0x101bfa80 open 82% frame: stack padding is force-only, and LTCG pushes the stringbuf open mode dead
template<> Stream::basic_stringstream(Stream&& _Right)
    : _Mybase(&_Stringbuffer), _Stringbuffer(ios_base::in | ios_base::out)
{	// construct by moving _Right
    _Assign_rv(_STD forward<Stream>(_Right));
}
}

// Caller so the specialization above is emitted.
void UseStream(Stream&& _Right)
{
    Stream _S(_STD move(_Right));
}
