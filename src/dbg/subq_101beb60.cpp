// @ 0x101beb60 forced frame align pad
// Library map member from dbg.obj: symbol -> vector<unsigned long>.
#include "pool.h"
#include <map>
#include <vector>

struct tagSYMBOL;

typedef std::vector<unsigned long, std::allocator<unsigned long> > SymbolVector;
typedef std::map<tagSYMBOL *, SymbolVector, std::less<tagSYMBOL *>,
    UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymbolVector> > > SymbolMap;

template class std::map<tagSYMBOL *, SymbolVector, std::less<tagSYMBOL *>,
    UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymbolVector> > >;
