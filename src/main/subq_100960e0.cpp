// build: ltcg
// @ 0x100960e0 open 67% other: the original's profile build dropped the try/catch EH prolog of _Insert_hint; the real header keeps it 67%
// std::_Tree<std::_Tmap_traits<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER>,
//     std::less<tagSYMBOL *>, UTCPoolAllocator<48, std::pair<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > >,
//     false> >::_Insert_hint from main.obj.
#include "pool.h"
#include <map>
#include <utility>

struct tagSYMBOL;
union _LARGE_INTEGER {
    long long QuadPart;
    };

typedef std::pair<_LARGE_INTEGER, _LARGE_INTEGER> LargePair;

template class std::map<tagSYMBOL *, LargePair, std::less<tagSYMBOL *>,
    UTCPoolAllocator<48, std::pair<tagSYMBOL *, LargePair> > >;
