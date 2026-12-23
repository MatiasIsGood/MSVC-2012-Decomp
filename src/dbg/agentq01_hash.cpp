// build: /EHs-c-
// Library unordered_map member from dbg.obj.
#include "pool.h"
#include <unordered_map>

namespace Stl {
class ByteStringHash {
public:
    size_t operator()(const char *text) const { return (size_t)text; }
};
struct ByteStringEqualTo {
    bool operator()(const char *left, const char *right) const { return left == right; }
};
}

// The offsets of debug strings, keyed by the string, kept in pool 4.
typedef std::unordered_map<const char *, unsigned, Stl::ByteStringHash, Stl::ByteStringEqualTo,
    UTCPoolAllocator<4, std::pair<const char *, unsigned> > > StringOffsets;

// The hash table constructor: the list and the bucket array of 8, with the maximum load factor 1.
// @ 0x100fe6c0 forced inline ??0?$list@U?$pair@QBDI@std@@V?$UTCPoolAllocator@$03U?$pair@PBDI@std@@@@@std@@QAE@ABV?$UTCPoolAllocator@$03U?$pair@PBDI@std@@@@@Z#1/??0?$_List_buy@U?$pair@QBDI@std@@V?$UTCPoolAllocator@$03U?$pair@PBDI@std@@@@@std@@QAE@ABV?$UTCPoolAllocator@$03U?$pair@PBDI@std@@@@@Z#1/??0?$_List_alloc@$0A@U?$_List_base_types@U?$pair@QBDI@std@@V?$UTCPoolAllocator@$03U?$pair@PBDI@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$03U?$pair@PBDI@std@@@@@Z no; conv ??0?$_List_alloc@$0A@U?$_List_base_types@U?$pair@QBDI@std@@V?$UTCPoolAllocator@$03U?$pair@PBDI@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$03U?$pair@PBDI@std@@@@@Z dead=1
template class std::unordered_map<const char *, unsigned, Stl::ByteStringHash, Stl::ByteStringEqualTo,
    UTCPoolAllocator<4, std::pair<const char *, unsigned> > >;
