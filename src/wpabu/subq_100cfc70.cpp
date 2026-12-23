// @ 0x100cfc70 open 78%
// Whole-program alias analysis: collect the globals one tuple may modify or reference into the mod/ref sets (wpabu.obj).
#include "tuple.h"

struct tagSYMBOL {
    unsigned char field_0[0x20];
    unsigned long flags;            // 0x20
    unsigned char field_24[4];
    unsigned key;                   // 0x28
    unsigned char field_2c[0x34 - 0x2c];
    unsigned char kind;             // 0x34
    unsigned char field_35[2];
    unsigned char field_37[4];
    unsigned long field_3b;         // 0x3b
};

struct WPASYM {
    unsigned char field_0[4];
    tagSYMBOL *base;                // 0x04
};

struct tagSYM {
    unsigned char field_0[0xc];
    WPASYM *field_c;                // 0x0c
};

struct tagBV;

struct CGNode {
    tagBV *refSet;                  // 0x00
    tagBV *modSet;                  // 0x04
};

struct tagCALLGRAPH {
    unsigned char field_0[0x96];
    CGNode *field_96;               // 0x96
    unsigned char field_9a[0xb2 - 0x9a];
    unsigned char flags_b2;         // 0xb2
};

struct SYMLIST {
    SYMLIST *next;                  // 0x00
    tagSYMBOL *sym;                 // 0x04
};

extern tagBV *WpaDynInitializerSideEffect;
extern tagBV *WpaInitializedTrackableGlobals;
extern SYMLIST *WpaEntryPointsBeingAddrTaken;
extern tagBV *WpaModConservativeSummarySideEffect;
extern tagBV *WpaRefConservativeSummarySideEffect;

tagSYMBOL *__fastcall GetCallFeSym(Tuple *);
tagCALLGRAPH *__fastcall WpaChkCallCG(Tuple *);
void __fastcall SbvOr(tagBV *, tagBV *);
int __fastcall WpaSymIsSafe(tagSYM *);
int __fastcall WpaSymIsGlobal(tagSYM *);
void __fastcall SbvSetBit(tagBV *, unsigned long);
int __fastcall is_entrypoint_helper(tagSYMBOL *, int);
int __fastcall WpaSymCanBeGlobConst(tagSYM *);
void __fastcall WpaSetSymIsNotGlobConst(tagSYM *);
void __fastcall WpaSbvOrDestructive(tagBV **, tagBV *);
void *__fastcall getmem(int, int);
Tuple *__fastcall EhFuncletTuples(Tuple *);

// The base SSR of a leaf symbol, and whether whole-program tracking cares about it.
static __forceinline tagSYMBOL *BaseOf(tagSYM *s)
{
    return s->field_c->base;
}

static __forceinline int WpaTrackedGlobal(tagSYMBOL *s)
{
    if (!s || s->kind != 1)
        return 0;
    if ((s->field_3b & 0x1e0) == 0x40)
        return 0;
    if (s->flags & 0x2000)
        return 0;
    if (s->field_35[1] & 0x20)
        return 0;
    return 1;
}

void __fastcall WpaBUCollectTupUnaliasedGlobals(tagSYMBOL *f, Tuple *t, tagBV *mod, tagBV *ref, int *unknown)
{
    int pass;
    Tuple *l;

    switch (t->opcode) {
    case 0x545: {                   // call
        tagCALLGRAPH *cg;
        tagBV *cmod;
        tagBV *cref;
        tagSYM *ts;
        if (GetCallFeSym(t) == f)
            return;
        cg = WpaChkCallCG(t);
        if (!cg || (cg->flags_b2 & 4))
            *unknown = 1;
        cg = WpaChkCallCG(t);
        cmod = cg ? cg->field_96->modSet : 0;
        cg = WpaChkCallCG(t);
        cref = cg ? cg->field_96->refSet : 0;
        if (!cmod || !cref)
            *unknown = 1;
        else {
            SbvOr(mod, cmod);
            SbvOr(ref, cref);
        }
        if (f->flags & 0x400000)
            WpaSbvOrDestructive(&WpaDynInitializerSideEffect, mod);
        ts = t->src->sym;
        if (t->src->kind == 2 && WpaSymIsSafe(ts) && WpaSymIsGlobal(ts) && ref)
            SbvSetBit(ref, BaseOf(ts)->key);
        return;
    }
    case 0x555:                     // inline asm: anything goes
        *unknown = 1;
        return;
    case 0x579:                     // push state: walk the funclet body
        for (l = EhFuncletTuples(t); l; l = l->next)
            if (l->flags & 1)
                WpaBUCollectTupUnaliasedGlobals(f, l, mod, ref, unknown);
        return;
    }
    // pass 0: the instruction's results (dst) are written; pass 1: its operands (src) are read.
    for (pass = 0; pass < 2; pass++) {
        for (l = pass == 0 ? t->dst : t->src; l; l = l->next) {
            switch (l->kind) {
            case 2: {               // a symbol leaf
                tagSYM *ts = l->sym;
                tagSYMBOL *s = BaseOf(ts);
                if (s && WpaTrackedGlobal(s)) {
                    unsigned key = BaseOf(ts)->key;
                    tagBV *which = pass == 0 ? mod : ref;
                    if (which)
                        SbvSetBit(which, key);
                    if (pass == 0) {
                        if (WpaSymCanBeGlobConst(ts) &&
                            (WpaInitializedTrackableGlobals || !WpaInitializedTrackableGlobals))
                            SbvSetBit(WpaInitializedTrackableGlobals, key);
                        if (f->flags & 0x400000)
                            SbvSetBit(WpaDynInitializerSideEffect, key);
                    }
                }
                break;
            }
            case 3: {               // an indirect symbol leaf
                tagSYM *ts = l->sym;
                tagSYMBOL *s = BaseOf(ts);
                if (s && WpaTrackedGlobal(s)) {
                    unsigned key = BaseOf(ts)->key;
                    if (mod)
                        SbvSetBit(mod, key);
                    if (ref)
                        SbvSetBit(ref, key);
                    if (WpaModConservativeSummarySideEffect)
                        SbvSetBit(WpaModConservativeSummarySideEffect, key);
                    if (WpaRefConservativeSummarySideEffect)
                        SbvSetBit(WpaRefConservativeSummarySideEffect, key);
                    if (pass == 0) {
                        if (WpaSymCanBeGlobConst(ts))
                            SbvSetBit(WpaInitializedTrackableGlobals, key);
                        if (f->flags & 0x400000)
                            SbvSetBit(WpaDynInitializerSideEffect, key);
                    }
                }
                if (is_entrypoint_helper(s, 1)) {
                    SYMLIST *n = (SYMLIST *)getmem(0x12, 8);
                    n->next = WpaEntryPointsBeingAddrTaken;
                    n->sym = s;
                    WpaEntryPointsBeingAddrTaken = n;
                }
                break;
            }
            case 4: {               // a code address leaf
                tagSYMBOL *s = l->sym->field_c->base;
                if (is_entrypoint_helper(s, 1)) {
                    SYMLIST *n = (SYMLIST *)getmem(0x12, 8);
                    n->next = WpaEntryPointsBeingAddrTaken;
                    n->sym = s;
                    WpaEntryPointsBeingAddrTaken = n;
                }
                break;
            }
            }
        }
    }
    return;
}

