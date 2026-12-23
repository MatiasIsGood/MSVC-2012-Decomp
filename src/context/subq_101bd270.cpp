// build: ltcg /Zc:wchar_t-
// The scalar deleting destructor of the map value pair
// std::pair<_iobuf * const, basic_stringstream<wchar_t, char_traits<wchar_t>, UTCPoolAllocator<48, wchar_t> > >
// (context.obj). `operator delete` is empty (pool memory is freed as a whole), so the delete flag is never read.
#include <sstream>
#include <utility>
#include "pool.h"

struct _iobuf;

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > Stream;

typedef std::pair<_iobuf * const, Stream> StreamPair;

void __cdecl operator delete(void *) {}

StreamPair *subq_101bd270_p;

// @ 0x101bd270 exact
void subq_101bd270_probe()
{
    delete subq_101bd270_p;
}
