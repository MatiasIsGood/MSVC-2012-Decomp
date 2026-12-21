// build: /GS
// Reload a lifetime at a transfer point. When every reaching definition
// can be recomputed, keep a copy of the defining instruction on the load.
#include <malloc.h>

struct tagBV;
struct tagSYM {
    unsigned type;
};
enum tagMEMPOOL { MP_DEFAULT = 0 };

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[0xa];
    Tuple *prev;
    char field_1c[0x18];
    Tuple *dst;

    static Tuple *FindSrcSym(Tuple *, tagSYM *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *ChangeToReg(Tuple *, tagSYM *);
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    unsigned field_4;
    unsigned start, end;
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    int field_4;
    Tuple *def;
    unsigned field_c, block, position, defPosition, flags;
};
struct tagNCOLREGION {
    char field_0[0x20];
    tagNCOLLOAD *loads;
    char field_24[0x14];
    unsigned flags;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    char field_8[8];
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs;
    char field_18[8];
    tagBV *reaching;
    char field_24[0x28];
    unsigned flags;
};

struct LoadState {
    char field_0[0xf650];
    unsigned *blocks;
    Tuple **tuples;
};
extern __declspec(thread) LoadState tls_0;

unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void NColAddLoad(tagNCOLREGION *, unsigned, unsigned, unsigned, unsigned);
int NColCanRecalc(tagNCOLLIFETIME *, unsigned);
int NColLoadCanBeRecalcd(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
int NColPhysregLoadInterf(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
int NColCheckForUncolored(unsigned, int);
unsigned NColUniqueReachingDef(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned *);
void NColAddComponentUses(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
int NColPointReachesPoint(unsigned, unsigned);
int NColDefReachesPoint(tagNCOLLIFETIME *, unsigned, unsigned, unsigned, unsigned);
void NColSetKillPoints(tagNCOLLIFETIME *, unsigned, unsigned);

// @ 0x100c9bc0 open 96% frame: the 36-byte frame is four bytes shorter, and both cold paths remain inline
void NColExtraLoad(tagNCOLLIFETIME *life, tagNCOLREGION *region, unsigned point,
                   unsigned block, tagNCOLLIFETIME *srcLife)
{
    int haveKills = 0;
    unsigned flags = 0;
    Tuple *t = tls_0.tuples[point];
    if (t->kind == 0x1a) {
        while (!(t->flags & 1)) {
            if (t->kind == 0x19) {
                flags = 8;
                break;
            }
            t = t->prev;
            --point;
        }
    } else if (!(t->flags & 1)) {
        // The forward walk starts at this tuple, even when it is the block marker.
        while (!(t->flags & 1)) {
            if (t->kind == 0x19) {
                flags = 2;
                break;
            }
            t = t->next;
            ++point;
        }
    }
    NColAddLoad(region, point, 0, block, flags);
    tagNCOLLOAD *load = region->loads;
    if (!(life->flags & 8)) {
        unsigned type = (life->sym->type >> 12) & 31;
        int check = ((1u << type) & 0x1e) || type == 6 || type == 7;
        unsigned count = 0;
        for (tagNCOLTUPNUMLIST *d = life->defs; d; d = d->next)
            ++count;

        // Leave the recomputation path as soon as a definition is unsuitable.
        do {
            unsigned def;
            Tuple *instr;
            if (count == 1) {
                if (!NColCanRecalc(life, 0))
                    break;
                def = life->defs->position;
                instr = tls_0.tuples[def];
                if (Tuple::FindSrcSym(instr, srcLife->sym) ||
                    !NColLoadCanBeRecalcd(life, load, def) ||
                    NColPhysregLoadInterf(srcLife, load, def) ||
                    NColCheckForUncolored(def, check))
                    break;
            } else {
                // Equivalent definitions can give several positions plus a zero terminator.
                unsigned *defs = (unsigned *)_alloca((count + 1) * sizeof(unsigned));
                NColUniqueReachingDef(life, load, defs);
                def = defs[0];
                if (!def)
                    break;
                instr = tls_0.tuples[def];
                if (Tuple::FindSrcSym(instr, srcLife->sym) || !NColCanRecalc(life, def) ||
                    NColPhysregLoadInterf(srcLife, load, def) || NColCheckForUncolored(def, check))
                    break;
                bool canRecalc = true;
                for (unsigned i = 0; i < count && defs[i]; ++i)
                    if (!NColLoadCanBeRecalcd(life, load, defs[i])) {
                        canRecalc = false;
                        break;
                    }
                if (!canRecalc)
                    break;
            }

            load->flags |= 4;
            load->defPosition = def;
            region->flags |= 2;
            life->flags |= 2;
            NColAddComponentUses(life, load, def);
            load->def = Tuple::Copy(instr, MP_DEFAULT);
            if (load->def->dst->kind == 2)
                Tuple::ChangeToReg(load->def->dst, 0);
            return;
        } while (false);
    }

    tagBV *reaching = life->reaching;
    if (load->flags & 2)
        --point;
    unsigned first, last;
    for (tagNCOLTUPNUMLIST *d = life->defs; d; d = d->next) {
        unsigned def = d->position;
        if (SbvTestBit(reaching, def) || !NColPointReachesPoint(def, point))
            continue;
        if (!haveKills) {
            tagNCOLTUPRGN *range = life->ranges;
            first = tls_0.blocks[range->start];
            while (range->next)
                range = range->next;
            last = tls_0.blocks[range->end];
            NColSetKillPoints(life, first, last);
            haveKills = 1;
        }
        if (NColDefReachesPoint(life, def, point, first, last))
            SbvSetBit(reaching, def);
    }
}
