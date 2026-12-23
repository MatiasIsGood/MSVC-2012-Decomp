// build: ltcg /Ob1 /O2
// @ 0x1010b320 open 89% regalloc: sym/callee/bucket registers differ; the pogo block is cold in the original (profile) so callee is a spilled caller-saved value there
// Marks the callees of a function as bottom-up safe before it is read.
#include <intrin.h>
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagSYMBOL;
struct tagSYMLIST {
    tagSYMLIST *next;      // 0x00
    tagSYMBOL *sym;        // 0x04
};
struct IncomingEdge {
    IncomingEdge *next;    // 0x00
    char field_4[8];
    tagSYMLIST *source;    // 0x0c
};
struct ScheduleInfo {
    char field_0[0xc];
    IncomingEdge *incoming;  // 0x0c
};
struct MapEntry {
    MapEntry *next;        // 0x00
    tagSYMBOL *sym;        // 0x04
    void *beSym;           // 0x08
    union {
        unsigned pasIndex;
        struct {
            unsigned char isExpanding : 1;
            unsigned char isBottomUpSafe : 1;
        };
    };                     // 0x0c
    unsigned char field_10;
    char field_11[3];
    unsigned isVisited : 1;
};
struct FESYMMAP {
    MapEntry *buckets[0x400];
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x28];
    unsigned hash;         // 0x28
    char field_2c[0xf];
    unsigned long flags_3b; // 0x3b
    char field_3f[0x19];
    ScheduleInfo *schedule;  // 0x58
    char field_5c[0x4e];
    tagSYMBOL *thunk;      // 0xaa
    unsigned flags_ae;     // 0xae
    char field_b2[8];
    long indegree;         // 0xba
    tagSYMLIST *deps;      // 0xbe
};
#pragma pack(pop)

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern int tls_index;
char *getmem(unsigned, unsigned);
bool CompilingDynamicInitializer();
void SSMarkIsBottomUpSafe(tagSYMBOL *);

class MTDependencyGraph {
public:
    void MarkCalleesBottomupSafe(tagSYMBOL *);
};

void MTDependencyGraph::MarkCalleesBottomupSafe(tagSYMBOL *sym)
{
    unsigned isImport = (sym->flags_3b >> 10) & 1;
    __assume(isImport <= 1);
    if (isImport)
        return;
    if (CompilingDynamicInitializer())
        return;
    IncomingEdge *edge = sym->schedule->incoming;
    if (!edge)
        return;
    do {
        tagSYMBOL *callee = edge->source->sym;
        bool viaThunk = false;
        if (PogoMasterFlag.value && callee->thunk && (callee->flags_ae & 8)) {
            callee = callee->thunk;
            viaThunk = true;
        }
        for (tagSYMLIST *dep = callee->deps; dep; dep = dep->next) {
            if (dep->sym != sym)
                continue;
            FESYMMAP *map = (FESYMMAP *)((char *)((void **)__readfsdword(0x2c))[tls_index] + 0x858);
            MapEntry **bucket = &map->buckets[callee->hash & 0x3ff];
            MapEntry *entry = *bucket;
            while (entry && entry->sym != callee)
                entry = entry->next;
            if (!entry) {
                entry = (MapEntry *)getmem(0, sizeof(MapEntry));
                entry->sym = callee;
                entry->next = *bucket;
                *bucket = entry;
            }
            entry->isBottomUpSafe = 1;
            if (viaThunk)
                SSMarkIsBottomUpSafe(callee->thunk);
            break;
        }
        edge = edge->next;
    } while (edge);
}
