// @ 0x100cff20 open 54%
// Whole-program alias analysis: the value ranges of the parameters a tuple compares or passes (wpabu.obj).
#include "tuple.h"

struct tagSYMBOL;
struct tagFUNC;
struct tagSYM { unsigned type; tagSYM *next; unsigned char kind; unsigned char pad_9[3]; tagSYM *base; tagSYM *equivNext; };
struct tagWPARANGEPARAMINFO;
struct WPARANGEDESC;

extern int Ltcg;

tagSYMBOL *__fastcall GetCallFeSym(Tuple *);
int __fastcall WpaEntryMightBeTrackable(tagSYMBOL *);
int __fastcall MscCanReorderParams();
tagWPARANGEPARAMINFO *__fastcall WpaEntryRangeParamInfo(tagSYMBOL *);
int __fastcall WpaGetFormalParamPos(tagFUNC *, tagSYM *);
void __fastcall WpaSetRange(int, tagWPARANGEPARAMINFO *, Tuple *, Tuple *, unsigned char, int);
void __fastcall WpaSetSwitchRange(int, tagWPARANGEPARAMINFO *, Tuple *, int, int, int);
void __fastcall WpaBUCopyRanges(int, tagWPARANGEPARAMINFO *, WPARANGEDESC *);
WPARANGEDESC *__fastcall WpaGetRangeParameterInfo(void *, int);
Tuple *__fastcall TupFindUseSym(Tuple *, tagSYM *, Tuple **);
Tuple *__fastcall TupFindDefSym(Tuple *, tagSYM *, Tuple **);
Tuple *__fastcall TupMakeIntConst(unsigned long, __int64);
int __fastcall WpaRangeCanSkipConvert(Tuple *);
extern unsigned char TupCCInverse[];

// Follow the copies from a leaf back to the value it really names.
#define WPA_SKIP_COPIES(t, l) \
    do { \
        while ((l)->opcode == 0x13b || (l)->opcode == 0x288) \
            (l) = (l)->src; \
    } while (0)

void __fastcall WpaBUProcessRanges(tagFUNC *f, Tuple *t, tagWPARANGEPARAMINFO *info)
{
    Tuple *var;
    Tuple *cnst;
    Tuple *use;
    Tuple *tmp;

    switch (t->opcode) {
    case 0x53d:
    case 0x552: {
        unsigned char swapped = 0;
        Tuple *br;
        unsigned char cc;

        cnst = t->src;
        if (cnst->kind == 7) {
            var = cnst->next;
            swapped = 1;
        } else {
            var = cnst;
            cnst = var->next;
            if (cnst->kind != 7)
                return;
        }
        WPA_SKIP_COPIES(t, var);
        if (var->kind != 2 && var->kind != 1)
            return;
        {
            tagSYM *s = var->sym;
            tagSYM *b = s->base;
            if (!b || s->kind != 4 || b->equivNext || (s->type & 8) || (b->type & 0x2000))
                return;
            br = TupFindUseSym(t, t->dst->sym, &use);
            if (!br)
                return;
            if (br->kind == 0x1f)
                cc = br->condition;
            else if (br->kind == 0x11)
                cc = br->type.bits & 0xf;
            else
                return;
            if (cc != 2 && cc != 3 && swapped)
                cc = TupCCInverse[cc];
            WpaSetRange(WpaGetFormalParamPos(f, s), info, var, cnst, cc, 0);
        }
        return;
    }
    case 0x550: {
        Tuple *def = TupFindDefSym(t, t->src->sym, &tmp);
        Tuple *c;
        tagSYM *s;
        tagSYM *b;

        if (!def)
            return;
        if (!(def->opcode == 0x13b || def->opcode == 0x291 || def->opcode == 0x4f5 || def->opcode == 0x294))
            return;
        if (def->opcode == 0x291 && !WpaRangeCanSkipConvert(def))
            return;
        var = def->src;
        if (!var || (var->kind != 2 && var->kind != 1))
            return;
        s = var->sym;
        b = s->base;
        if (!b || s->kind != 4 || b->equivNext || (s->type & 8))
            return;
        for (c = (Tuple *)t->reg; c; c = c->next) {
            int lo = c->field_28, hi = c->field_2c;
            if (lo == hi) {
                Tuple *k = TupMakeIntConst(0x1004, (__int64)lo);
                WpaSetRange(WpaGetFormalParamPos(f, s), info, var, k, 2, 1);
            } else {
                WpaSetSwitchRange(WpaGetFormalParamPos(f, s), info, var, lo, hi, 1);
            }
        }
        return;
    }
    case 0x545: {
        Tuple *first = t->src;
        tagSYMBOL *callee = GetCallFeSym(t);
        void *cg;
        Tuple *a;
        int pos = 0;

        if (!callee || !Ltcg || !WpaEntryMightBeTrackable(callee) || !MscCanReorderParams())
            return;
        cg = (void *)WpaEntryRangeParamInfo(callee);
        if (!cg)
            return;
        for (a = first; a; a = a->next) {
            Tuple *leaf;
            if (a != first)
                pos++;
            WPA_SKIP_COPIES(t, a);
            leaf = a;
            if (leaf->kind == 2 || leaf->kind == 1) {
                tagSYM *s = leaf->sym;
                tagSYM *b = s->base;
                if (b && s->kind == 4 && !b->equivNext && !(s->type & 8)) {
                    if (s->type != leaf->type.bits)
                        return;
                    WpaBUCopyRanges(WpaGetFormalParamPos(f, s), info, WpaGetRangeParameterInfo(cg, pos));
                }
            }
        }
        return;
    }
    }
}

