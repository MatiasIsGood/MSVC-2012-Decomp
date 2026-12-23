// Memorising a function's parameter information for the whole-program
// analysis: one memo node for each restrict/const/alignment/range parameter
// (wpautl.obj).
#include "tuple.h"
#include "paraminfo.h"

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled {
public:
    T value;
    operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

struct tagBV;
struct tagCONSTPARAMINFO {
    unsigned char param;
    char field_1[23];
};
struct tagMEMREFALIGNPARAMINFO {
    unsigned char param, alignment;
};
struct tagWPARANGEPARAMINFO {
    unsigned char param;
    struct tagWPARANGEDESC *range;
};
struct tagCALLGRAPHNODE {
    char field_0[0x28];
    tagCONSTPARAMINFO *constants;        // 0x28
    char field_2c[4];
    tagMEMREFALIGNPARAMINFO *alignments; // 0x30
    tagWPARANGEPARAMINFO *ranges;        // 0x34
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    char field_20[0x1b];
    unsigned attributes;                // 0x3b
    char field_3f[5];
    unsigned long returnSize;           // 0x44
    char field_48[0x58 - 0x48];
    tagCALLGRAPHNODE *entry;            // 0x58
    char field_5c[0x62 - 0x5c];
    short formalCount;                  // 0x62
    char field_64[0xaa - 0x64];
    tagSYMBOL *master;                  // 0xaa
    unsigned flags;                     // 0xae
};
#pragma pack(pop)

struct tagSYM {
    char pad_0[4];
    tagSYMBOL *field_4;
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                       // 0x1c
};
struct tagGRAPH {
    tagBLOCK *first;                    // 0x00
};
struct tagFUNC {
    tagSYMBOL *entry;                   // 0x00
    tagSYMBOL *retSym;                  // 0x04
    tagGRAPH *graph;                    // 0x08
    char pad_c[0x40 - 0xc];
    tagWPAPARAMINFO *params;            // 0x40
};

tagBV *WpaEntryRestrictParamInfo(tagSYMBOL *sym);
int __fastcall WpaWpaParamIsRestrict(tagSYMBOL *sym, unsigned char param);
int WpaWpaParamIsConst(unsigned param, tagSYMBOL *sym, unsigned char *index);
int WpaWpaParamHasKnownMemRefAlign(unsigned param, tagSYMBOL *sym, unsigned char *index);
int WpaWpaParamHasRange(unsigned param, tagSYMBOL *sym, unsigned char *index);
char *getmem(unsigned pool, unsigned size);

// @ 0x10138530 open 87% regalloc: the original keeps f in esi and e in ecx (entry pointer read once across the call), gives the memo fields and the three out-indexes other stack slots, and orders the profiled blocks differently; body complete
void __fastcall WpaMemorizeParamInfo(tagFUNC *f)
{
    tagSYMBOL *e = f->entry;
    tagCALLGRAPHNODE *cg = (tagCALLGRAPHNODE *)e->entry;
    tagBV *restrictBv;
    tagCONSTPARAMINFO *constInfo;
    tagMEMREFALIGNPARAMINFO *alignInfo;
    tagWPARANGEPARAMINFO *rangeInfo;
    tagWPAPARAMINFO *node = 0;
    tagWPAPARAMINFO *list = 0;

    restrictBv = WpaEntryRestrictParamInfo(e);
    constInfo = cg ? cg->constants : 0;
    alignInfo = cg ? cg->alignments : 0;
    rangeInfo = cg ? cg->ranges : 0;
    if (Ltcg != 0 && (restrictBv != 0 || constInfo != 0 || alignInfo != 0 || rangeInfo != 0)) {
        tagSYMBOL *retSym = f->retSym;
        Tuple *formal;
        unsigned char pos = 1;
        if (retSym != 0) {
            unsigned char ai;
            int isRestrict = WpaWpaParamIsRestrict(e, 1);
            int hasAlign = WpaWpaParamHasKnownMemRefAlign(1, e, &ai);
            if (isRestrict) {
                node = (tagWPAPARAMINFO *)getmem(0, 0x14);
                node->symbol = retSym;
                node->next = list;
                list = node;
                if (isRestrict)
                    node->isRestrict = 1;
                if (hasAlign)
                    node->alignment = alignInfo[ai].alignment;
            }
            pos = 2;
        }
        tagBLOCK *block = f->graph->first;
        Tuple *entry = Tuple::FindNext(block->first, 0x17);
        formal = entry->parameters;
        if (formal != 0) {
            for (; formal != 0; formal = formal->next, pos++) {
                unsigned char idx;
                int isRestrict = WpaWpaParamIsRestrict(e, pos);
                int hasConst = WpaWpaParamIsConst(pos, e, &idx);
                int hasAlign = WpaWpaParamHasKnownMemRefAlign(pos, e, &idx);
                int hasRange = WpaWpaParamHasRange(pos, e, &idx);
                if (isRestrict || hasConst || hasAlign || hasRange) {
                    node = (tagWPAPARAMINFO *)getmem(0, 0x14);
                    node->symbol = ((tagSYM *)formal->sym)->field_4;
                    node->next = list;
                    list = node;
                    if (isRestrict)
                        node->isRestrict = 1;
                    if (hasConst)
                        node->constant = constInfo + idx;
                    if (hasAlign)
                        node->alignment = alignInfo[idx].alignment;
                    if (hasRange)
                        *(tagWPARANGEPARAMINFO **)node->field_c = rangeInfo + idx;
                }
            }
            f->params = list;
            return;
        }
    }
    f->params = node;
}
