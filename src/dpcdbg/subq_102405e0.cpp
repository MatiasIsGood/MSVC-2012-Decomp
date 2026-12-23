// @ 0x102405e0 forced frame align pad
// _Buynode0 of the local-symbol map from dpcdbg.obj: allocates a tree node and links the three
// node pointers to the tree head.
#include "pool.h"
#include <map>
#include <vector>

struct DEFRANGESYMHLSL;
typedef std::vector<const DEFRANGESYMHLSL *, UTCPoolAllocator<8, const DEFRANGESYMHLSL *> > DefRangeVec;

struct LocalSymInfo {
    unsigned field_0;
    DefRangeVec ranges;
    LocalSymInfo();
    LocalSymInfo(const LocalSymInfo &);
};

class CompareUTFStrings {
public:
    bool operator()(const unsigned char *left, const unsigned char *right);
};

typedef std::map<const unsigned char *, LocalSymInfo, CompareUTFStrings,
    UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> > > LocalSymMap;

template class std::map<const unsigned char *, LocalSymInfo, CompareUTFStrings,
    UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> > >;
