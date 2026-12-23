// @ 0x10240b80 exact
// std::multimap<tagSYM *, tagSYMBOL *>::equal_range (std::_Tree member) from dpcdbg.obj.
#include "pool.h"
#include <map>

struct tagSYM;
struct tagSYMBOL;

template class std::_Tree<std::_Tmap_traits<tagSYM *, tagSYMBOL *, std::less<tagSYM *>,
    UTCPoolAllocator<0, std::pair<tagSYM *, tagSYMBOL *> >, true> >;
