// @ 0x100fcff0 open 76% inline: the original _Insert_nohint is the _Leftish-folded clone and calls the iterator compare; ours saves this in ebx and inlines it
// Library set member from ecg.obj: _Tree<_Tset_traits<pair<tagCALLGRAPHNODE *, tagSYMBOL *>, ...> >::_Insert_nohint.
// _Nil_obj is the empty _Nil the insert helpers are called with; it has no public name, so it is spelled with the
// address of the original's byte (0x103fa8fa), which is what the comparison knows it by.
#define _Nil_obj g_103fa8fa
#define _HAS_EXCEPTIONS 0
// build: ltcg
#include "pool.h"
#include <set>

struct tagCALLGRAPHNODE;
struct tagSYMBOL;
class CallGraphNodeSymbolPairLess {
public:
    bool operator()(const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &, const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &) const;
};

typedef std::set<std::pair<tagCALLGRAPHNODE *, tagSYMBOL *>, CallGraphNodeSymbolPairLess,
    UTCPoolAllocator<8, std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> > > CgNodeSet;

namespace std {
typedef _Tree_val<_Tree_simple_types<std::pair<tagCALLGRAPHNODE *const, tagSYMBOL *> > > CgTreeVal;
template <> __declspec(noinline) bool _Tree_const_iterator<CgTreeVal>::operator==(
    const _Tree_const_iterator<CgTreeVal> &right) const
{
    return this->_Ptr == right._Ptr;
}
}

template class std::set<std::pair<tagCALLGRAPHNODE *, tagSYMBOL *>, CallGraphNodeSymbolPairLess,
    UTCPoolAllocator<8, std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> > >;

unsigned CgInsertSink;
void InsertCgNode(CgNodeSet &s, std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &&v)
{
    CgInsertSink = s.insert(std::move(v)).second;
}
