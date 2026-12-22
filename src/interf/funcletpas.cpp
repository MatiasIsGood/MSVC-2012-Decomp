// Interface sets attached to the tuples of an exception funclet (interf.obj).
#include "internal.h"
#include "accessors.h"

CHECKED_READ(field_3c)
CHECKED_READ(pas)

struct tagPAS;

// The per-scope record built here (also used by SetAsynchronousEhPas).
struct FuncletAsmInfo {
    FuncletAsmInfo *field_0;      // previous record on the async-EH list
    int field_4;
    tagPAS *field_8;              // the PAS of the funclet's tuples
    int field_c;
    int field_10;
    unsigned field_14;            // PAS number taken from tls_ec48
    int field_18;                 // SCOPESTACK field recorded with the record
    int field_1c;
};

struct SCOPESTACK {
    unsigned field_0;
    int field_4;
};

struct FuncletEhState {
    unsigned char field_0[0xc];
    tagSYM *field_c;
};

// The scope record reached through the funclet's tuple.
struct FuncletScope {
    int field_0;                  // +0
    int field_4;                  // +4
    tagSYM *symbol;               // +8
    char pad_c[0x2c];             // +0xc
    struct SrcLink *srcs;         // +0x38
    tagPAS *pas;                  // +0x3c
    unsigned nextPas;             // +0x40
};

struct SrcLink {
    SrcLink *next;
    Tuple *tuple;                 // +4
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) FuncletEhState *tls_1168c;
extern __declspec(thread) unsigned tls_ec48;
extern __declspec(thread) FuncletAsmInfo *tls_ecf4;

char *__fastcall getmem(unsigned pool, unsigned size);
Tuple *__fastcall EhFuncletTuples(Tuple *t);
void __fastcall BuildTupleListPointsAtSets(Tuple *first, Tuple *second, tagBV *bv,
                                           int a, int b, FuncletAsmInfo *info, bool flag);
tagPAS *__fastcall AddPasToPas(tagPAS *dst, tagPAS *src, int flag);
tagPAS *__fastcall AddToPas(tagPAS *pas, tagSYM *sym, int flag);

// The funclet's symbol set is merged with the one stored on its scope, then the resulting PAS number is handed to
// every tuple in the funclet's src chain.  The original's rare blocks (an EH scope still open, or a scope with no
// symbol set) live in the cold area; their placement there is decided by the profile, not by the source.
// @ 0x10191810 open 67% layout: the EH-scope and alternative-scope branches are cold blocks in the original
void __fastcall ItfProcessFunclet(Tuple *t, tagBV *bv, SCOPESTACK *scopes, unsigned index)
{
    FuncletScope *scope = (FuncletScope *)((char *)Read_field_3c(t) + 4);
    FuncletAsmInfo *node = 0;

    if (!Read_pas(scope)) {
        node = (FuncletAsmInfo *)getmem(8, 0x20);
        BuildTupleListPointsAtSets(EhFuncletTuples(t), 0, bv, 0, 1, node, true);

        tagSYM *s = scope->symbol;
        if (s && Read_field_3c(s))
            node->field_8 = AddPasToPas(node->field_8, (tagPAS *)Read_field_3c(s), 0);

        FuncletEhState *eh = tls_1168c;
        if (eh)
            node->field_8 = AddToPas(node->field_8, eh->field_c, 0);

        scope->pas = node->field_8;
        scope->nextPas = tls_ec48;
        node->field_14 = tls_ec48;
        ++tls_ec48;
        node->field_18 = scopes[index].field_4;
        node->field_0 = tls_ecf4;
        tls_ecf4 = node;
    } else {
        // The scope already has a PAS: reuse it and walk the stored symbol chain.
        tagBV *chain = bv;
        while (chain) {
            if (((unsigned char *)chain)[0x10] == 4)
                break;
            if (((tagPAS **)((char *)chain + 0x3c))[0])
                break;
            chain = *(tagBV **)((char *)chain + 8);
        }
        if (chain && !*((tagPAS **)((char *)chain + 0x3c))) {
            node = (FuncletAsmInfo *)getmem(8, 0x20);
            tagPAS *result = 0;
            FuncletEhState *eh = tls_1168c;
            if (eh)
                result = AddToPas(result, eh->field_c, 0);
            node->field_8 = result;
            scope->pas = result;
            scope->nextPas = tls_ec48;
            node->field_14 = tls_ec48;
            ++tls_ec48;
            node->field_18 = scopes[index].field_4;
            node->field_0 = tls_ecf4;
            tls_ecf4 = node;
        }
    }

    for (SrcLink *link = scope->srcs; link; link = link->next)
        Tuple::AppendSrcSymSet(link->tuple, scope->nextPas);
}
