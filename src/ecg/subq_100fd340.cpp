// build: ltcg
// @ 0x100fd340 forced 0,2,4,5,7,3,6,1
// Library set member from ecg.obj: std::_Tree<std::_Tset_traits<...> >::_Rrotate,
// the right rotation around a node.
#include "pool.h"
#include <set>

struct tagCALLGRAPHNODE;
struct tagSYMBOL;
class CallGraphNodeSymbolPairLess {
public:
    bool operator()(const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &, const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &) const;
};
template class std::set<std::pair<tagCALLGRAPHNODE *, tagSYMBOL *>, CallGraphNodeSymbolPairLess,
    UTCPoolAllocator<8, std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> > >;
