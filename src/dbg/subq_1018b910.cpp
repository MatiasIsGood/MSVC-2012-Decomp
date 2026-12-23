// @ 0x1018b910 open 74% frame: the original 8-aligns its frame (and esp,-8; locals off esp), ours does not; registers and block order follow from that
// IdScopeManager::EncodeIdCrossScope from dbg.obj: the cross-scope id of a module/id pair,
// cached in the ids map and allocated per module when first seen.
#include "pool.h"
#include <map>
#include <set>
#include <vector>
#include <utility>

struct tagMOD;
class IdScopeManager;

struct TypeScope {
    char field_0[0x50];
    unsigned long firstLocalId;    // 0x50
    tagMOD *importedModule;        // 0x54
};
struct rwlock {
    void AcquireExclusive();
    void Release();
};
struct tagMOD {
    char field_0[0x2c8];
    TypeScope *scope;              // 0x2c8
    rwlock *lock;                  // 0x2cc
};
namespace CodeViewInfo {
class DecoratedItemId {
public:
    unsigned __int64 field_0;
    DecoratedItemId(bool, unsigned long);
};
class CrossScopeId {
public:
    unsigned __int64 field_0;
};
}
using CodeViewInfo::DecoratedItemId;
using CodeViewInfo::CrossScopeId;
class AutoWriteLock {
public:
    rwlock *lock;                  // 0x00
    bool field_4;                  // 0x04
    AutoWriteLock(rwlock *, char *, int);
};

class IdScopeManager {
public:
    tagMOD *module;                                                                // 0x00
    std::map<std::pair<tagMOD *, unsigned long>, CrossScopeId,
             std::less<std::pair<tagMOD *, unsigned long> >,
             UTCPoolAllocator<4, std::pair<const std::pair<tagMOD *, unsigned long>,
                                           CrossScopeId> > > ids;                // 0x04
    std::set<unsigned long, std::less<unsigned long>,
             UTCPoolAllocator<4, unsigned long> > used;                             // 0x0c
    std::map<tagMOD *, unsigned, std::less<tagMOD *>,
             UTCPoolAllocator<4, std::pair<tagMOD *const, unsigned> > > modules;    // 0x14
    std::vector<tagMOD *, UTCPoolAllocator<4, tagMOD *> > moduleList;               // 0x1c
    std::vector<std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > >
        perModuleIds;                                                              // 0x28
    char field_34[0x10];                                                           // 0x34
    unsigned field_44;                                                             // 0x44
    unsigned field_48;                                                             // 0x48

    bool IsIdCrossScope(tagMOD *, unsigned long);
    unsigned long EncodeIdCrossScope(tagMOD *, bool, unsigned long);
};

unsigned long IdScopeManager::EncodeIdCrossScope(tagMOD *source, bool flag, unsigned long id)
{
    if (!IsIdCrossScope(source, id))
        return id;

    TypeScope *scope = source->scope;
    tagMOD *owner = source;
    std::pair<tagMOD *, unsigned long> key;
    if (id < scope->firstLocalId) {
        owner = scope->importedModule;
        DecoratedItemId item(flag, id);
        key = std::make_pair(owner, (unsigned long)item.field_0);
        rwlock *lock = source->lock;
        lock->AcquireExclusive();
        std::map<std::pair<tagMOD *, unsigned long>, CrossScopeId,
                 std::less<std::pair<tagMOD *, unsigned long> >,
                 UTCPoolAllocator<4, std::pair<const std::pair<tagMOD *, unsigned long>,
                                               CrossScopeId> > >::iterator it = ids.find(key);
        if (it != ids.end()) {
            unsigned long result = it->second.field_0;
            lock->Release();
            return result;
        }
    }

    std::map<tagMOD *, unsigned, std::less<tagMOD *>,
             UTCPoolAllocator<4, std::pair<tagMOD *const, unsigned> > >::iterator mit =
        modules.find(source);
    unsigned long packed;
    if (mit == modules.end()) {
        modules.insert(std::make_pair(source, field_48));
        moduleList.push_back(source);
        ++field_48;
        perModuleIds.resize(field_48);
        packed = field_48;
    } else {
        unsigned index = mit->second;
        std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > &list =
            perModuleIds[index];
        list.push_back(id);
        unsigned size = (unsigned)(list.end() - list.begin());
        packed = ((unsigned long)(index | 0xfffff800u) << 20) | size;
        CrossScopeId value = {packed};
        ids.insert(std::make_pair(key, value));
        source->lock->Release();
    }

    AutoWriteLock writeLock(source->lock, 0, 0);
    used.insert(packed);
    if (writeLock.field_4)
        writeLock.lock->Release();
    return packed;
}
