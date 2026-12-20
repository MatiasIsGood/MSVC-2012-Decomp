// Dependence graph: adding and checking references from sets of symbols.
#include "dag.h"

struct tagBV;
struct tagSYM {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
};

class Tuple {
public:
    int field_0;
    int field_4;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int field_10;
    int field_14;
    void *field_18;
    void *field_1c;
    void *field_20;
    Tuple *field_24;
    int field_28;
    int field_2c;
    Tuple *field_30;
    Tuple *field_34;
    int field_38;
    int field_3c;
};

struct tagSYMLIST {
    tagSYM *sym;                // 0
    tagSYMLIST *next;           // 4
    int field_8;                // 8
    int field_c;
};

unsigned long SbvNext(tagBV *bv);
void DagAddSymRef(tagSYM *sym, tagDAGNODE *node);
void DagChkSymRefs(tagSYM *sym, tagDAGNODE *node, unsigned int mode, Tuple *tuple);
void DagChkSymDefs(tagSYM *sym, tagDAGNODE *node, unsigned int mode, Tuple *tuple);

extern __declspec(thread) unsigned char *tls_113f4;

// Add a dependence on every symbol in a bit vector.
// @ 0x101bdb70 forced frame align pad; shrinkwrap off
void DagAddRegsetRef(tagBV *bv, tagDAGNODE *node)
{
    tagBV *b = bv;
    unsigned index = SbvNext(b);
    if (index == (unsigned)-1)
        return;
    do {
        tagSYM *sym = (tagSYM *)(tls_113f4 + index * 0x64);
        DagAddSymRef(sym, node);
    } while ((index = SbvNext(0)) != (unsigned)-1);
}

// Check references of every symbol in a bit vector.
// @ 0x101bdc80 open
// other: the original passes a TLS-derived value as the fourth call argument,
// needs no frame pointer and saves ecx, esi and edi in its prologue.
void DagChkRegsetRefs(tagBV *bv, tagDAGNODE *node, unsigned int mode, Tuple *tuple)
{
    unsigned int index = SbvNext(bv);
    if (index == -1)
        return;
    do {
        tagSYM *sym = (tagSYM *)(tls_113f4 + index * 0x64);
        DagChkSymRefs(sym, node, 2, tuple);
    } while ((index = SbvNext(0)) != -1);
}

// Check definitions of every symbol in a bit vector.
// @ 0x101bdc30 open
// other: the original saves ecx and esi as well as edi around the calls.
void DagChkRegsetDefs(tagBV *bv, tagDAGNODE *node, unsigned int mode, Tuple *tuple)
{
    unsigned int index;
    while ((index = SbvNext(bv)) != -1) {
        tagSYM *sym = (tagSYM *)(tls_113f4 + index * 0x64);
        DagChkSymDefs(sym, node, mode, tuple);
        SbvNext((tagBV *)0);
    }
}

// Placeholder for the three aliases at this address.
// @ 0x101bdcd0 exact
int DagGetNoFuncUnit(Tuple *)
{
    return 0;
}

extern __declspec(thread) unsigned char *tls_da68;

typedef int (*InterfFn)(Tuple *, Tuple *);
int ItfInterfVolatileFilter(Tuple *a, void *b, Tuple *c, Tuple *d, InterfFn e);
void DagMakeOrUpdateDep(tagDAGNODE *node, tagDAGNODE *on, int mode);
int ItfPartialInterf(Tuple *, Tuple *);

// Check interferences from memory references.
// @ 0x101bdbc0 open
// other: prologue saves ecx and reads TLS after the pushes; register allocation differs.
void DagChkMemrefRefs(Tuple *tuple, tagDAGNODE *node, unsigned mode, Tuple *extra)
{
    tagSYMLIST **entry = (tagSYMLIST **)tls_da68;
    while (entry) {
        if (*(int *)((char *)tuple + 0x1c) & 0x2000) {
            Tuple *t = (Tuple *)entry[0];
            if (t->kind == 6 && t->field_28 == 3) {
                void *p = *(void **)((char *)entry[1] + 0x1c);
                if (ItfInterfVolatileFilter(t, p, tuple, extra, ItfPartialInterf))
                    DagMakeOrUpdateDep((tagDAGNODE *)entry[1], node, 0x40);
            }
        }
        entry = (tagSYMLIST **)entry[2];
    }
}
