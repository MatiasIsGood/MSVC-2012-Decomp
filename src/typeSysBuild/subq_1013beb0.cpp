// build: ltcg /GS
// TypeSystem::Builder::GetPdb: opens a PDB by full path and memoizes it per name.
#include "pool.h"
#include <unordered_map>
#include <list>
#include <utility>
#include <stdlib.h>
#include <string.h>

struct _GUID {
    unsigned long Data1;
    unsigned short Data2, Data3;
    unsigned char Data4[8];
};
struct tagMOD;

class PDB {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual unsigned QueryAge() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual int QuerySignature2(_GUID *) = 0;
};

namespace TypeSystem {
class TRP;
class PdbTRP;

typedef std::unordered_map<unsigned short *, PdbTRP *, std::hash<unsigned short *>,
                           std::equal_to<unsigned short *>,
                           UTCPoolAllocator<37, std::pair<unsigned short *, PdbTRP *> > > Updb37;
typedef std::pair<unsigned short *const, PdbTRP *> PdbPair;
typedef std::list<PdbPair, UTCPoolAllocator<37, std::pair<unsigned short *, PdbTRP *> > > PdbList;

class PdbTRP {
    char field_0[0x14];
    PDB *pdb;

public:
    int Validate(_GUID, unsigned);
};

class Builder {
public:
    int field_0;        // 0x0
    int field_4;        // 0x4
    Updb37 *field_8;    // 0x8
    int field_c;        // 0xc
    int field_10;       // 0x10
    int field_14;       // 0x14
    int field_18;       // 0x18
    TRP *GetPdb(tagMOD *, unsigned short *, _GUID, unsigned, int);
};
} // namespace TypeSystem

extern void *PdbMap;
extern void *PdbList;

char *getmem(unsigned pool, unsigned size);
template <int Pool, class T> T *Allocate()
{
    char *storage = getmem(Pool, sizeof(T));
    if (storage)
        return new (storage) T;
    return 0;
}

unsigned short *__fastcall sub_1013db70(void *map);
void *__fastcall p2malloc(unsigned size);
unsigned short *__fastcall p2wcsdup(const unsigned short *s);
void __fastcall WpaNotifyPdbToLinker(void *entry);
PDB *__fastcall TryOpen(const unsigned short *path, unsigned first, _GUID sig);

// @ 0x1013beb0 open 69%
TypeSystem::TRP *TypeSystem::Builder::GetPdb(tagMOD *mod, unsigned short *name, _GUID guid, unsigned age, int flags)
{
    unsigned short path[0x104];
    _GUID sig = guid;
    unsigned first = guid.Data1;
    Builder *self = this;
    _wfullpath((wchar_t *)path, (const wchar_t *)sub_1013db70(PdbMap), 0x104);
    if (self->field_8 == 0)
        self->field_8 = Allocate<37, Updb37>();
    Updb37 *map = self->field_8;
    PdbTRP *entry = 0;
    for (Updb37::iterator it = map->begin(); it != map->end(); ++it) {
        if (wcscmp((const wchar_t *)(*it).first, (const wchar_t *)path) == 0) {
            entry = (*it).second;
            break;
        }
    }
    if (entry == 0) {
        PDB *pdb = TryOpen(path, first, sig);
        if (pdb == 0)
            return 0;
        unsigned len = ((unsigned)wcslen((const wchar_t *)path) + 1) * 2;
        unsigned short *copy = (unsigned short *)getmem(0x25, len);
        memcpy(copy, path, len);
        map->insert(std::make_pair(copy, (PdbTRP *)pdb));
        char *node = (char *)p2malloc(8);
        *(void **)node = 0;
        *((unsigned short **)node + 1) = p2wcsdup(path);
        WpaNotifyPdbToLinker(node);
        if (::PdbList == 0)
            ::PdbList = node;
        return (TRP *)pdb;
    }
    if (entry->Validate(sig, age) == 0)
        return 0;
    return (TRP *)entry;
}
