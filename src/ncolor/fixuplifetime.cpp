// build: /GS
// Decide which reloads can recompute their operands. After the decision,
// clone the selected definitions and find stores for any remaining loads.
#include <malloc.h>
#include "accessors.h"

CHECKED_READ(defs)

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

enum tagMEMPOOL { MP_0 = 0, MP_8 = 8 };
struct tagBV {
    void *head;
    signed char pool;
};
tagBV *BvAllocPbv(tagMEMPOOL);

struct tagSYM {
    unsigned type;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char pad_d[0x1b];
    tagSYM *reg;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *ChangeToReg(Tuple *, tagSYM *);
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;
    unsigned start;
    unsigned end;
};
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    int field_4;
    Tuple *def;
    int field_c;
    unsigned block;
    unsigned position;
    unsigned defPosition;
    unsigned flags;
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0x1c];
    tagNCOLLOAD *loads;
    char pad_24[0x14];
    unsigned flags;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    tagNCOLREGION *regions;
    int field_c;
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs;
    char pad_18[8];
    tagBV *stores;
    char pad_24[0x28];
    unsigned flags;
};
enum { AT_START = 1, BEFORE = 2, RECALC = 4 };

struct FixupThread {
    char pad_0[0xdcf4];
    int optimize;
    char pad_dcf8[0xf654 - 0xdcf8];
    Tuple **tuples;
};
extern __declspec(thread) FixupThread tls_0;

int NColCanRecalc(tagNCOLLIFETIME *, unsigned);
int NColRecalcUsesExtraReg(tagNCOLLIFETIME *, unsigned);
int NColLoadCanBeRecalcd(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
int NColCheckForUncolored(unsigned, int);
unsigned NColUniqueReachingDef(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned *);
void NColAddComponentUses(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
void NColDetermineStores(tagNCOLLIFETIME *);

// @ 0x10069ad0 open 96% frame: holding the initial region through the variable-size definition array adds a spill
void NColCalcFixupCodeForLifetime(tagNCOLLIFETIME *life)
{
    tagBV *stores = BvAllocPbv(MP_8);
    stores->pool = MP_8;
    life->stores = stores;
    if (life->flags & 0x20)
        return;
    tagNCOLREGION *region = life->regions;
    tagNCOLREGION *first = region;
    while (first && !first->loads)
        first = first->next;
    if (!first)
        return;

    if (tls_0.optimize && !FWvmSafe && !(life->flags & 8) && Read_defs(life)) {
        int recalc = 0;
        int reload = 0;
        int uncolored = 0;
        unsigned type = (life->sym->type >> 12) & 31;
        int integer;
        if (((1u << type) & 0x1e) || type == 6 || type == 7)
            integer = 1;
        else
            integer = 0;
        if (!Read_defs(life)->next) {
            unsigned def = Read_defs(life)->position;
            if (NColCanRecalc(life, def) && !NColRecalcUsesExtraReg(life, def)) {
                for (region = life->regions; region; region = region->next) {
                    for (tagNCOLLOAD *l = region->loads; l; l = l->next) {
                        if ((region->flags & 8) || !NColLoadCanBeRecalcd(life, l, def)) {
                            reload = 1;
                        } else {
                            l->flags |= RECALC;
                            l->defPosition = def;
                            recalc = 1;
                        }
                    }
                }
                uncolored = NColCheckForUncolored(def, integer);
            }
        } else {
            int count = 0;
            for (tagNCOLTUPNUMLIST *d = Read_defs(life); d; d = d->next)
                ++count;
            unsigned *defs = (unsigned *)_alloca((count + 1) * sizeof(unsigned));
            for (; region; region = region->next) {
                for (tagNCOLLOAD *l = region->loads; l; l = l->next) {
                    if (region->flags & 8) {
                        reload = 1;
                        continue;
                    }
                    NColUniqueReachingDef(life, l, defs);
                    unsigned def = defs[0];
                    if (!def || !NColCanRecalc(life, def) || NColRecalcUsesExtraReg(life, def)) {
                        reload = 1;
                        continue;
                    }
                    int i;
                    for (i = 0; i < count && defs[i]; ++i) {
                        unsigned pos = defs[i];
                        if (!NColLoadCanBeRecalcd(life, l, pos))
                            break;
                        uncolored |= NColCheckForUncolored(pos, integer);
                    }
                    if (i < count && defs[i]) {
                        reload = 1;
                        continue;
                    }
                    l->flags |= RECALC;
                    l->defPosition = defs[0];
                    recalc = 1;
                }
            }
        }
        if (recalc && reload && uncolored) {
            for (region = life->regions; region; region = region->next)
                for (tagNCOLLOAD *l = region->loads; l; l = l->next)
                    l->flags &= ~RECALC;
        }
    }

    int needStores = 0;
    for (region = life->regions; region; region = region->next) {
        for (tagNCOLLOAD *l = region->loads; l; l = l->next) {
            if (!(l->flags & RECALC)) {
                needStores = 1;
                continue;
            }
            region->flags |= 2;
            life->flags |= 2;
            unsigned def = l->defPosition;
            NColAddComponentUses(life, l, def);
            Tuple *t = Tuple::Copy(tls_0.tuples[def], MP_0);
            l->def = t;
            for (Tuple *src = t->src; src; src = src->next)
                if (src->kind == 1 && src->reg)
                    src->reg = 0;
            if (t->dst->kind == 2)
                Tuple::ChangeToReg(t->dst, 0);
        }
    }
    if (needStores)
        NColDetermineStores(life);
}
