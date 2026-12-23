// @ 0x100fce10 open 65%
// build: /EHs-c-
// ECGUniqueizeVirtualCallees: deduplicate the temporary virtual callees of one call site.
#include <set>
#include <utility>

struct tagSYMBOL;
struct tagCALLGRAPHNODE;

struct TemporaryCallee {
    TemporaryCallee *next;
    tagCALLGRAPHNODE *node;
    tagSYMBOL *symbol;
};

struct tagVirtualCalleeMapEntry {
    unsigned type;
    long offset;
    tagSYMBOL *symbol;
    unsigned field_c;
    TemporaryCallee *temporary;
    unsigned flags;
};

struct tagCALLGRAPHNODE {
    char field_0[0xb3];
    unsigned flags;
    char field_b7[0x3d];
    unsigned short firstSite, endSite;
    union {
        tagSYMBOL *target;
        void *calls;
        tagVirtualCalleeMapEntry *sites;
    };
};

void *getmem(int pool, unsigned size);

void __fastcall ECGUniqueizeVirtualCallees(tagCALLGRAPHNODE *node, unsigned short site)
{
    tagVirtualCalleeMapEntry *entry = &node->sites[site - node->firstSite];
    std::set<std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> > callees;
    TemporaryCallee *t;
    TemporaryCallee *list;
    std::set<std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> >::iterator it;

    for (t = entry->temporary; t != 0; t = t->next)
        callees.insert(std::pair<tagCALLGRAPHNODE *, tagSYMBOL *>(t->node, t->symbol));
    list = 0;
    for (it = callees.begin(); it != callees.end(); ++it) {
        TemporaryCallee *p = (TemporaryCallee *)getmem(0x2a, sizeof(TemporaryCallee));
        p->next = list;
        p->node = it->first;
        p->symbol = it->second;
        list = p;
    }
    entry->temporary = list;
}
