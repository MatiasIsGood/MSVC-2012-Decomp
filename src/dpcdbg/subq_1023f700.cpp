// @ 0x1023f700 open 88%
// HLSLDbgInfo::GetBytecodeRangesForHLSLSourceRange: maps a source range to the
// bytecode ranges of the code-segment locations it covers (dpcdbg.obj).
#include "pool.h"

// The set member that the original calls, declared but not defined here so the
// call stays out of line.
namespace std {

template <class Vt>
struct _Tree_simple_types { typedef Vt value_type; };

template <class Ty>
class _Tree_val {
public:
    typedef typename Ty::value_type value_type;
    void *_Myhead;
    unsigned _Mysize;
};

template <class Mytree>
class _Tree_const_iterator {
public:
    Mytree *_Ptr;
};

template <class K, class Pr, class A>
class set {
public:
    typedef _Tree_const_iterator<_Tree_val<_Tree_simple_types<K> > > iterator;
    pair<iterator, bool> insert(const K &);
};

} // namespace std

namespace DebugInfoClasses {

struct BytecodeRange {
    unsigned int first;
    unsigned int last;
    bool operator<(const BytecodeRange &) const;
};

typedef std::set<BytecodeRange, std::less<BytecodeRange>,
                 UTCPoolAllocator<8, BytecodeRange> > BytecodeRangeSet;

// One code-segment location: source offset of the segment and its packed
// bytecode position (start in the low 24 bits, length in bits 24..30).
struct HLSLCodeSegLoc {
    unsigned int offset;                            // 0
    unsigned int packed;                            // 4
};

// The source position pair of a code-segment location.
struct HLSLSourceLoc {
    unsigned short first;                           // 0
    unsigned short last;                            // 2
};

// A search key: one source range.
struct HLSLSourceKey {
    unsigned int first;                             // 0
    unsigned int last;                              // 4
};

class HLSLDbgInfo {
public:
    unsigned int count;                             // 0
    HLSLCodeSegLoc *locs;                           // 4
    HLSLSourceLoc *sourceLocs;                      // 8
    unsigned int *order;                            // 0xc
    HLSLSourceKey *keys;                            // 0x10
    unsigned int offsetBase;                        // 0x14
    unsigned int endOffset;                         // 0x18
    void *field_1c;                                 // 0x1c
    void *localSymbols;                             // 0x20
    void *globalSymbols;                            // 0x24
    void GetBytecodeRangesForHLSLSourceRange(unsigned, unsigned, unsigned, unsigned,
                                             BytecodeRangeSet *);
};

} // namespace DebugInfoClasses

using namespace DebugInfoClasses;

extern "C" int __fastcall sub_1023faf0(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
extern "C" bool __fastcall sub_1023e560(unsigned, unsigned, unsigned, unsigned,
                                       unsigned, unsigned, unsigned, unsigned);

__declspec(noinline) extern "C" int __fastcall Compare(const HLSLSourceKey *key, const HLSLSourceKey *entry)
{
    if (key->first != entry->first)
        return key->first < entry->first ? -1 : 1;
    if (key->last != entry->last)
        return key->last < entry->last ? -1 : 1;
    return 0;
}

void HLSLDbgInfo::GetBytecodeRangesForHLSLSourceRange(
    unsigned begin, unsigned end, unsigned codeBegin, unsigned codeEnd,
    BytecodeRangeSet *ranges)
{
    HLSLSourceKey key;
    key.first = begin;
    key.last = end;
    HLSLSourceKey *keys = this->keys;

    unsigned lo = 0;
    if (Compare(&key, keys) > 0) {
        if (Compare(&key, keys + count - 1) > 0) {
            lo = count;
        } else {
            unsigned hi = count - 1;
            while (lo < hi) {
                unsigned mid = (lo + hi) / 2;
                if (Compare(&key, keys + mid) > 0)
                    lo = mid + 1;
                else
                    hi = mid;
            }
        }
    }

    if (lo == count)
        return;

    unsigned i = lo;
    const unsigned *p = order + i;
    for (; i != 0; i--) {
        unsigned k = *--p;
        unsigned codeStart = locs[k].packed & 0xffffff;
        unsigned codeStop = codeStart + (locs[k].packed >> 24 & 0x7f);
        if (sub_1023faf0(begin, end, codeStart, codeStop,
                        sourceLocs[k].first, sourceLocs[k].last) > 0)
            break;
    }

    for (; i < count; i++) {
        unsigned k = order[i];
        unsigned codeStart = locs[k].packed & 0xffffff;
        unsigned codeStop = codeStart + (locs[k].packed >> 24 & 0x7f);
        unsigned sourceFirst = sourceLocs[k].first;
        unsigned sourceLast = sourceLocs[k].last;
        if (sub_1023faf0(codeBegin, codeEnd, codeStart, codeStop,
                        sourceFirst, sourceLast) < 0)
            return;
        if (!sub_1023e560(begin, end, codeBegin, codeEnd,
                         codeStart, sourceFirst, codeStop, sourceLast))
            continue;
        unsigned first = locs[k].offset + offsetBase;
        unsigned last = k == count - 1 ? endOffset : locs[k + 1].offset + offsetBase;
        if (first == last)
            continue;
        BytecodeRange range;
        range.first = first;
        range.last = last;
        ranges->insert(range);
    }
}
