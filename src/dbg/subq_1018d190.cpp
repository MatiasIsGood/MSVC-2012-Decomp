// build: ltcg /EHs-c-
// dbg.obj: the unordered map of debug string offsets; this is its key comparison.
#include "pool.h"
#include <string.h>
#include <unordered_map>
#include <utility>

namespace Stl {
class ByteStringHash { public: unsigned operator()(const char *) const; };
struct ByteStringEqualTo {
    __declspec(noinline) bool operator()(const char *left, const char *right) const;
};
}

__declspec(noinline) bool Stl::ByteStringEqualTo::operator()(const char *left, const char *right) const
{
    return strcmp(left, right) == 0;
}

typedef std::unordered_map<const char *, unsigned, Stl::ByteStringHash, Stl::ByteStringEqualTo,
    UTCPoolAllocator<4, std::pair<const char *, unsigned> > > StringOffsets;

// @ 0x1018d190 exact
template class std::unordered_map<const char *, unsigned, Stl::ByteStringHash, Stl::ByteStringEqualTo,
    UTCPoolAllocator<4, std::pair<const char *, unsigned> > >;
