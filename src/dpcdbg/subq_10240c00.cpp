// build: ltcg
// @ 0x10240c00 exact
// std::_Tree<_Tmap_traits<const unsigned char *, tagSYM *, CompareUTFStrings, ...>>::find
// from dpcdbg.obj. The iterator comparison stays a call: the original has it out of line.
#include "pool.h"
#include <map>

struct tagSYM;

extern "C" __declspec(dllimport) int __cdecl _mbscmp(const unsigned char *, const unsigned char *);

class CompareUTFStrings {
public:
    bool operator()(const unsigned char *left, const unsigned char *right);
};

// Defined here so LTCG sees that the call reads no compare state; the original had
// CompareUTFStrings in the same whole program and passed any value as `this`.
__declspec(noinline) bool CompareUTFStrings::operator()(const unsigned char *left, const unsigned char *right)
{
    return _mbscmp(left, right) < 0;
}

typedef std::map<const unsigned char *, tagSYM *, CompareUTFStrings,
    UTCPoolAllocator<0, std::pair<const unsigned char *, tagSYM *> > > GroupSharedSymbols;

namespace std {
template <>
__declspec(noinline) bool GroupSharedSymbols::const_iterator::operator==(
    const GroupSharedSymbols::const_iterator &other) const
{
    return _Mynode() == other._Mynode();
}
}

template class std::_Tree<std::_Tmap_traits<const unsigned char *, tagSYM *, CompareUTFStrings,
    UTCPoolAllocator<0, std::pair<const unsigned char *, tagSYM *> >, false> >;
