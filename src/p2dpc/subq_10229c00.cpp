// build: ltcg /EHs-c-
// @ 0x10229c00 forced frame align pad
#include <sstream>
#include "pool.h"

typedef std::basic_stringstream<char, std::char_traits<char>, UTCPoolAllocator<8, char> > Stream;

namespace std {
// The original is an LTCG constant-argument clone: the virtual-base init flag is
// folded to true (no branch) and the buffer is built with the fixed mode in|out.
template<> Stream::basic_stringstream(ios_base::openmode)
    : _Mybase(&_Stringbuffer), _Stringbuffer(ios_base::in | ios_base::out)
{ }
}

// Caller with constants so LTCG folds the vbase flag in the clone above.
void UseStream()
{
    Stream s(3);
}
