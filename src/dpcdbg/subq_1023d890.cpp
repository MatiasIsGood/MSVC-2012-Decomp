// @ 0x1023d890 forced frame align pad
// build: ltcg
// std::_Tree<...>::insert(_Valty&&) for the LocalSymInfo map (dpcdbg.obj).
// The template overload is picked because the pair from make_pair has a
// non-const key, which is not the tree's value_type.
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
class CompareUTFStrings {
public:
    bool operator()(const unsigned char *left, const unsigned char *right);
};
typedef std::map<const unsigned char *, LocalSymInfo, CompareUTFStrings,
    UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> > > LocalSymMap;

void subq_1023d890_probe(LocalSymMap &map, const unsigned char *key, LocalSymInfo value)
{
    map.insert(std::make_pair(key, value));
}
