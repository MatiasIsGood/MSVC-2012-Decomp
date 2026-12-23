// build: ltcg
// @ 0x100fcf90 exact
// Library set member from ecg.obj.
#include "pool.h"
#include <set>
#include <utility>

struct tagCALLGRAPHNODE;
struct tagSYMBOL;
class CallGraphNodeSymbolPairLess {
public:
    bool operator()(const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &, const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &) const;
};

typedef std::set<std::pair<tagCALLGRAPHNODE *, tagSYMBOL *>, CallGraphNodeSymbolPairLess,
    UTCPoolAllocator<8, std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> > > CallPairSet;

// The insert member template is only emitted through a use; keep it out of line.
#pragma inline_depth(0)
std::pair<CallPairSet::iterator, bool> CallPairSetInsert(CallPairSet *set,
        std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &&value)
{
    return set->insert(std::move(value));
}
#pragma inline_depth()
