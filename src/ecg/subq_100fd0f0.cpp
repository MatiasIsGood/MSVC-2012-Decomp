// build: ltcg
// @ 0x100fd0f0 open 98% layout: the throw block is cross-jumped into a shared cold stub in the original (jae out of the function), and the rebalance blocks sit in a profile order; pairing them needs the throw block to pair
// Library tree member from ecg.obj: _Tree::_Insert_at for the call graph node/symbol set.
#include "pool.h"
#include <set>
#include <utility>

struct tagCALLGRAPHNODE;
struct tagSYMBOL;

class CallGraphNodeSymbolPairLess {
public:
    bool operator()(const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &,
                    const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &) const;
};

template class std::set<std::pair<tagCALLGRAPHNODE *, tagSYMBOL *>, CallGraphNodeSymbolPairLess,
    UTCPoolAllocator<8, std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> > >;

