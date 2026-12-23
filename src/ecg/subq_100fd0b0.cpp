// @ 0x100fd0b0 open 70%
#include <utility>
#include "cg.h"

class CallGraphNodeSymbolPairLess {
public:
    bool operator()(const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &,
        const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &) const;
};

bool CallGraphNodeSymbolPairLess::operator()(const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &left,
    const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &right) const
{
    return left.first->index < right.first->index;
}
