// Setting up the PAS record of an asynchronous EH scope (interf.obj).
#include "internal.h"

struct tagPAS;
struct SCOPESTART;

tagPAS *AddToPas(tagPAS *pas, tagSYM *sym, int flag);
char *getmem(unsigned pool, unsigned size);
void BuildTupleListPointsAtSets(Tuple *first, Tuple *second, tagBV *bv, int a, int b, tagASMINFO *info, bool flag);

// The record BuildTupleListPointsAtSets fills in and this function hangs on the asynchronous-EH list.
struct tagASMINFO {
    tagASMINFO *field_0;        // the record that was on the list before this one
    int field_4;
    tagPAS *field_8;            // the PAS set for the scope's tuples
    int field_c;
    int field_10;
    unsigned field_14;          // the PAS number taken from the counter tls_ec48
    int field_18;               // the SCOPESTACK field this record belongs to
    int field_1c;
};

struct _eh_info {
    unsigned char field_0[0x34];
    void *field_34;             // the scope descriptor; nonzero while an asynchronous EH scope is open
};

struct EHSCOPEDESC {            // what _eh_info::field_34 points at
    unsigned char field_0[8];
    SCOPESTART **field_8;       // the cell that holds the record with the scope's first tuple
};

struct SCOPESTART {             // what *EHSCOPEDESC::field_8 points at
    unsigned char field_0[0x1c];
    Tuple *field_1c;            // the first tuple of the asynchronous scope
};

struct SCOPESTACK {
    unsigned field_0;           // the PAS number the scope's tuples are known not to touch
    int field_4;                // recorded in the asynchronous-EH record
};

// The per-thread EH state that the PAS is registered under, and the asynchronous-EH records.
struct CUREH {
    unsigned char field_0[0xc];
    tagSYM *field_c;            // the symbol the PAS is registered under
};
struct EhTls {
    char pad_0[0xec48];
    unsigned ec48;              // 0xec48: the next free PAS number
    char pad_ec4c[0xecf4 - 0xec4c];
    tagASMINFO *ecf4;           // 0xecf4: the asynchronous-EH record list
    char pad_ecf8[0x1168c - 0xecf8];
    CUREH *cureh;               // 0x1168c: current EH state
};
extern __declspec(thread) EhTls tls_0;

// @ 0x101ccf10 forced frame align pad
void __fastcall SetAsynchronousEhPas(Tuple *t, tagBV *bv, _eh_info *peh, SCOPESTACK ss)
{
    unsigned pas = ss.field_0;
    Tuple::AppendSrcSymSet(t, pas);
    Tuple::AppendDstSymSet(t, pas);
    if (peh && peh->field_34) {
        tagASMINFO *node = (tagASMINFO *)getmem(8, 0x20);
        BuildTupleListPointsAtSets((*((EHSCOPEDESC *)peh->field_34)->field_8)->field_1c,
                                   0, bv, 0, 1, node, true);
        if (tls_0.cureh)
            node->field_8 = AddToPas(node->field_8, tls_0.cureh->field_c, 0);
        Tuple::AppendSrcSymSet(t, tls_0.ec48);
        node->field_14 = tls_0.ec48;
        ++tls_0.ec48;
        node->field_18 = ss.field_4;
        node->field_0 = tls_0.ecf4;
        tls_0.ecf4 = node;
    }
}
