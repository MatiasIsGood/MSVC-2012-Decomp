// build: ltcg /Ob1 /EHs-c-
// ecg.obj: ECGUpdateConstructorVftableCallTargets - walks the constructor/vftable call
// targets of a call-graph node, marking the types it has seen this pass with a generation
// number and handing each one to ECGUpdateVirtualCallTargets.
#include <list>
#include "pool.h"

struct tagSYMBOL;
struct tagCALLGRAPHNODE;
struct Tuple;

extern unsigned g_103e72b0;      // generation counter

struct tagRICHTYPE {
    tagRICHTYPE *next;          // 0x00
    char field_4[8];            // 0x04
    tagRICHTYPE *field_c;       // 0x0c
    char field_10[4];           // 0x10
    unsigned char flags_14;     // 0x14
    char field_15[0x7b];        // 0x15
    unsigned mark;              // 0x90
};

struct CalleeLink {
    CalleeLink *next;           // 0x00
    tagRICHTYPE *target;        // 0x04
};

struct SiteEntry {
    char field_0[0x10];         // 0x00
    CalleeLink *callees;        // 0x10
    char field_14[4];           // 0x14
};

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;     // 0x00
    char field_4[8];            // 0x04
    tagRICHTYPE *functions;     // 0x0c
    char field_10[0x80];        // 0x10
    unsigned mark;              // 0x90
    char field_94[0x1f];        // 0x94
    unsigned flags;             // 0xb3
    char field_b7[0x3d];        // 0xb7
    unsigned short firstSite;   // 0xf4
    unsigned short endSite;     // 0xf6
    SiteEntry *sites;           // 0xf8
};

struct WorkItem { unsigned long field_0, field_4; };

typedef std::list<tagRICHTYPE *, UTCPoolAllocator<8, tagRICHTYPE *> > TypeList;
typedef std::list<WorkItem, UTCPoolAllocator<41, WorkItem> > WorkList;
typedef std::list<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleList;

template <int Pool, class T> T *Allocate();
void ECGUpdateVirtualCallTargets(tagCALLGRAPHNODE *, tagRICHTYPE *);

// @ 0x10190010 open 80% regalloc: type spills to [ebp-0x1c] here vs [ebp-0x14] there, the generation stays in a stack slot instead of esi, and the list iterators land in different registers; block order follows the profile
void __fastcall ECGUpdateConstructorVftableCallTargets(tagCALLGRAPHNODE *node, tagRICHTYPE *type)
{
    TypeList *work = Allocate<8, TypeList>();
    TypeList *seen = Allocate<8, TypeList>();
    unsigned gen = ++g_103e72b0;

    node->mark ^= (node->mark ^ gen) & 0x7fffffff;
    seen->insert(seen->end(), (tagRICHTYPE *)node);

    for (tagRICHTYPE *p = node->functions; p; p = p->next) {
        if (!(p->flags_14 & 8))
            continue;
        tagRICHTYPE *t = p->field_c;
        if ((t->mark & 0x7fffffff) == gen)
            continue;
        t->mark ^= (t->mark ^ gen) & 0x7fffffff;
        work->insert(work->end(), t);
    }

    while (!((WorkList *)work)->empty()) {
        tagRICHTYPE *p = work->front();
        work->erase(work->begin());
        seen->insert(seen->end(), p);

        for (tagRICHTYPE *q = p->field_c; q; q = q->next) {
            tagRICHTYPE *t = q->field_c;
            if (!t || (t->mark & 0x7fffffff) == gen)
                continue;
            t->mark ^= (t->mark ^ gen) & 0x7fffffff;
            work->insert(work->end(), t);
        }

        if (node->flags & 2) {
            for (unsigned short i = node->firstSite; i < node->endSite; i++) {
                SiteEntry *entry = &node->sites[i - node->firstSite];
                for (CalleeLink *l = entry->callees; l; l = l->next) {
                    tagRICHTYPE *t = l->target;
                    if ((t->mark & 0x7fffffff) == gen)
                        continue;
                    t->mark ^= (t->mark ^ gen) & 0x7fffffff;
                    work->insert(work->end(), t);
                }
            }
        }
    }

    for (TypeList::iterator it = seen->begin(); it != seen->end(); ++it)
        ECGUpdateVirtualCallTargets((tagCALLGRAPHNODE *)*it, type);
}
