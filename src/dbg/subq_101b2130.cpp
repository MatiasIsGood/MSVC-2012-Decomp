// build: ltcg /D_HAS_EXCEPTIONS=0
// @ 0x101b2130 open 94% layout: the profiled build moved the rebalance and the length-error blocks to the cold area; the _Lrotate/_Rrotate calls keep this tree's name instead of the folded set<unsigned long>/map<unsigned int, long> ones
// Library tree member from dbg.obj: std::_Tree<std::_Tmap_traits<_GUID, tagMOD *,
//     IdScopeManager::LessGuid, UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> >, false>
//     >::_Insert_at<std::pair<const _GUID, tagMOD *> &, _Nodeptr>(bool, _Nodeptr,
//         std::pair<const _GUID, tagMOD *> &, _Nodeptr)
#include "pool.h"
#include <map>
#include <set>
#include <utility>

struct tagMOD;
struct _GUID { unsigned long data1; unsigned short data2, data3; unsigned char data4[8]; };
class IdScopeManager {
public:
    struct LessGuid {
        bool operator()(const _GUID &, const _GUID &) const;
    };
};

typedef std::pair<_GUID, tagMOD *> GuidMod;
typedef std::pair<const _GUID, tagMOD *> GuidEntry;
typedef std::map<_GUID, tagMOD *, IdScopeManager::LessGuid, UTCPoolAllocator<4, GuidMod> > GuidMap;
typedef std::_Tree<std::_Tmap_traits<_GUID, tagMOD *, IdScopeManager::LessGuid,
    UTCPoolAllocator<4, GuidMod>, false> > GuidTree;

// The original link folded identical rotate bodies: the calls inside _Insert_at carry the
// set<unsigned long> and map<unsigned int, long> names. Instantiate those first so their
// COMDATs are the ones kept.
typedef std::_Tset_traits<unsigned long, std::less<unsigned long>,
    UTCPoolAllocator<4, unsigned long>, false> SetKTraits;
template class std::_Tree<SetKTraits>;
typedef std::_Tmap_traits<unsigned int, long, std::less<unsigned int>,
    UTCPoolAllocator<8, std::pair<unsigned int, long> >, false> MapIJTraits;
template class std::_Tree<MapIJTraits>;

template GuidTree::iterator GuidTree::_Insert_at<GuidEntry &, GuidTree::_Nodeptr>(
    bool, GuidTree::_Nodeptr, GuidEntry &, GuidTree::_Nodeptr);
