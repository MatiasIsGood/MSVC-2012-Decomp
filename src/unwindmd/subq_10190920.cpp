// @ 0x10190920 open 90% regalloc: profile-driven block order and loop rotation (test at top, jmp back; ours duplicates the test), inner opcode chain in the original tests 0x7e, 0x597, 0x141, func kept in ebx and block spilled across the call where the original spills func to [ebp-8] and keeps block in esi, number in edx vs ecx; 8-byte frame pad (0x68 vs 0x70), frame:align=pad forced once and still not exact
// UWCalcLocalLiveRegs: computes each block's locally generated and killed
// physical registers from the prolog saves and restores (unwindmd.obj).
#include <string.h>
#include "tuple.h"

struct tagSYMBOL;

struct tagGRAPH {
    struct tagBLOCK *first;
    struct tagBLOCK *last;
};

struct tagBLOCK {
    struct tagBLOCK *next;         // 0x00
    int field_4;
    void *incoming;
    void *outgoing;
    char field_10[12];
    Tuple *first;                  // 0x1c
    Tuple *last;                   // 0x20
    long generated;                // 0x24
    long killed;                   // 0x28
    long liveIn;                   // 0x2c
    long liveOut;                  // 0x30
};

struct tagWRAPLST {
    tagWRAPLST *next;
    struct tagWRAPRGN *region;
};

struct tagWRAPRGN {
    char field_0[0x2c];
    unsigned char field_2c;        // 0x2c
    unsigned char prologSize;     // 0x2d
    unsigned char slots;          // 0x2e
    unsigned char field_2f;       // 0x2f
    char field_30[0x28];
    unsigned char flags;          // 0x58
    char field_59[3];
};

struct tagFUNC {
    tagSYMBOL *sym;                // 0x00
    int field_4;
    tagGRAPH *graph;               // 0x08
    char field_c[0xa0];
    long savedRegs;                // 0xac
    char field_b0[0xc];
    tagWRAPLST *regions;           // 0xbc
};

struct tagSYM {
    char field_0[0x20];
    unsigned field_20;             // 0x20
};

struct RegisterEntry {
    char field_0[0x2c];
    unsigned field_2c;             // 0x2c
    char field_30[0x34];
};
extern __declspec(thread) RegisterEntry *tls_113f4;

tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);
int __fastcall UWInsertUnwindOpcode(tagFUNC *, Tuple *, tagWRAPRGN *, int, int);

static __forceinline long RegBit(tagSYM *reg)
{
    unsigned number = reg->field_20;
    unsigned index = number > 16 ? 16 : 0;
    index += tls_113f4[number].field_2c;
    return 1 << index;
}

static __forceinline void HandleRegOp(tagFUNC *func, tagBLOCK *block, Tuple *t)
{
    int isSave = 0;
    tagSYM *reg;
    if (t->src->kind == KIND_REG) {
        isSave = 1;
        reg = t->src->reg;
    } else {
        reg = (tagSYM *)t->dst;
    }
    reg = MscGetCorrespondingXMMRegister(reg, 0);
    if (func->savedRegs & RegBit(reg)) {
        if (isSave) {
            block->generated |= RegBit(reg);
            tagWRAPRGN wrap;
            memset(&wrap, 0, sizeof(wrap));
            wrap.flags |= 0x11;
            wrap.field_2f = (func->regions->region->field_2f ^ wrap.field_2f) & 0xf;
            wrap.field_2f ^= func->regions->region->field_2f;
            UWInsertUnwindOpcode(func, t, &wrap, 0, 0);
        } else {
            block->killed |= RegBit(reg);
        }
    }
}

void __fastcall UWCalcLocalLiveRegs(tagFUNC *func)
{
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        block->killed = 0;
        block->generated = 0;
        block->liveOut = 0;
        block->liveIn = 0;
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->opcode == 0x7e || t->opcode == 0x141) {
                HandleRegOp(func, block, t);
            } else if (t->opcode == 0x597) {
                break;
            }
        }
    }
}
