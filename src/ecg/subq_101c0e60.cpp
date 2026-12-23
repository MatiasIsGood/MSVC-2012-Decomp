// @ 0x101c0e60 open
// ECGBuildVirtualCalleeMap: builds the virtual callee map of one call-graph node
// (ecg.obj, 700 bytes).
// build: ltcg /Ob1 /EHs-c-
#include "pool.h"
#include <list>
#include <vector>

struct tagBV;
struct tagCALLGRAPHNODE;
struct tagRICHTYPE;
struct tagSYMBOL;
struct VirtualCall;
struct WorkItem;
typedef std::list<WorkItem, UTCPoolAllocator<41, WorkItem> > WorkList;

struct tagSBV;
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    signed char pool;
};
struct tagSBVNEXTPOS { unsigned state[3]; };

struct tagVirtualCalleeMapEntry {
    unsigned type;
    long offset;
    tagSYMBOL *symbol;
    unsigned field_c;
    void *temporary;
    unsigned flags;
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;
    char field_8[0x8e];
    char field_96[0x1d];
    unsigned char flags;                // 0xb3
    char field_b4[0x40];
    unsigned short firstSite, endSite;   // 0xf4, 0xf6
    tagVirtualCalleeMapEntry *sites;     // 0xf8
    unsigned char flags_fc;             // 0xfc
};
struct tagSYMBOL {
    char field_0[0x28];
    unsigned long id;
    unsigned field_2c;
    tagRICHTYPE *type;
    char field_34[0xc];
    unsigned long slot;                 // 0x40
};
struct tagRICHTYPE {
    unsigned long id;
    unsigned char kind;                 // 4
    char field_5[0x1b];
    void *modifiers;                    // 0x20
};
struct tagMODIFIER {
    char field_0[0x18];
    int field_18;
};
#pragma pack(pop)

namespace TypeSystem {

struct VftableSlot;
struct SlotTable { VftableSlot **begin, **end; };
class Vftable {
public:
    unsigned field_0;
    SlotTable *slots;
    VftableSlot *GetSlot(unsigned long);
};
struct VftableSlot { tagSYMBOL *sym; VftableSlot *next; };

class Builder;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;

class Builder {
public:
    tagSYMBOL *LookUpSymbol(unsigned long);
};

tagRICHTYPE *GetTypeWithId(unsigned);
Vftable *VftableAtOffset(tagRICHTYPE *, unsigned long);
void OverriddenOrInheritSet(Vftable *, unsigned long, tagSYMBOL *, tagBV *,
                            std::vector<Vftable *, UTCPoolAllocator<8, Vftable *> > *, int);
}

tagRICHTYPE *ClassOf(tagSYMBOL *);
int TypeIsOpen(tagRICHTYPE *);

enum tagMEMPOOL { GraphPool = 8 };
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFreeList(tagBV *);
void SbvFree(tagBV *);
unsigned long SbvCount(tagBV *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);

tagCALLGRAPHNODE *ECGGetFunctionSymbolNode(tagSYMBOL *);
void ECGAddTemporaryVirtualCallee(tagCALLGRAPHNODE *, tagCALLGRAPHNODE *, tagSYMBOL *, unsigned short);
void ECGAddToWorkList(WorkList &, tagSYMBOL *, int);

void GetLiveAndDeadCallTargetSet(
    std::vector<TypeSystem::Vftable *, UTCPoolAllocator<8, TypeSystem::Vftable *> > &,
    tagBV *, tagBV *, tagSYMBOL *, tagRICHTYPE *, unsigned long, unsigned long,
    tagCALLGRAPHNODE *, unsigned short, VirtualCall *&);

static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (signed char)pool;
    return set;
}

void __fastcall ECGBuildVirtualCalleeMap(tagCALLGRAPHNODE *node, WorkList &worklist,
                                        tagBV *bv, VirtualCall *&vcalls)
{
    if (!(node->flags & 4))
        return;

    node->flags |= 2;
    tagBV *live = NewSet(GraphPool);
    tagBV *dead = NewSet(GraphPool);
    std::vector<TypeSystem::Vftable *, UTCPoolAllocator<8, TypeSystem::Vftable *> > tables;

    for (unsigned short site = node->firstSite; site != node->endSite; ++site) {
        tagVirtualCalleeMapEntry *entry = &node->sites[site - node->firstSite];
        tagSYMBOL *symbol = entry->symbol;
        if (!symbol || entry->offset == -1) {
            entry->flags |= 1;
            continue;
        }
        tagRICHTYPE *type = TypeSystem::GetTypeWithId(entry->type);
        unsigned long offset = entry->offset;
        if (!type) {
            type = ClassOf(symbol);
            if (type->kind == 9)
                offset = 0;
            else if (type->modifiers && ((tagMODIFIER *)type->modifiers)->field_18) {
                entry->flags |= 1;
                continue;
            } else
                offset = 0;
        }
        TypeSystem::Vftable *table = TypeSystem::VftableAtOffset(type, offset);
        unsigned long slot = symbol->slot;
        bool outOfRange = false;
        if (!table || slot >= (unsigned long)(table->slots->end - table->slots->begin))
            outOfRange = true;
        if (TypeIsOpen(type) || outOfRange) {
            entry->flags |= 1;
            if (outOfRange)
                continue;
        }
        TypeSystem::VftableSlot *slotEntry = table->GetSlot(slot);
        SbvFreeList(live);
        tables.clear();
        TypeSystem::OverriddenOrInheritSet(table, slot, slotEntry->sym, live, &tables, 0);
        SbvFreeList(dead);
        GetLiveAndDeadCallTargetSet(tables, bv, dead, slotEntry->sym, type, offset, slot,
                                    node, site, vcalls);

        if (SbvCount(dead) > 5) {
            entry->flags |= 1;
            continue;
        }

        tagSBVNEXTPOS pos;
        for (unsigned long i = SbvNextEx(dead, &pos); i != -1; i = SbvNextEx(0, &pos)) {
            tagSYMBOL *sym = TypeSystem::builder.value->LookUpSymbol(i);
            tagCALLGRAPHNODE *callee = ECGGetFunctionSymbolNode(sym);
            if (!callee) {
                entry->flags |= 1;
                continue;
            }
            ECGAddTemporaryVirtualCallee(node, callee, sym, site);
        }

        tagSBVNEXTPOS pos2;
        for (unsigned long j = SbvNextEx(dead, &pos2); j != -1; j = SbvNextEx(0, &pos2)) {
            tagSYMBOL *sym = TypeSystem::builder.value->LookUpSymbol(j);
            tagCALLGRAPHNODE *callee = ECGGetFunctionSymbolNode(sym);
            if (callee && !(callee->flags_fc & 0xc))
                ECGAddToWorkList(worklist, callee->symbol, 0);
        }
    }

    SbvFree(live);
    SbvFree(dead);
}
