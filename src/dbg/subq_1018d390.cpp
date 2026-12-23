// @ 0x1018d390 exact
// Library _Hash member from dbg.obj: _Buynode_if_nil of the string-offset map.
#include "pool.h"
#include <unordered_map>
#include <utility>

namespace Stl {
class ByteStringHash { public: unsigned operator()(const char *) const; };
struct ByteStringEqualTo { bool operator()(const char *, const char *) const; };
}

typedef std::_Umap_traits<const char *, unsigned int,
    std::_Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo>,
    UTCPoolAllocator<4, std::pair<const char *, unsigned int> >, false> StringOffsetTraits;

template class std::_Hash<StringOffsetTraits>;
