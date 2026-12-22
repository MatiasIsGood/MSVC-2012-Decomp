// storecombine.obj: swapping a store's src2 with its src1's definition.
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(byte8)
CHECKED_READ(type)

extern const long long Opcode_dope[];                  // ?Opcode_dope@@3QB_JB
extern const unsigned char RegAttrib[];                // ?RegAttrib@@3QBKB

class TupleType {
public:
    unsigned bits;
};

// The operand record hanging off a register operand.
struct SrcInfo {
    char pad_0[8];
    unsigned char byte8;                               // +8
    char pad_9[0x20 - 9];
    int reg;                                           // +0x20, an index into RegAttrib
};

class Tuple {
public:
    void *vtable;                                      // 0
    Tuple *next;                                       // 4
    int opcode;                                        // 8
    unsigned char kind;                                // c
    unsigned char flags;                               // d
    unsigned char field_e;                             // e
    unsigned char condition;                           // f
    TupleType type;                                    // 10
    unsigned field_14;                                 // 14
    Tuple *prev;                                       // 18
    void *block;                                       // 1c
    unsigned short line;                               // 20
    unsigned short field_22;                           // 22
    int field_24;                                      // 24
    SrcInfo *info;                                     // 28
    int field_2c;                                      // 2c
    Tuple *src;                                        // 30
    Tuple *dst;                                        // 34
};

// Twelve-byte records in the thread's state, indexed by (field_14 >> 2).
extern __declspec(thread) char tls_114c4[];
extern __declspec(thread) char tls_8[];

Tuple *PpSsaFindDef(Tuple *t, Tuple **def);
Tuple *PpSsaDefInRange(Tuple *def, Tuple *limit, Tuple *op);
int MscIsTupCopy(Tuple *t, int);
void SsaRemoveAllUses(Tuple *t);
void SsaAddAllUses(Tuple *t);
Tuple *UnlinkSrc(Tuple *t, Tuple *op);
Tuple *AppendSrc(Tuple *t, Tuple *op);
int MscIsMisAligned(Tuple *t, int);
unsigned LoMoveOpcode(TupleType);
unsigned MapOpcode(unsigned);

// @ 0x10220330 open 86% regalloc: the original keeps ebx=1 across the early checks and reserves a 0x14-byte frame; the build materialises the 1 at the mask test and reserves 0x10
int PpSsaCanSwapSrc2WithSrc1Def(Tuple *t, int perform)
{
    Tuple *src1;
    Tuple *src2;
    SrcInfo *info;
    unsigned char kind;
    int one = 1;
    Tuple *p;
    Tuple *def;
    Tuple *inrange;

    if (!(Opcode_dope[t->opcode] & 0x1000))
        return 0;
    src1 = t->src;
    src2 = src1->next;
    info = src1->info;
    kind = Read_kind(src1);
    if (kind != one || !info || Read_byte8(info) != one)
        return 0;

    if (!((one << Read_kind(src1)) & 6)) {
        if (!((one << Read_kind(src1)) & 0x60))
            return 0;
        if (kind != one || !info || Read_byte8(info) != one)
            return 0;
    }
    if (RegAttrib[info->reg * 4] & 4)
        return 0;
    if (!src1->prev)
        return 0;

    def = PpSsaFindDef(src1, &p);
    if (!def)
        return 0;

    char *rec = tls_114c4 + (p->field_14 >> 2) * 12;
    if (*(int *)rec != 1)
        return 0;
    if (!MscIsTupCopy(def, (int)tls_8))
        return 0;
    if (PpSsaDefInRange(def, t->prev, def->src))
        return 0;
    inrange = PpSsaDefInRange(def, t->prev, src2);
    if (inrange)
        return 0;
    if (perform == (int)inrange)
        return 1;

    SsaRemoveAllUses(def);
    SsaRemoveAllUses(t);
    Tuple *oldsrc2 = t->src->next;
    UnlinkSrc(t, oldsrc2);
    Tuple *defsrc = def->src;
    UnlinkSrc(def, defsrc);
    AppendSrc(def, oldsrc2);
    AppendSrc(t, defsrc);
    SsaAddAllUses(def);
    SsaAddAllUses(t);

    Tuple *moved = def->src;
    if (Read_kind(moved) == one && moved->info && moved->info->byte8 == one)
        return 1;

    unsigned short low = (unsigned short)Read_type(moved).bits;
    unsigned newop;
    if ((low & 0xfff) >= 0x10) {
        int mis = MscIsMisAligned(moved, low & 0xfff);
        newop = (mis ? 0x22 : 0) + 0x13d;
    } else {
        newop = LoMoveOpcode(Read_type(moved));
    }
    def->opcode = MapOpcode(newop);
    return 1;
}
