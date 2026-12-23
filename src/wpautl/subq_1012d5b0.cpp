// @ 0x1012d5b0 open 77% regalloc: the original keeps the block in ecx (loop b/t interleaved), the constant 1 in edx and the range/const tables in [ebp-0x20]/[ebp-0xc]; ours keeps the block in edi, uses a 0x30 frame and materialises the kind masks differently (test al,6 vs and eax,0x180 chains). Structure follows the 2005 source with the 2012 helpers (FindUseSym, WpaSetRangeHelper/Desc, WpaGetSSARangeInfo, WpaGenRangeFromAssume, WpaMakeCmpTautology).
// WpaRangeGlobopt: folds compares when their operands' ranges decide them,
// wpautl.obj.
#include "tuple.h"

struct tagBLOCK {
    tagBLOCK *next;                                 // +0
    char pad_4[0x18];
    Tuple *first;                                   // +0x1c
    Tuple *end;                                     // +0x20
    char pad_24[0x94];
    int number;                                     // +0xb8
};
struct tagGRAPH { tagBLOCK *first; };
struct tagFUNC { char pad_0[8]; tagGRAPH *graph; };

struct tagWPACONSTINFO { int kind; };
struct tagWPARANGEDESC { unsigned char flags; };

extern int tls_index;
extern __declspec(thread) int tls_114dc;
extern const unsigned char TupCCReverse[], TupCCInverse[];
extern const unsigned char RegAttrib[];

char *getmem(unsigned, unsigned);
unsigned char WpaSetRangeHelper(Tuple *, Tuple *, Tuple **, Tuple **, unsigned char *, unsigned char *);
tagWPARANGEDESC *WpaSetRangeDesc(tagWPARANGEDESC *, Tuple *, Tuple *, unsigned char, Tuple *, int);
int WpaGetSSARangeInfo(Tuple *, tagWPARANGEDESC *, tagWPACONSTINFO *, tagWPARANGEDESC **);
unsigned char WpaGenRangeFromAssume(Tuple *, tagWPACONSTINFO *, tagWPARANGEDESC **);
void WpaMakeCmpTautology(Tuple *, unsigned char);

void __fastcall WpaRangeGlobopt(tagFUNC *f)
{
    tagWPARANGEDESC **rangeTab;
    tagWPACONSTINFO *constTab;
    tagBLOCK *b;

    rangeTab = (tagWPARANGEDESC **)getmem(0, tls_114dc * 4 + 4);
    constTab = (tagWPACONSTINFO *)getmem(0, (tls_114dc + 1) * 0x10);
    for (b = (tagBLOCK *)f->graph->first; b != 0; b = b->next) {
        Tuple *end = b->end;
        Tuple *t = b->first->next;
        while (t != end) {
            Tuple *next = t->next;
            if ((t->flags & 1) != 0 && t->opcode == 0x53d
                && (b->number > 1 || !WpaGenRangeFromAssume(t, constTab, rangeTab))) {
                Tuple *first = t->src;
                Tuple *c = 0;
                Tuple *var = 0;
                int constFirst = 0;
                Tuple *lo = 0;
                Tuple *hi = 0;
                Tuple *user;
                Tuple *out = 0;
                unsigned char swapped;
                unsigned char cc;
                unsigned char ccw;
                int usefound = 0;

                if (!((1 << first->kind) & 0x180)) {
                    if ((1 << first->next->kind) & 0x180) {
                        var = first;
                        c = first->next;
                        usefound = 1;
                    }
                } else {
                    var = first->next;
                    c = first;
                    constFirst = 1;
                    usefound = 1;
                }
                if (usefound && ((1 << var->kind) & 6) && var->prev != 0
                    && (user = Tuple::FindUseSym(t, (tagSYM *)t->dst->sym, &out)) != 0) {
                    if (user->kind != 0x10 && user->kind != 0x11)
                        usefound = 0;
                    else {
                        if (user->kind == 0x10)
                            cc = ccw = (unsigned char)user->field_2c;
                        else
                            cc = ccw = (unsigned char)(user->condition & 0x1f);
                        if (cc != 1 && cc != 2 && constFirst)
                            cc = TupCCInverse[cc];
                        if (usefound && WpaSetRangeHelper(c, var, &lo, &hi, &ccw, &swapped)) {
                            tagWPARANGEDESC *d = WpaSetRangeDesc(0, lo, hi, ccw, var, 0);
                            if (var->type.bits == var->prev->type.bits
                                && WpaGetSSARangeInfo(var->prev, d, constTab, rangeTab)) {
                                unsigned char fl = d->flags;
                                if (((fl >> 1) ^ fl) & 1) {
                                    unsigned char truth = (fl & 1) ^ swapped;
                                    unsigned char want = cc;
                                    if (truth == 0)
                                        want = TupCCInverse[want];
                                    WpaMakeCmpTautology(t, want);
                                }
                            }
                        }
                    }
                }
            }
            t = next;
        }
    }
}
