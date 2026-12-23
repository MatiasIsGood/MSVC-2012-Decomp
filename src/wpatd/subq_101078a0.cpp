// build: ltcg /Ob1
// Collects the constant value of each global passed implicitly to a call, in the callee's table;
// later calls clear the entries they disagree with.
#include "tuple.h"
#include "ssa_seh.h"

struct tagSYMBOL;
struct tagSYM;
struct tagCONSTGLOBINFO;
struct tagWPACONSTINFO;

struct tagCALLGRAPHNODE {
    char field_0[0x28];
    void *constParams;
    tagCONSTGLOBINFO *constGlobals;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[6];
    unsigned attributes;
    char field_3f[0x19];
    tagCALLGRAPHNODE *entry;         // 0x58
};
#pragma pack(pop)
struct tagSYM {
    unsigned field_0;
    tagSYMBOL *symbol;
};
struct tagWPACONSTINFO {
    unsigned char kind;
    char field_1[15];
};
struct tagCONSTGLOBINFO {
    tagSYMBOL *symbol;
    int field_4;
    tagWPACONSTINFO info;            // 0x8
};

extern int Ltcg;
extern tagWPACONSTINFO *g_103f985c;
char *getmem(unsigned, unsigned);
tagCONSTGLOBINFO *WpaEntryConstGlobInfo(tagSYMBOL *);
int WpaFindSSAGlobArgInCall(Tuple *, tagSYMBOL *, unsigned *);
int WpaLeafIsSSAGlobArg(Tuple *, unsigned *);
int WpaSSAIsConstValidForGlobProp(unsigned);
int WpaEqualConstInfo(tagWPACONSTINFO *, tagWPACONSTINFO *);

// The real body: what it leaves in ecx and edx decides this caller's registers.
__declspec(noinline) int WpaEntryMightBeTrackable(tagSYMBOL *sym)
{
    if (!sym || sym->kind != 4 || !(sym->attributes & 0x8000))
        return 0;
    return !(sym->flags & 0x2400);
}

// @ 0x101078a0 open 88%
void WpaCollectCallConstGlobInfo(Tuple *call, tagSYMBOL *sym)
{
    unsigned num;
    Tuple *a;
    tagCONSTGLOBINFO *tab;

    if (!sym || !Ltcg || !WpaEntryMightBeTrackable(sym))
        return;
    tagCALLGRAPHNODE *entry = sym->entry;
    int cold = call->region && call->region->kind == 6;
    tab = WpaEntryConstGlobInfo(sym);
    if (tab) {
        unsigned char i = 0;
        while (tab[i].symbol != 0) {
            if (!WpaFindSSAGlobArgInCall(call, tab[i].symbol, &num))
                tab[i].info.kind = 0;
            else if (cold || (tab[i].info.kind != 0 && !WpaEqualConstInfo(&tab[i].info, &g_103f985c[num])))
                tab[i].info.kind = 0;
            i++;
        }
    } else {
        unsigned char count = 0;
        if (!cold) {
            for (a = call->src->next; a != 0; a = a->next)
                if (WpaLeafIsSSAGlobArg(a, &num) && WpaSSAIsConstValidForGlobProp(num))
                    count++;
        }
        tab = (tagCONSTGLOBINFO *)getmem(18, (count + 1) * sizeof(tagCONSTGLOBINFO));
        entry->constGlobals = tab;
        if (count != 0) {
            unsigned char k = 0;
            a = call->src->next;
            if (a != 0) {
                while (k < count) {
                    if (WpaLeafIsSSAGlobArg(a, &num) && WpaSSAIsConstValidForGlobProp(num)) {
                        tab[k].symbol = a->sym->symbol;
                        tab[k].info = g_103f985c[num];
                        k++;
                    }
                    a = a->next;
                    if (a == 0)
                        return;
                }
            }
        }
    }
}
