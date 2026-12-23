// @ 0x10240630 forced conv ??R?$less@PAUtagSYM@@@std@@QBE_NABQAUtagSYM@@0@Z dead=0
// Library tree member from dpcdbg.obj. The key comparison is a real call in the
// original, so it is kept out of line here.
#include "pool.h"
#include <map>
#include <utility>

struct tagSYM;
struct tagSYMBOL;

namespace std {
template <>
struct less<tagSYM *> {
    __declspec(noinline) bool operator()(tagSYM *const &left, tagSYM *const &right) const;
};
}

bool std::less<tagSYM *>::operator()(tagSYM *const &left, tagSYM *const &right) const
{
    return left < right;
}

typedef std::_Tmap_traits<tagSYM *, tagSYMBOL *, std::less<tagSYM *>,
    UTCPoolAllocator<0, std::pair<tagSYM *, tagSYMBOL *> >, true> SymTraits;
typedef std::_Tree<SymTraits> SymTree;
typedef std::pair<tagSYM *const, tagSYMBOL *> SymEntry;
typedef std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<SymEntry> > > SymIterator;

template std::pair<SymIterator, SymIterator> SymTree::_Eqrange(tagSYM *const &);
