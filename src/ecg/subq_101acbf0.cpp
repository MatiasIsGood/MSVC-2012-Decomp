// @ 0x101acbf0 forced 0,2,4,5,7,3,6,1
// Library set members from ecg.obj.
// build: ltcg
#include "pool.h"
#include <set>
#include <utility>

struct tagCALLGRAPHNODE;
struct tagSYMBOL;
class CallGraphNodeSymbolPairLess {
public:
    bool operator()(const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &, const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &) const;
};

template class std::set<std::pair<tagCALLGRAPHNODE *, tagSYMBOL *>, CallGraphNodeSymbolPairLess,
    UTCPoolAllocator<8, std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> > >;
