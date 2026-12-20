// The interprocedural cross-pointer analysis: mark the gen blocks of a range.
#include "fleet/tuple_s083.h"

struct tagBV;
struct tagFUNC;
struct tagSYMBOL;
struct _WPAANALYSIS;

void __fastcall SbvSetBit(tagBV *, unsigned long);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned);
void __fastcall SbvFree(tagBV *);
_WPAANALYSIS *__fastcall SSGetWpaAnalysis(tagSYMBOL *);
_WPAANALYSIS *__fastcall CreateWpaAnalysis();
_WPAANALYSIS *__fastcall SSSetWpaAnalysis(tagSYMBOL *, _WPAANALYSIS *);

// A node that carries a set of ranges of instructions.
struct GenRange {
    char pad_00[0x0c];          // 0x00
    GenRange *first;            // 0x0c  the first node of the range list
    GenRange *next;             // 0x10  the next node in that list
    char pad_14[0x10];          // 0x14
    int start;                  // 0x24
    int length;                 // 0x28
    char pad_2c[0x0c];          // 0x2c
    unsigned bit;               // 0x38  the bit to set in the bit vector
};

struct _WPAANALYSIS {
    tagBV *gen;                 // 0x00
};

struct IPNode {
    IPNode *field_0;            // 0x00
    IPNode *field_4;            // 0x04
    IPNode *field_8;            // 0x08
    IPNode *field_c;            // 0x0c
    IPNode *field_10;           // 0x10
    char pad_14[0x08];          // 0x14
    Tuple *field_1c;            // 0x1c
    Tuple *field_20;            // 0x20
    int field_24;               // 0x24
    int field_28;               // 0x28
    int field_2c;               // 0x2c
    tagBV *field_30;            // 0x30
    int field_34;               // 0x34
    int field_38;               // 0x38
};

struct IPOuter {
    IPNode *field_0;            // 0x00
    IPNode *field_4;            // 0x04
};

struct tagFUNC {
    void *field_0;              // 0x00
    char pad_04[4];             // 0x04
    void *field_8;              // 0x08
};

namespace InterProceduralCrossPointer {
void __fastcall MarkGenBlock(Tuple *, tagBV *);
void __fastcall CleanMarkedElements(tagFUNC *);
bool __fastcall MarkArguments(tagFUNC *, tagBV *);
void __fastcall MarkBlocks(tagFUNC *, unsigned long);
}

// @ 0x101cd4d0 forced frame align pad
void InterProceduralCrossPointer::MarkGenBlock(Tuple *t, tagBV *bv)
{
    GenRange *g = (GenRange *)t->field_24;
    if (!g || !g->bit)
        return;
    for (GenRange *p = g->first; p; p = p->next) {
        if (g == p || (g->length < p->start + p->length &&
                       p->length < g->start + g->length))
            SbvSetBit(bv, p->bit);
    }
}

// @ 0x101cd090 exact
void InterProceduralCrossPointer::CleanMarkedElements(tagFUNC *func)
{
    Tuple *t = Tuple::FindNext((Tuple *)((IPOuter *)func->field_8)->field_0->field_1c, 0x17);
    if (t) {
        for (IPNode *n = (IPNode *)t->field_2c; n; n = n->field_4) {
            for (IPNode *m = (IPNode *)((IPNode *)n->field_24)->field_c;
                 m; m = m->field_10)
                m->field_38 = 0;
        }
    }
    for (IPNode *n = ((IPOuter *)func->field_8)->field_4; n; n = n->field_4) {
        SbvFree(n->field_30);
        n->field_30 = 0;
    }
}

// @ 0x101cd0f0 open regalloc: the original saves esi in the prologue and keeps the result bool in dh, this build does neither
bool InterProceduralCrossPointer::MarkArguments(tagFUNC *func, tagBV *bv)
{
    bool result = false;
    unsigned index = 1;
    Tuple *t = Tuple::FindNext((Tuple *)((IPOuter *)func->field_8)->field_0->field_1c, 0x17);
    if (!t)
        return false;
    for (IPNode *n = (IPNode *)t->field_2c; n; n = n->field_4, ++index) {
        unsigned bit = ((IPNode *)((IPNode *)n->field_24)->field_c)->field_38;
        if (bit && SbvTestBit(bv, bit)) {
            _WPAANALYSIS *wpa = SSGetWpaAnalysis((tagSYMBOL *)func->field_0);
            if (!wpa) {
                wpa = CreateWpaAnalysis();
                SSSetWpaAnalysis((tagSYMBOL *)func->field_0, wpa);
            }
            SbvSetBit(wpa->gen, index);
            result = true;
        }
    }
    return result;
}

// @ 0x101cd190 open other: the 819-byte walk over tuple kinds and bit vectors is not reconstructed yet
void InterProceduralCrossPointer::MarkBlocks(tagFUNC *, unsigned long)
{
}
