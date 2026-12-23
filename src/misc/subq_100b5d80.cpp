// Save and restore locations of callee-saved registers around blocks (shrink-wrapping).
#include "flowblocks.h"

struct tagSHRINKLOC;
struct tagBV;

struct BlockExtra {
    char pad_0[0x24];
    unsigned spIn;                  // 0x24: the registers a block needs on entry
    char pad_28[0xb8 - 0x28];
    int number;                     // 0xb8
};

extern const unsigned long RegAttrib[];
extern __declspec(thread) unsigned char *tls_113f4;

void __fastcall MscAddSWLocToList(tagSHRINKLOC **slot, tagBLOCK *block, tagARC *edge,
                                  int reg, tagBV *exitBv, int flag);
int  __fastcall MscSWRestoreAtEndOfBlock(tagBLOCK *b, int reg);
int  __fastcall FbvTestBit(tagBV *bv, unsigned bit);

static __forceinline unsigned RegBit(int reg)
{
    int off = *(int *)((char *)tls_113f4 + reg * 0x64 + 0x2c);
    return 1u << (off + (reg <= 0x10 ? 0 : 0x10));
}

// @ 0x100b5d80 open 65% layout: profile-split original; the 2012 register loop (1..0x9e, RegAttrib & 3 == 1, bit from tls_113f4 table) and the MscAddSWLocToList call shape are reconstructed from the disassembly, frame and block order differ
void __fastcall MscSWSaveRestoreLoc(tagFUNC *f, tagSHRINKLOC **saves, tagSHRINKLOC **restores,
                                    tagBV *exitBv)
{
    tagBLOCK *b;
    for (b = f->graph->first; b != 0; b = b->next) {
        tagARC *e;
        unsigned orPreds = 0, andPreds = 0;
        int reg;

        if (b->incoming != 0) {
            andPreds = 0xffffffff;
            for (e = b->incoming; e != 0; e = e->nextIn) {
                unsigned m = ((BlockExtra *)e->source)->spIn;
                orPreds |= m;
                andPreds &= m;
            }
        }
        for (reg = 1; reg < 0x9f; reg++) {
            unsigned bit = RegBit(reg);
            if ((RegAttrib[reg] & 3) == 1 && (((BlockExtra *)b)->spIn & bit) != 0 &&
                (andPreds & bit) == 0) {
                if ((orPreds & bit) == 0) {
                    MscAddSWLocToList(&saves[reg], b, 0, reg, 0, 0);
                } else {
                    for (e = b->incoming; e != 0; e = e->nextIn) {
                        tagBLOCK *p = (tagBLOCK *)e->source;
                        if ((((BlockExtra *)p)->spIn & bit) != 0)
                            continue;
                        if (p->outgoing == 0 || p->outgoing->nextOut != 0)
                            MscAddSWLocToList(&saves[reg], ((BlockExtra *)p)->number == ((BlockExtra *)b)->number - 1 ? p : 0, e, reg, 0, 0);
                        else
                            MscAddSWLocToList(&saves[reg], p, 0, reg, 0, 0);
                    }
                }
            }
        }

        orPreds = 0;
        andPreds = 0;
        e = b->outgoing;
        if (e == 0 && exitBv != 0 && FbvTestBit(exitBv, ((BlockExtra *)b)->number))
            continue;
        if (e != 0) {
            andPreds = 0xffffffff;
            for (; e != 0; e = e->nextOut) {
                unsigned m = ((BlockExtra *)e->destination)->spIn;
                orPreds |= m;
                andPreds &= m;
            }
        }
        for (reg = 1; reg < 0x9f; reg++) {
            unsigned bit = RegBit(reg);
            if ((RegAttrib[reg] & 3) == 1 && (((BlockExtra *)b)->spIn & bit) != 0 &&
                (andPreds & bit) == 0) {
                if ((orPreds & bit) == 0) {
                    if (b->outgoing == 0 && b != f->graph->last)
                        continue;
                    if (MscSWRestoreAtEndOfBlock(b, reg) != 0) {
                        MscAddSWLocToList(&restores[reg], b, 0, reg, exitBv, 0);
                        continue;
                    }
                }
                for (e = b->outgoing; e != 0; e = e->nextOut) {
                    tagBLOCK *s = (tagBLOCK *)e->destination;
                    tagARC *pe;
                    if ((((BlockExtra *)s)->spIn & bit) != 0 ||
                        (s->outgoing == 0 && s != f->graph->last))
                        continue;
                    pe = s->incoming;
                    if (pe != 0 && pe->nextIn == 0 && MscSWRestoreAtEndOfBlock(s, reg) != 0)
                        MscAddSWLocToList(&restores[reg], (tagBLOCK *)e->destination, 0, reg, exitBv, 0);
                    else if (((BlockExtra *)e->source)->number == ((BlockExtra *)e->destination)->number - 1)
                        MscAddSWLocToList(&restores[reg], (tagBLOCK *)e->source, e, reg, exitBv, 0);
                    else
                        MscAddSWLocToList(&restores[reg], 0, e, reg, exitBv, 0);
                }
            }
        }
    }
}
