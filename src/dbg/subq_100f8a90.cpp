// @ 0x100f8a90 forced frame align pad
// std::_Tree_alloc constructor for the pair-keyed pool map of dbg.obj.
#include "pool.h"
#include <map>
#include <utility>

struct tagMOD;

typedef std::pair<tagMOD *, unsigned long> ModRange;
typedef std::pair<ModRange, unsigned long> ModRangeEntry;
typedef UTCPoolAllocator<4, ModRangeEntry> ModRangeAllocator;

template class std::map<ModRange, unsigned long, std::less<ModRange>, ModRangeAllocator>;
