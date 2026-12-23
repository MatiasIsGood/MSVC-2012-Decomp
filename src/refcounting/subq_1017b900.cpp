// Whether the lifetime of a node can be merged by extension (refcounting.obj).
#include "pool.h"
#include <map>

struct tagSYM;
struct tagBV { int field_0; unsigned char field_4; };
enum tagMEMPOOL { LifetimePool = 8 };
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned);
int SbvTestBit(tagBV *, unsigned);

class Tuple {
public:
    void *field_0;                // 0x00
    Tuple *next;                  // 0x04
    int opcode;                   // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;
    unsigned char condition;
    unsigned typeBits;            // 0x10
    int field_14;                 // 0x14
    Tuple *prev;                  // 0x18
    int field_1c;
    int line;                     // 0x20
    union { tagSYM *sym; int field_24; };
    int field_28;
    int field_2c;
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
};

struct tagSYM {
    int field_0;
    void *symbol;
    unsigned char kind;
    unsigned char field_9, field_a, field_b;
    void *owner;
    int field_10;
    int lifetime;                 // 0x14
};
struct LifetimeLink {
    LifetimeLink *next;           // 0x00
    Tuple *instr;                 // 0x04
};
struct RefLifetimeInfo {
    Tuple *operand;               // 0x00
    bool field_4, field_5;
    LifetimeLink *field_8;         // 0x08
    LifetimeLink *field_c;        // 0x0c
    bool field_10;
    void *states;                 // 0x14
    int field_18;                 // 0x18
    bool notMerged, merged;
    tagBV *field_20;              // 0x20
};
typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
template<> RefLifetimeInfo *&LifetimeMap::operator[](const int &);

class RefCounting {
protected:
    LifetimeMap lifetimes;
    bool field_8;
    int lifetimeCount;
    __forceinline RefLifetimeInfo *lookup(int key) { return lifetimes[key]; }
};
class RefCountingOpt : public RefCounting {
    bool MergeLifetimesByExtension(Tuple *);
    bool Instr1ReachesInstr2(Tuple *, Tuple *);
    Tuple *DefinedBySingleLifetime(Tuple *, RefLifetimeInfo *);
};

struct tagSSAUse { int field_0; Tuple *instr; };
struct tagSSARec {
    unsigned count;               // 0x00
    int field_4;
    tagSSAUse *uses;              // 0x08
};
extern __declspec(thread) char tls_0[];

int SsaCmpOpLeafs(Tuple *, Tuple *);

// @ 0x1017b900 open 82%
bool RefCountingOpt::MergeLifetimesByExtension(Tuple *node)
{
    Tuple *dst = node->dst;
    if (!((1 << dst->kind) & 0xe))
        return false;
    RefLifetimeInfo *dstInfo = lookup(dst->sym->lifetime);
    Tuple *src = node->src;
    if (!((1 << src->kind) & 0xe))
        return false;
    RefLifetimeInfo *srcInfo = lookup(src->sym->lifetime);
    Tuple *single = DefinedBySingleLifetime(src, srcInfo);
    if (!single)
        return false;
    LifetimeLink *link = srcInfo->field_c;
    if (!link)
        return false;
    for (; link; link = link->next) {
        Tuple *instr = link->instr;
        if (Instr1ReachesInstr2(node, instr)) {
            if (instr->opcode != 0x521)
                return false;
            if (!SsaCmpOpLeafs(instr->src, single))
                return false;
            break;
        }
    }
    LifetimeLink *dlink = dstInfo->field_c;
    if (!dlink) {
        Tuple *def = single->prev;
        Tuple *cmp = def->prev;
        if (cmp->opcode == 0x529)
            return false;
        tagSSARec *recs = (tagSSARec *)(tls_0 + 0x114cc);
        tagSSARec *rec = &recs[def->field_14 >> 2];
        for (unsigned i = 0; i < rec->count; i++) {
            Tuple *use = rec->uses[i].instr;
            if (use == node)
                break;
            if (use->opcode == 0x522) {
                if (Instr1ReachesInstr2(node, use))
                    return false;
                if (Instr1ReachesInstr2(use, node))
                    return false;
                break;
            }
            if (use->flags & 2) {
                if (Instr1ReachesInstr2(use, node))
                    return false;
                if (Instr1ReachesInstr2(node, use))
                    return false;
                break;
            }
            if (use->opcode == 0x529)
                return false;
        }
    }
    for (; dlink; dlink = dlink->next) {
        if (dlink->instr == node)
            continue;
        if (!Instr1ReachesInstr2(node, dlink->instr))
            continue;
        LifetimeLink *l = srcInfo->field_c;
        if (!l)
            continue;
        Tuple *instr = l->instr;
        while (instr->opcode == 0x521) {
            if (Instr1ReachesInstr2(instr, dlink->instr))
                return false;
            l = l->next;
            if (!l)
                break;
            instr = l->instr;
        }
    }
    if (node->field_2c != single->field_2c)
        return false;
    if (node->opcode != 0x522)
        node->flags |= 2;
    if (!dstInfo->field_20) {
        tagBV *bv = BvAllocPbv(LifetimePool);
        bv->field_4 = 8;
        dstInfo->field_20 = bv;
    }
    SbvSetBit(dstInfo->field_20, srcInfo->field_18);
    return true;
}
