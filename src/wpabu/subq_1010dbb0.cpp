// @ 0x1010dbb0 open 84% regalloc: the original keeps `mode` in its home slot (profile weights) while c2 promotes it to ebx here, which cascades into lflags/`checked` spills and flipped branches; the original also LTCG-partial-inlines the no-restrict setters and has an 8-aligned frame (`and esp,-8`).
// Whole-program alias analysis: mark the symbols an instruction uses as not restrict.
// build: /O2
#include "tuple.h"

enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };

struct tagFUNC;

struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;         // 0x34
};

struct tagSYM {
    int type;                   // 0x00
    tagSYMBOL *symbol;          // 0x04
    unsigned char kind;         // 0x08
    unsigned char pad_9[3];
    tagSYM *root;               // 0x0c
};

int WpaSymCanBeRestrict(tagSYM *);
int WpaTupCanConsiderRestrictSym(Tuple *);
int WpaIsRestrictByDesignParam(tagFUNC *, tagSYM *);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *, unsigned);
int WpaSymIsRestrict(tagSYM *, int);
int WpaSymIsGlobal(tagSYM *);
void WpaSetSymNoRestrict(tagSYM *, WPA_PHASE);
void WpaBottomUpSetSymNoRestrict(tagSYM *, Tuple *, WPA_PHASE);
int WpaBUOpargIsRestrict(Tuple *, int, WPA_PHASE);
int WpaBUTupUsedInRestrictSafeContextOnly(Tuple *, int, int, WPA_PHASE);
Tuple *WpaBUFindDef(Tuple *, Tuple *);
Tuple *EhFuncletTuples(Tuple *);
void WpaBUSetNotRestrictAddrExprChain(Tuple *, Tuple *, WPA_PHASE);

extern int NoCodeGenPass;
extern __declspec(thread) unsigned char tls_115a8;

void __fastcall WpaBUProcessUses(tagFUNC *f, Tuple *t, WPA_PHASE mode, int inPushState)
{
    Tuple *l;

    // The base of a volatile memory reference may not be restrict either: walk
    // the source operands, then the destination operands.
    for (l = t->src; l; l = l->next)
        if (l->kind == 6 && (l->operandFlags & 0x100))
            WpaBUSetNotRestrictAddrExprChain(t, l->src, mode);
    for (l = t->dst; l; l = l->next)
        if (l->kind == 6 && (l->operandFlags & 0x100))
            WpaBUSetNotRestrictAddrExprChain(t, l->src, mode);

    if (inPushState != 0) {
        for (l = t->src; l; l = l->next)
            if (WpaTupCanConsiderRestrictSym(l))
                WpaBottomUpSetSymNoRestrict(l->sym, t, mode);
        return;
    }
    switch (t->opcode) {
    case 0x579: {   // push state: recurse into the funclet body
        for (l = EhFuncletTuples(t); l; l = l->next) {
            if (l->flags & 1) {
                if (!NoCodeGenPass)
                    tls_115a8 = 1;
                WpaBUProcessUses(f, l, mode, 1);
                if (!NoCodeGenPass)
                    tls_115a8 = 0;
            }
        }
        break;
    }
    case 0x528: {   // return: the returned value is a use
        Tuple *v = t->src;
        if (v) {
            Tuple *d = WpaBUFindDef(t, v);
            if (d)
                v = d;
            if (WpaTupCanConsiderRestrictSym(v) &&
                ((v->operandFlags & 0x100) ||
                 (v->sym->kind != 4 && !WpaIsRestrictByDesignParam(f, v->sym)))) {
                WpaBottomUpSetSymNoRestrict(v->sym, t, mode);
                return;
            }
        }
        break;
    }
    case 0x50d: {   // argument of a call: the callee may keep a pointer
        Tuple *s = t->src;
        if (s->kind == 2 && WpaSymCanBeRestrict(s->sym)) {
            if ((s->operandFlags & 0x100) || !WpaBUOpargIsRestrict(t, 1, mode)) {
                if (mode == WPAP_BOTTOMUP && WpaSymIsGlobal(s->sym))
                    WpaSymIsRestrict(s->sym, 0);
                if (s->sym->root->symbol->kind == 1)
                    SSSetIsWpaNoRestrict(s->sym->root->symbol, 1);
                return;
            }
        }
        break;
    }
    case 0x53d:     // compare
        break;
    default: {
        int checked = 0;
        int safe = 1;
        for (l = t->src; l; l = l->next) {
            unsigned lflags = l->operandFlags;
            if (!(lflags & 0x20000) && l->kind == 2 && WpaSymCanBeRestrict(l->sym)) {
                if (lflags & 0x100) {
                    WpaBottomUpSetSymNoRestrict(l->sym, t, mode);
                } else if (!(lflags & 0x80)) {
                    if (!checked) {
                        safe = WpaBUTupUsedInRestrictSafeContextOnly(t, 1, 0, mode);
                        checked = 1;
                    }
                    if (!safe) {
                        if (mode == WPAP_BOTTOMUP && WpaSymIsGlobal(l->sym))
                            WpaSymIsRestrict(l->sym, 0);
                        WpaSetSymNoRestrict(l->sym, mode);
                    }
                }
            }
        }
        break;
    }
    }
}
