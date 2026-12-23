// PpSsaCanCreatePackedConstLeafChainTable: whether the packed constant leaf chain table entry can be
// made (storecombine.obj). Skeleton: the calls and the table fields read are from the disassembly;
// the 64-bit arithmetic between them is not reconstructed.
#include "tuple.h"

struct Chaintbl {
    char field_0[4];
    int index;                      // 0x04
    char field_8[0xa0];
    Tuple *field_a8;                // 0xa8
    unsigned field_ac;              // 0xac
    unsigned short field_b0;        // 0xb0
    unsigned short field_b2;
    unsigned field_b4;              // 0xb4
    Tuple *entries[11];             // 0xb8
    Tuple *field_e4;                // 0xe4
    char field_e8[0x4c];
    Tuple *field_134;               // 0x134
};

struct tagATOM {
    __int64 value;
    void __fastcall Init(int, int, int);
};

int __fastcall PpSsaIsIntConst(Tuple *, __int64 *);
__int64 __fastcall FixIval(__int64);
__int64 __fastcall allshl(__int64, int);
Tuple *__fastcall MakeIntConst(tagATOM *);
Tuple *__fastcall PpSsaFindDef(Tuple *, __int64 *);
int __fastcall PpSsaIsBroadcast(Tuple *, unsigned);
Tuple *__fastcall RegGetSubReg(Tuple *, unsigned);
Tuple *__fastcall MakePhysReg(Tuple *);
void __fastcall set_ssa_DefNo(Tuple *, int);

// @ 0x1007d8e0 open 61% partial: fields and calls only, the arithmetic between them is missing
int __fastcall PpSsaCanCreatePackedConstLeafChainTable(Chaintbl &tbl)
{
    Tuple *t = tbl.entries[tbl.index];
    Tuple *u = tbl.field_e4;
    __int64 a = 0, b = 0;
    PpSsaIsIntConst(t->src, &a);
    PpSsaIsIntConst(u->src, &b);
    tagATOM v;
    v.Init(2, tbl.field_b0, tbl.field_b0);
    __int64 x = FixIval(a);
    v.Init(2, tbl.field_b0, tbl.field_b0);
    __int64 y = FixIval(b);
    if (tbl.field_b4 * 0x28 + tbl.field_8[0] == 0) {
        x = allshl(x, (int)tbl.field_b0 * 8);
        __int64 packed = x | y;
        if (tbl.field_b0 != 4 || (int)packed != (int)y) {
            Tuple *def = PpSsaFindDef(t->src, &b);
            if (def && PpSsaIsBroadcast(def, tbl.field_ac)) {
                Tuple *reg = RegGetSubReg(*(Tuple **)((char *)t->src->reg + 0xc), tbl.field_ac * 8);
                Tuple *phys = MakePhysReg(reg);
                set_ssa_DefNo(phys, 0);
                tbl.field_134 = phys;
                return 1;
            }
            tbl.field_134 = MakeIntConst(&v);
            return 1;
        }
    }
    return 0;
}
