// @ 0x101344e0 open 2%
// typeSysBuild.obj: TypeSystem::Builder::ProcessILRecord - reads one IL record from
// the type stream. 1927 bytes, mostly cold; only the prologue and the record read
// are reconstructed here.
#include "pool.h"
#include <vector>
#include <unordered_map>

namespace TypeSystem { struct OriginalTR; }
struct tagILMAP {
    unsigned char *pb;          // 0: read cursor into the IL stream
};
struct tagBV;
struct tagMOD;

enum INIT_TYPE {
    INIT_TYPE_ERROR = -1,
    INIT_TYPE_NONE = 0
    };

namespace TypeSystem {
class Builder {
public:
    INIT_TYPE ProcessILRecord(tagILMAP *,
        std::vector<OriginalTR, UTCPoolAllocator<38, OriginalTR> > *,
        std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
            UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > > *,
        unsigned int &,
        std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>, std::equal_to<unsigned int>,
            UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > > *,
        tagBV *, int, int &, int &, int &, tagMOD *);
};
}

INIT_TYPE TypeSystem::Builder::ProcessILRecord(tagILMAP *_Ilmap,
    std::vector<TypeSystem::OriginalTR, UTCPoolAllocator<38, TypeSystem::OriginalTR> > *,
    std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
        UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > > *,
    unsigned int &, 
    std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>, std::equal_to<unsigned int>,
        UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > > *,
    tagBV *, int, int &, int &, int &, tagMOD *)
{
    unsigned char *_Pb = _Ilmap->pb;
    int _Record = (signed char)*_Pb;
    _Ilmap->pb = _Pb + 1;
    if (_Record == 0xb)
        {
        int _Kind = *_Ilmap->pb;
        _Ilmap->pb = _Ilmap->pb + 1;
        if (_Kind != 0x80)
            _Kind = (unsigned short)(signed char)_Kind;
        }
    return INIT_TYPE_NONE;
}
