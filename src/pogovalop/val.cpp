// Pogo value probes: walking tuple lists and copying switch data.
#include "fleet/pogovalop_s059.h"
#include "accessors.h"

CHECKED_READ(count32)

void __fastcall PogoValCopySwitch(Tuple *a, Tuple *b);

int PogoIncrementalAllowed;
extern char PogoPGDName[];
void fatal(unsigned code, char *name);
char *getmem(unsigned pool, unsigned size);

struct tagPGDState {
    char pad_0[0x28];
    short count28;
    char pad_2a[8];
    short count32;
};
struct tagPGOInfo {
    char pad_0[0xe];
    short field_e;
};
extern __declspec(thread) tagPGDState *tls_107c0;
extern __declspec(thread) tagPGOInfo *tls_10814;

struct tagPROBEINFO2 {
    char pad[8];
    unsigned value;                                 // 0x8
    char pad_c[0xc];
    void *field_18;                                 // 0x18
};
tagPROBEINFO2 *__fastcall PogoAnnotateValueOpFromPool(tagPROBEINFO2 *info, Tuple *tuple,
                                                      __int64 a, unsigned b, int c);
void __fastcall PogoValReadValueCountsEx(tagPROBEINFO2 **results);

// @ 0x1021d5f0 open 73% other: the original realigns esp to 8 bytes and uses a stack buffer for the result array; the build uses a leaf-style prologue
int __fastcall PogoValReadValueCounts(tagFUNC *func)
{
    (void)func;
    tagPGDState *pgd = tls_107c0;
    pgd->count32 = pgd->count28;
    if (Read_count32(pgd) != tls_10814->field_e) {
        if (!PogoIncrementalAllowed)
            return 0;
        fatal(0x133, PogoPGDName);
    }
    tagPROBEINFO2 **results = (tagPROBEINFO2 **)getmem(8, (unsigned)Read_count32(pgd) * 4);
    tagPOGOVALUEPROBE *probe = tls_107f0;
    unsigned idx = 0;
    while (probe) {
        tagPROBEINFO2 *info;
        unsigned count = 1;
        if (probe->field_28 == 0) {
            unsigned op = *(unsigned *)((char *)probe->tuple + 8);
            count = Tuple::IsOpcodeBinary(op) ? 2 : 1;
            info = PogoAnnotateValueOpFromPool(0, 0, count, 0, 0);
        } else {
            Tuple *t = *(Tuple **)((char *)probe->tuple + 4);
            info = PogoAnnotateValueOpFromPool((tagPROBEINFO2 *)t, 0, count, 0, 0);
        }
        info->value = probe->value;
        for (unsigned i = 0; i < count; ++i)
            results[idx++] = info;
        probe = probe->next;
    }
    PogoValReadValueCountsEx(results);
    return 1;
}

// @ 0x1021d8d0 forced frame align pad
void __fastcall PogoValTupCopy(Tuple *dst, Tuple *src)
{
    for (; dst; dst = dst->next, src = src->next) {
        if (dst->kind == 0x13)
            PogoValCopySwitch(dst, src);
    }
}
