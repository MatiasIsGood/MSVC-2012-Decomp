// @ 0x100fa140 exact
// HeapDelete<StreamMap> from context.obj: destroy the map and free its storage.
// build: ltcg /EHs-c-
#include "pool.h"
#include <map>
#include <sstream>
#include <stdlib.h>

struct _iobuf;
typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > DiagnosticStream;
typedef std::map<_iobuf *, DiagnosticStream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, DiagnosticStream> > > StreamMap;

template<class T> void HeapDelete(T *p)
{
    if (p) {
        delete p;
        free(p);
    }
}

template void HeapDelete<StreamMap>(StreamMap *);
