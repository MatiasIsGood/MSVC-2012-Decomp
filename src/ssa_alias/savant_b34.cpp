// SSA setup and web marking, from ssa_alias.obj.
#include "tuple.h"
#include <intrin.h>

struct tagARC {
    tagARC *nextOut;        // 0x0
    tagARC *nextIn;         // 0x4
    tagBLOCK *source;       // 0x8
    tagBLOCK *destination;   // 0xc
};

struct tagBLOCK {
    tagBLOCK *next;         // 0x0
    tagBLOCK *prev;         // 0x4
    tagARC *incoming;       // 0x8
    tagARC *outgoing;       // 0xc
    char field_10[8];       // 0x10
    int flags;              // 0x18
    Tuple *first;           // 0x1c
    Tuple *last;            // 0x20
    char field_24[0x48];    // 0x24
    int field_6c;           // 0x6c
    int field_70;           // 0x70
    int field_74;           // 0x74
    char field_78[0x20];    // 0x78
    int field_98;           // 0x98
};

struct tagFLOWGRAPH {
    tagBLOCK *first;        // 0x0
    tagBLOCK *last;         // 0x4
};

struct tagFUNC {
    char field_0[8];        // 0x0
    tagFLOWGRAPH *graph;    // 0x8
};

struct tagSYM {
    int field_0;            // 0x0
    int field_4;            // 0x4
    unsigned char kind;     // 0x8
    unsigned char field_9;  // 0x9
    unsigned char field_a;  // 0xa
    unsigned char field_b;  // 0xb
    void *field_c;          // 0xc
    int field_10;           // 0x10
    int field_14;           // 0x14
    int field_18;           // 0x18
    int field_1c;           // 0x1c
    unsigned field_20;      // 0x20
};

// The SSA part of the thread's data block.
struct SsaTls {
    char pad_11498[0x11498];
    int field_11498;        // 0x11498
    char pad_1149c[0x114a8 - 0x1149c];
    int field_114a8;        // 0x114a8
    int field_114ac;        // 0x114ac
    int field_114b0;        // 0x114b0
    int field_114b4;        // 0x114b4
    char pad_114b8[0x114d4 - 0x114b8];
    int field_114d4;        // 0x114d4
    int field_114d8;        // 0x114d8
    char pad_114dc[0x114e4 - 0x114dc];
    int field_114e4;        // 0x114e4
    char pad_114e8[0x114f8 - 0x114e8];
    int field_114f8;        // 0x114f8
};

extern "C" int _tls_index;

extern const unsigned long RegAttrib[];

void __fastcall SsaOptInitializeInstr(Tuple *t, int n);
void __fastcall SsaComputeDomTree(tagFUNC *func);

// @ 0x10084820 open 76%
void __fastcall SsaOptInitialize(tagFUNC *func, int *out1, int *out2, int flag)
{
    SsaTls *tls = (SsaTls *)((void **)__readfsdword(0x2c))[_tls_index];
    tls->field_114d4 = 0;
    tls->field_114d8 = 0;
    tls->field_114f8 = 0;
    tls->field_114a8 = 0;
    tls->field_114ac = 0;
    tls->field_114b0 = 0;
    tls->field_114b4 = 0;
    tls->field_11498 = 0;
    *out2 = 0;
    int max = 0;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        int count = 0;
        tagARC *arc = block->incoming;
        block->field_6c = 0;
        block->field_74 = 0;
        block->field_70 = 0;
        while (arc) {
            arc = arc->nextIn;
            ++count;
        }
        block->flags &= ~0x10;
        block->field_98 = count;
        if (block->incoming && block->incoming->nextIn)
            *out2 = 1;
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->flags & 1) {
                if (t->kind == 0xe)
                    block->flags |= 0x10;
                SsaOptInitializeInstr(t, flag);
                if (t->kind == 0x15 && t->opcode != 0x520 && t->opcode != 0x521 &&
                    t->opcode != 0x522 && t->opcode != 0x523) {
                    for (Tuple *u = t->condSetterList; u; u = u->next)
                        if (u->flags & 1)
                            SsaOptInitializeInstr(u, flag);
                }
                if (t->opcode == 0x58d) {
                    for (Tuple *u = t->condSetterList; u; u = u->next)
                        if (u->flags & 1)
                            SsaOptInitializeInstr(u, flag);
                }
            }
            if (t->kind == 0x17) {
                for (Tuple *u = t->parameters; u; u = u->next) {
                    u->prev = 0;
                    u->field_14 = 0;
                    unsigned char k = u->kind;
                    if (((1u << k) & 6) || ((1u << k) & 0x60)) {
                        if (k != 1 || !u->reg || u->reg->kind != 1 ||
                            !(RegAttrib[u->reg->field_20] & 4))
                            ++max;
                    }
                }
            }
        }
    }
    tls->field_114a8 += max + 0x20;
    tls->field_114a8 *= 2;
    tls->field_114ac = tls->field_114a8 / 2;
    if (flag)
        tls->field_114a8 *= 2;
    tls->field_11498 = tls->field_114a8;
    tls->field_114e4 = 0;
    *out1 = tls->field_114d4;
    if (*out2) {
        SsaComputeDomTree(func);
        *out1 = tls->field_114d4;
    }
}
