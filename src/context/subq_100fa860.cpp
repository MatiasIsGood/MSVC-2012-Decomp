// @ 0x100fa860 exact
// _Tree_alloc constructor of the context stream map (std::map with the pool-48 allocator).
#include "pool.h"
#include <map>
#include <sstream>
#include <utility>

struct _iobuf;

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > DiagnosticStream;

template class std::_Tree_alloc<false, std::_Tree_base_types<std::pair<_iobuf *const, DiagnosticStream>,
    UTCPoolAllocator<48, std::pair<_iobuf *, DiagnosticStream> > > >;
