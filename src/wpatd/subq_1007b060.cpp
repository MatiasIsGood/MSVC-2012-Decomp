// @ 0x1007b060 open 84%
// wpatd: prepare the per-SSA memory-reference alignment table of one function.
#include "tuple.h"

struct tagSYMBOL;
struct tagSYM;
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };

struct tagMOD {
    char field_0[0x398];
    unsigned char flags;                            // 0x398
};

struct tagSYM {
    unsigned field_0;                               // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char storage;                          // 0x08
    unsigned char field_9, field_a, flags;           // 0x09
    tagSYM *base;                                   // 0x0c
    char field_10[0x10];
    unsigned reg;                                   // 0x20
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                   // 0x1c
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                                // 0x00
    tagBLOCK *last;                                 // 0x04
};

struct tagFUNC {
    tagSYMBOL *sym;                                 // 0x00
    int field_4;                                    // 0x04
    tagFLOWGRAPH *graph;                            // 0x08
};

struct tagMEMREFALIGNPARAMINFO {
    unsigned char param;
    unsigned char alignment;
};

extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass, FWvmSafe, PogoMasterFlag;
extern const unsigned long RegAttrib[];
extern int tls_index;                               // the module's TLS slot index
extern "C" unsigned long __readfsdword(unsigned long offset);

char *__fastcall getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memset(void *, int, unsigned);
tagMEMREFALIGNPARAMINFO *WpaEntryMemRefAlignParamInfo(tagSYMBOL *sym);
int WpaWpaParamHasKnownMemRefAlign(unsigned param, tagSYMBOL *sym, unsigned char *index);
int WpaCodeGenParamHasKnownMemRefAlign(tagFUNC *func, tagSYMBOL *sym, unsigned char *alignment);

void __fastcall WpaTDPrepareFuncForMemRefAlignAnalysis(tagFUNC *f)
{
    char *tls = (char *)((void **)__readfsdword(0x2c))[tls_index];
    if (*(int *)(tls + 0x123f4) && (((tagMOD *)*(void **)(tls + 0x850))->flags & 1))
        return;
    *(unsigned char **)(tls + 0x11564) = (unsigned char *)getmem(0, *(int *)(tls + 0x114dc) + 1);
    if (*(int *)(tls + 0xdcf4) && !FWvmSafe.value && PogoMasterFlag.value != 1)
        memset(*(unsigned char **)(tls + 0x11564), 0xff, *(int *)(tls + 0x114dc) + 1);

    Tuple *entry = f->graph->first->first;
    while (entry && entry->kind != 0x17)
        entry = entry->next;
    Tuple *param = entry->parameters;
    tagMEMREFALIGNPARAMINFO *info = WpaEntryMemRefAlignParamInfo(f->sym);
    unsigned pos = f->field_4 ? 2 : 1;
    for (; param; param = param->next) {
        unsigned char kind = param->kind;
        if ((1 << kind) & 6) {
            if (kind == 1 && param->reg && param->reg->storage == 1 && (RegAttrib[param->reg->reg] & 4))
                continue;
        } else if (!((1 << kind) & 0x60)) {
            continue;
        }
        unsigned id = (unsigned)param->field_14 >> 2;
        if (!id)
            continue;
        unsigned char alignment = 0;
        unsigned char codegenAlignment = 0;
        unsigned char index;
        if (!NoCodeGenPass.value) {
            WpaCodeGenParamHasKnownMemRefAlign(f, param->sym->base->symbol, &codegenAlignment);
            *(unsigned char *)(*(unsigned char **)(tls + 0x11564) + id) = codegenAlignment;
        } else if (WpaWpaParamHasKnownMemRefAlign(pos, f->sym, &index)) {
            *(unsigned char *)(*(unsigned char **)(tls + 0x11564) + id) = info[index].alignment;
        } else {
            *(unsigned char *)(*(unsigned char **)(tls + 0x11564) + id) = alignment;
        }
        ++pos;
    }
}
