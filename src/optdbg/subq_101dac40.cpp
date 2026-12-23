// Library container member from optdbg.obj: std::list head-node constructor
// (_List_alloc<false, ...>::_List_alloc; the pool allocator has no storage).
// The list holds map-style entries pair<const pair<K,V>, tagBV*> while the
// allocator was written with the mutable pair type (as the mangled name says).
#include "pool.h"
#include <list>
#include <utility>

struct tagBV;

typedef std::pair<std::pair<unsigned long, unsigned long>, tagBV *> BvPair;
typedef std::pair<std::pair<unsigned long, unsigned long> const, tagBV *> BvEntry;
typedef std::_List_base_types<BvEntry, UTCPoolAllocator<9, BvPair> > BvListTypes;

// @ 0x101dac40 forced frame align pad
template class std::_List_alloc<false, BvListTypes>;
