// @ 0x100f8b50 forced frame align pad
// _Tree_alloc constructor (the map from tagSYMBOL to a vector of offsets) from dbg.obj.
#include <map>
#include <vector>
#include "pool.h"

struct tagSYMBOL;
typedef std::vector<unsigned long, std::allocator<unsigned long> > SymVec;

template class std::map<tagSYMBOL *, SymVec, std::less<tagSYMBOL *>,
                        UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymVec> > >;
