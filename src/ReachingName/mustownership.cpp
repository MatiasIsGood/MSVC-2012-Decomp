// ReachingNameAnalyzer::ReachingToMustOwnership (ReachingName.obj), with the map as the public names spell it:
// its allocator draws from pool 9.
#include <unordered_map>
#include "pool.h"

struct tagBV {
    void *head;
    unsigned char pool;                         // +4
};
struct tagSYM;
struct SymInfo {
    char pad_0[0xc];
    tagSYM *sym;                                // +0xc
};
struct tagSYM {
    char pad_0[0x20];
    unsigned id;                                // +0x20
    tagSYM *field_24;                           // +0x24
    SymInfo *info;                              // +0x28
    char pad_2c[0xc];
    tagBV *defs;                                // +0x38
};
class Tuple;
enum tagMEMPOOL;

tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvCopy(tagBV *dst, tagBV *src);
void SbvAnd(tagBV *dst, tagBV *src);

namespace ReachingName {

struct ReachingNamingDefInfo {
    tagSYM *reg;                                // +0
    tagSYM *name;                               // +4
};

class ReachingNameAnalyzer {
    tagBV *ReachingToMustOwnership(ReachingNamingDefInfo *info);

public:
    class SymRegPairHash {
    public:
        size_t operator()(const std::pair<unsigned long, unsigned long> &p) const
        {
            return p.first + (p.second << 16);
        }
    };

private:
    typedef std::pair<unsigned long, unsigned long> SymRegPair;
    typedef std::unordered_map<SymRegPair, tagBV *, SymRegPairHash, std::equal_to<SymRegPair>,
        UTCPoolAllocator<9, std::pair<SymRegPair, tagBV *> > > MustOwnershipMap;

    MustOwnershipMap mustOwnership;             // +0
};

// The definitions a symbol and the register it sits in have in common, computed once for each such pair.
// @ 0x101e1930 open 86% inline: the original calls the iterators' operator!=, and with that call forced and shrinkwrap off only the size of the frame differs: 0x18 bytes with an unused lowest word, 0x14 here
tagBV *ReachingNameAnalyzer::ReachingToMustOwnership(ReachingNamingDefInfo *info)
{
    tagSYM *reg = info->name->info->sym;
    tagSYM *name = info->name->field_24;
    SymRegPair key(name->id, reg->id);
    MustOwnershipMap::iterator it = mustOwnership.find(key);
    if (it != mustOwnership.end())
        return it->second;
    tagBV *result = BvAllocPbv((tagMEMPOOL)9);
    result->pool = 9;
    tagBV *defs = info->reg->defs;
    if (!defs)
        defs = name->defs;
    if (defs) {
        tagBV *regDefs = reg->defs;
        SbvCopy(result, defs);
        SbvAnd(result, regDefs);
    }
    mustOwnership[key] = result;
    return result;
}

} // namespace ReachingName
