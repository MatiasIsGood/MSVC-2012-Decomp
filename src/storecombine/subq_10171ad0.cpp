// @ 0x10171ad0 open 52% other: hot path decoded (mem leaves of entries[row][i], float/vector merge via memcpy into a YMM value then MscMakeVectorConstTuple, misaligned check against MscGetMaximumVectorSize, else PpSsaCreatePackedMemLeafHelper) but the 492-byte cold block that merges the other chains' vector constants is approximated, and the frame/register allocation differs (0x58 vs 0x6c)
// build: /GS
// PpSsaCanCreatePackedMemLeavesChainTable from storecombine.obj: checks that the
// memory leaves of a chain table can be packed, filling the packed entries.
#include <string.h>
#include "tuple.h"

struct tagYMMVALTYPE { unsigned __int64 lanes[4]; };

struct Chaintbl {
    int chains;              // 0x00
    int length;              // 0x04
    Tuple *entries[4][10];   // 0x08
    int minSize;             // 0xa8
    int elementSize;         // 0xac
    int field_b0;            // 0xb0
    int row;                 // 0xb4
    int field_b8;            // 0xb8
    Tuple *stores[10];       // 0xbc
    char field_e4[0x10c - 0xe4];
    Tuple *packed[10];       // 0x10c
};

extern const unsigned long RegAttrib[];
extern const unsigned long Opcode_dope[];
extern const unsigned char Opcode_oprnum[];
extern TupleType g_103e79ac;

Tuple *__fastcall PpSsaHasMemLeaf(Tuple *t, long *offset);
int __fastcall MscIsFloatOrVectorConstant(Tuple *t, tagYMMVALTYPE *value);
int __fastcall MscIsMisAligned(Tuple *t, int align);
Tuple *__fastcall PpSsaCreatePackedMemLeafHelper(Tuple *leaf, int size);
int __fastcall PpSsaIsMemLeaf(Tuple *leaf, long *offset);
Tuple *__fastcall MscMakeVectorConstTuple(TupleType type, unsigned char *bytes);
int __fastcall MscGetMaximumVectorSize();
int __fastcall MscIsTupCopy(Tuple *t);
int __fastcall PpSsaCanSwapSrc2WithSrc1Def(Tuple *t, int perform);

int __fastcall PpSsaCanCreatePackedMemLeavesChainTable(Chaintbl &table)
{
    int count = 0;
    if (table.length <= 0)
        return 1;
    Tuple **dst = table.packed;
    for (; count < table.length; count++) {
        Tuple *t = table.entries[table.row][count];
        Tuple *mem = PpSsaHasMemLeaf(t, 0);
        if (mem) {
            tagYMMVALTYPE value;
            if (MscIsFloatOrVectorConstant(mem, &value)) {
                // Merge the values of the other chains into this one, then make
                // the vector constant tuple from the merged bytes.
                Tuple *constLeaf = (Tuple *)table.entries[table.row][0]->dst;
                long base;
                PpSsaIsMemLeaf(constLeaf, &base);
                for (int i = 0; i < table.chains; i++) {
                    if (i == table.row)
                        continue;
                    Tuple *p = table.entries[0][i];
                    long off;
                    Tuple *leaf = PpSsaHasMemLeaf(p, 0);
                    if (!leaf || !PpSsaIsMemLeaf((Tuple *)table.entries[0][i]->dst, &off))
                        continue;
                    tagYMMVALTYPE other;
                    if (!MscIsFloatOrVectorConstant(leaf, &other))
                        continue;
                    memcpy((char *)&value + (off - base), &other, leaf->type.bits & 0xfff);
                }
                *dst = MscMakeVectorConstTuple(g_103e79ac, (unsigned char *)&value);
            } else if (MscIsMisAligned(mem, table.elementSize)) {
                if (table.elementSize <= MscGetMaximumVectorSize())
                    return 0;
                return 0;
            } else {
                *dst = PpSsaCreatePackedMemLeafHelper(mem, table.minSize);
            }
        }
        dst++;
    }
    return 1;
}

