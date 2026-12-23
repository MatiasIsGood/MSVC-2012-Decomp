// build: ltcg /D_HAS_EXCEPTIONS=0
// Library tree member from dpcdbg.obj: std::map insert without hint (_Insert_nohint).
#include "pool.h"
#include <map>
#include <utility>

struct tagSYM;

// Compares UTF-8 names. The body is given here (it never reads the functor
// object) so the compiler knows an empty comparator needs no real object.
class CompareUTFStrings {
public:
    __declspec(noinline) bool operator()(const unsigned char *left,
        const unsigned char *right);
};

bool CompareUTFStrings::operator()(const unsigned char *left,
    const unsigned char *right)
{
    while (*left != 0 && *left == *right) {
        ++left;
        ++right;
    }
    return (*left < *right);
}

typedef std::map<const unsigned char *, tagSYM *, CompareUTFStrings,
    UTCPoolAllocator<0, std::pair<const unsigned char *, tagSYM *> > > SymbolMap;
typedef std::_Tree_val<std::_Tree_simple_types<SymbolMap::value_type> > SymbolTree;

// The original calls the iterator comparisons out of line instead of inlining them.
namespace std {
template <> __declspec(noinline) bool _Tree_const_iterator<SymbolTree>::operator==(
    const _Tree_const_iterator<SymbolTree> &right) const
{
    return this->_Ptr == right._Ptr;
}
}

// @ 0x1023cf00 open 94% regalloc: c2 spills `this` to a second slot that lives
// until the _Insert_at call, so the frame is 4 bytes larger ([ebp-0xc] holds it
// and the begin() temp moves to [ebp-0x10]); original reuses [ebp-4] and keeps
// `this` in ebx. Every instruction is otherwise the same.
template class std::map<const unsigned char *, tagSYM *, CompareUTFStrings,
    UTCPoolAllocator<0, std::pair<const unsigned char *, tagSYM *> > >;
