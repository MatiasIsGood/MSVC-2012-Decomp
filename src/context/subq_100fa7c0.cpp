// context.obj: a map from an open file to the string stream that reads it.
#include "pool.h"
#include <map>
#include <sstream>
#include <utility>

struct _iobuf;
typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > WStream;
typedef std::_Tmap_traits<_iobuf *, WStream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, WStream> >, false> IobufStreamTraits;

// @ 0x100fa7c0 exact
template void std::_Tree<IobufStreamTraits>::_Tidy();
