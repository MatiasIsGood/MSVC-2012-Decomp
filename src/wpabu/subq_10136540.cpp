// @ 0x10136540 open 49%
// WpaBottomUpCore from wpabu.obj: bottom-up whole-program analysis of one function.
// Logic from the 2005 source (c2/wpabu.c), offsets from the 2012 listing.
#include "pool.h"

struct Tuple;
struct tagMODULE;

struct tagSYMBOL {
    char field_0[4];
    void *name;                    // 0x04
    tagMODULE *module;             // 0x08
    char field_c[0x50];
    unsigned flags50;              // 0x5c
    char field_60[0x4e];
    unsigned short field_ae;        // 0xae
};

struct tagMODULE {
    char field_0[0x18];
    unsigned field_18;             // 0x18
    unsigned field_1c;             // 0x1c
    char field_20[0x368];
    unsigned flags388;             // 0x388
    char field_38c[0xb8];
    unsigned flags444;             // 0x444
};

extern int PogoMasterFlag;
extern tagMODULE *Module;
extern const char *Modulename;
extern tagSYMBOL *Entry;

void startproc();
void endproc();
void PogoFunctionInit(tagSYMBOL *);
Tuple *dop2_GetInitialTuples();
void PogoCgPrePass(int);
void CgExamineFunc(Tuple *, void *);
void WpaBottomUpProcessFunc(Tuple *);
extern "C" __declspec(dllimport) void __stdcall PogoDbCloseFunction();

void __fastcall WpaBottomUpCore(tagSYMBOL *a, tagSYMBOL *b)
{
    int pogoEntry = PogoMasterFlag != 0
        && (((~(*(unsigned *)((char *)Entry + 0xb0)) >> 11)) & 1);   // SSR_FUNC+0xb0 bit 11
    if ((a->flags50 & 0x20) || pogoEntry) {
        tagMODULE *mod = a->module;
        Module = mod;
        Modulename = (const char *)a->name;
        if (!(mod->flags388 & 4)) {
            startproc();
            if (PogoMasterFlag)
                PogoFunctionInit(Entry);
            Tuple *f = dop2_GetInitialTuples();
            if (PogoMasterFlag)
                PogoCgPrePass(pogoEntry);
            if (f)
                WpaBottomUpProcessFunc(f);
            if (PogoMasterFlag == 2 && pogoEntry)
                PogoDbCloseFunction();
            mod->field_18 = 0;
            mod->field_1c = 0;
            endproc();
        }
    }
}
