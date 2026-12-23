// build: ltcg /D_HAS_EXCEPTIONS=0
// @ 0x1023cfc0 exact
// std::_Tree<std::_Tmap_traits<const unsigned char *, LocalSymInfo, CompareUTFStrings,
//     UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> >, false> >::_Insert_nohint
// from dpcdbg.obj.
#include "pool.h"
#include <map>
#include <utility>
#include <vector>

struct DEFRANGESYMHLSL;
typedef std::vector<const DEFRANGESYMHLSL *, UTCPoolAllocator<8, const DEFRANGESYMHLSL *> > DefRangeVec;
struct LocalSymInfo {
    unsigned field_0;
    DefRangeVec ranges;
};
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
typedef std::map<const unsigned char *, LocalSymInfo, CompareUTFStrings,
    UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> > > LocalSymMap;

namespace std {
typedef _Tree_val<_Tree_simple_types<std::pair<const unsigned char *const, LocalSymInfo> > > LocalSymVal;

template <>
__declspec(noinline) bool _Tree_const_iterator<LocalSymVal>::operator==(
    const _Tree_const_iterator<LocalSymVal> &_Right) const
{
    return this->_Ptr == _Right._Ptr;
}

template <>
__declspec(noinline) void _Tree<_Tmap_traits<const unsigned char *, LocalSymInfo, CompareUTFStrings,
    UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> >, false> >::_Destroy_if_not_nil(
    _Nodeptr _Newnode)
{   // node exists, destroy it
    this->_Getal().destroy(std::addressof(this->_Myval(_Newnode)));
    this->_Getal().deallocate(_Newnode, 1);
}
} // namespace std

// The template insert overload is picked because the pair from make_pair has a
// non-const key, which is not the tree's value_type.
void subq_1023cfc0_probe(LocalSymMap &map, const unsigned char *key, LocalSymInfo value)
{
    map.insert(std::make_pair(key, value));
}
