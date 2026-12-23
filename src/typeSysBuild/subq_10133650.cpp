// @ 0x10133650 open 0%
// partial: only the 8-argument signature is declared and emitted; the body is not reconstructed
// build: /EHs-c-
// TypeSystem::Builder::ReadTypeInfo from typeSysBuild.obj.
// Stub only: the 8-argument signature is declared and emitted; the body is not
// reconstructed (1179-byte function with a /GS frame, record reads and map inserts).
#include <vector>
#include <unordered_map>
#include <utility>
#include "pool.h"

struct tagILMAP;
struct tagMOD;
struct tagBV;

namespace TypeSystem {

struct OriginalTR {
    int field_0;
    int field_4;
};

typedef std::vector<OriginalTR, UTCPoolAllocator<38, OriginalTR> > OriginalTRVec;
typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > > Uu35;
typedef std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > > Upair36;

class Builder {
public:
    int field_0;
    int field_4;
    int ReadTypeInfo(tagILMAP *, tagMOD *, OriginalTRVec *, Uu35 *, Upair36 *, tagBV *, int, int);
};

int Builder::ReadTypeInfo(tagILMAP *, tagMOD *, OriginalTRVec *, Uu35 *, Upair36 *, tagBV *, int, int)
{
    return 0;
}

} // namespace TypeSystem
