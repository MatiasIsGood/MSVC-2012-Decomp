// build: /Ob1 /EHs-c-
#include "ref_analysis.h"
#include "pool.h"
#include <map>

typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
template<> RefLifetimeInfo *&LifetimeMap::operator[](const int &);
class RefCounting {
    int GetLifetimeFromPushState(Tuple *);
    void FindRefPtrEHInfo(tagFUNC *);
protected:
    LifetimeMap lifetimes;
    __forceinline RefLifetimeInfo *lookup(int key) { return lifetimes[key]; }
};
class RefCountingOpt : public RefCounting {
    bool LifetimeIsMerged(int, tagBV *);
};
struct tagSBVNEXTPOS {
    void *node;
    unsigned remaining[2];
};
unsigned char SbvTestAndSetBit(tagBV *, unsigned long);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);

// @ 0x1004ece0 forced 0,1,2,6,7,8,3,4,5
void RefCounting::FindRefPtrEHInfo(tagFUNC *func)
{
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        if (t->opcode == 0x579) {
            int id = GetLifetimeFromPushState(t);
            if (id) {
                PushState *state = (PushState *)getmem(8, sizeof(PushState));
                state->instruction = t;
                state->next = lookup(id)->states;
                lookup(id)->states = state;
            }
        }
    }
}

// @ 0x101a2f10 open 88% frame: alignment plus block order reproduces the original; explicitly aligning pos gives a different prologue.
bool RefCountingOpt::LifetimeIsMerged(int id, tagBV *visited)
{
    RefLifetimeInfo *info = lookup(id);
    if (info->merged)
        return true;
    if (info->notMerged || SbvTestAndSetBit(visited, id) || !info->field_1c)
        return false;
    if (info->sources) {
        tagSBVNEXTPOS pos;
        tagBV *sources = info->sources;
        for (;;) {
            unsigned long bit = SbvNextEx(sources, &pos);
            if (bit == -1)
                break;
            if (!LifetimeIsMerged(bit, visited)) {
                info->notMerged = true;
                return false;
            }
            sources = 0;
        }
    }
    info->merged = true;
    return true;
}
