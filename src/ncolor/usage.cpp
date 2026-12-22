// Updating how often each register is used, and folding or spilling the values.
#include "fleet/ncolor_internal_s003.h"

struct tagSYM;

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    int field_4;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};

struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad[0xc];
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
    tagSYM *physreg;                                // 0x1c
    char pad2[0x18];
    unsigned char flags;                            // 0x38
};

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    tagNCOLREGION *regions;                         // 0x8
    char pad[0x14];
    tagBV *field_20;                                // 0x20
    char pad2[0x28];
    unsigned flags;                                 // 0x4c
};

struct AllocatorTls {
    char pad_0[0xdcf4];
    int canFold;
    char pad_dcf8[0xf650 - 0xdcf8];
    unsigned *blockOf;
    Tuple **instructions;
};
__declspec(thread) AllocatorTls tls_0;
extern int FWvmSafe;

int NColIsFoldableSingleton(tagNCOLREGION *, tagNCOLLIFETIME *);
void NColUpdatePhysregAvail(tagSYM *, tagNCOLREGION *, tagNCOLLIFETIME *, int, int);
int NColOnlySingletonTupRgns(tagNCOLREGION *);
void NColDoReplaceWithMem(tagNCOLREGION *, tagSYM *, tagNCOLLIFETIME *);
unsigned char SbvTestBit(tagBV *, unsigned long);

// @ 0x10069e00 open 91% other: the compiler merges the flag tests into 0x22 and reloads the block map base. The fifth argument to NColUpdatePhysregAvail is unread.
void NColUpdateRegisterUsage(tagNCOLLIFETIME *life)
{
    tagSYM *sym = life->sym;
    tagNCOLREGION *region = life->regions;
    if (tls_0.canFold && !FWvmSafe) {
        for (; region; region = region->next) {
            tagSYM *physreg = region->physreg;
            if (!physreg)
                continue;
            if (!(region->flags & 0x20) && !(region->flags & 2) &&
                (!region->ranges->next || (!region->defs && NColOnlySingletonTupRgns(region)))) {
                unsigned start = region->ranges->start;
                if (tls_0.blockOf[start] == tls_0.blockOf[region->ranges->end] && (tls_0.instructions[start]->flags & TUPLE_IS_INSTR) &&
                    NColIsFoldableSingleton(region, life) &&
                    (region->uses || SbvTestBit(life->field_20, region->defs->position))) {
                    NColDoReplaceWithMem(region, sym, life);
                    region->physreg = 0;
                    life->flags |= 4;
                    continue;
                }
            }
            NColUpdatePhysregAvail(physreg, region, life, 0, 0);
        }
    } else {
        for (; region; region = region->next)
            if (region->physreg)
                NColUpdatePhysregAvail(region->physreg, region, life, 0, 0);
    }
}
