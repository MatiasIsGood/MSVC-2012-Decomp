// @ 0x1004d800 open 91% type: the opcode switch (0x521 empty, 0x510/0x520/0x522 shared, default notMerged), the dst/src trackability tests, the lifetime map lookup, DefinedBySingleLifetime and the bv bit are placed right, but the original's two nested link scans (0x521 use reached by t, then 0x522/leaf/post-dominate) keep their own register state and locals ([ebp+0xf], [ebp+0xb], [ebp+8]) that this spelling reconstructs differently
// build: /Ob1 /EHs-c-
#include "tuple.h"
#include "pool.h"
#include <map>

struct tagBV { int field_0; unsigned char field_4; };
enum tagMEMPOOL { LifetimePool = 8 };
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvSetBit(tagBV *bv, unsigned long bit);

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[11];
    int lifetime;                  // 0x14
};
struct LifetimeLink {
    LifetimeLink *next;
    Tuple *instr;
};
struct RefLifetimeInfo {
    Tuple *operand;
    bool field_4, field_5;
    LifetimeLink *field_8;
    LifetimeLink *field_c;
    bool field_10;
    void *states;
    bool notMerged, merged;
    tagBV *field_1c;
    char field_20[8];
    int field_28, field_2c;
};
typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
template<> RefLifetimeInfo *&LifetimeMap::operator[](const int &);
class RefCounting {
protected:
    LifetimeMap lifetimes;
    bool field_8;
    int lifetimeCount;
};
class RefCountingOpt : public RefCounting {
    bool IsTrackableLifetimeInSsa(Tuple *);
    bool MergeLifetimesByExtension(Tuple *);
    bool Instr1ReachesInstr2(Tuple *, Tuple *);
    bool Instr1PostDominatesInstr2(Tuple *, Tuple *);
    Tuple *DefinedBySingleLifetime(Tuple *, RefLifetimeInfo *);
    void MergeLifetime(Tuple *, RefLifetimeInfo *, int);
};
int SsaCmpOpLeafs(Tuple *, Tuple *);

// Merges the lifetime of t into the lifetime it names: one lifetime per operand, following the
// instructions that reach it.
void RefCountingOpt::MergeLifetime(Tuple *t, RefLifetimeInfo *info, int lifetime)
{
    unsigned op = t->opcode;
    if (op == 0x521)
        return;
    if (op == 0x510 || op == 0x520 || op == 0x522) {
        if (!IsTrackableLifetimeInSsa(t->dst)) {
            info->notMerged = true;
            return;
        }
        Tuple *src = t->src;
        if (src->kind == 7) {
            if (MergeLifetimesByExtension(t)) {
                if (!info->field_1c) {
                    tagBV *bv = BvAllocPbv(LifetimePool);
                    bv->field_4 = 8;
                    info->field_1c = bv;
                }
                SbvSetBit(info->field_1c, src->sym->lifetime);
            }
            return;
        }
        if (t->opcode == 0x510) {
            MergeLifetimesByExtension(t);
            return;
        }
        if (!IsTrackableLifetimeInSsa(src)) {
            info->notMerged = true;
            return;
        }
        if (((1u << src->kind) & 0xe) == 0)
            return;
        int lt = src->sym->lifetime;
        if (lt == lifetime) {
            if (t->opcode == 0x520)
                MergeLifetimesByExtension(t);
            return;
        }
        RefLifetimeInfo *info2 = lifetimes[lt];
        if (info2->field_4) {
            MergeLifetimesByExtension(t);
            return;
        }
        Tuple *d = DefinedBySingleLifetime(src, info2);
        if (!d) {
            MergeLifetimesByExtension(t);
            return;
        }
        if (info->field_10) {
            MergeLifetimesByExtension(t);
            return;
        }
        bool found = false;
        bool done = true;
        for (LifetimeLink *l = info->field_c; l; l = l->next) {
            Tuple *instr = l->instr;
            if (instr->opcode != 0x521) {
                MergeLifetimesByExtension(t);
                break;
            }
            if (!Instr1ReachesInstr2(t, instr))
                continue;
            found = true;
            for (LifetimeLink *m = info2->field_c; m; m = m->next) {
                Tuple *instr2 = m->instr;
                if (instr2->opcode == 0x522) {
                    done = Instr1PostDominatesInstr2(instr, instr2);
                    break;
                }
                if (SsaCmpOpLeafs(instr2->src, d) && Instr1PostDominatesInstr2(instr, instr2)) {
                    done = false;
                    break;
                }
            }
            if (!done)
                break;
        }
        if (!found || !done) {
            info->notMerged = true;
            return;
        }
        if (!info->field_1c) {
            tagBV *bv = BvAllocPbv(LifetimePool);
            bv->field_4 = 8;
            info->field_1c = bv;
        }
        SbvSetBit(info->field_1c, lt);
        return;
    }
    info->notMerged = true;
}
