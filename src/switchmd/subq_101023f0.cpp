// Lowering a switch into a jump table: `jmp [table + index*4]`, direct or two-level.
#include "tuple.h"

struct tagFUNC {
    char field_0[8];
    void *fg;                  // +8
};
struct tagSYM;
struct tagSSR {
    char field_0[0x44];
    unsigned short flags_44;
    unsigned short field_46;
    unsigned short mark_47;    // +0x47
    char field_49[0x14];
    unsigned short mark16;     // +0x5d? approximate
};
extern TupleType g_103fa868, g_103fa86c;
extern tagSYM *ImageBaseSsr;

tagSYM *__fastcall SymMakeUserVar(void *);
Tuple *__fastcall MakeDataAddr(unsigned long, tagSYM *);
Tuple *__fastcall MakeBranch(unsigned long, Tuple *, Tuple *, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeLabelRef(Tuple *, int);
Tuple *__fastcall MakeUnaryNoDst(unsigned long, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeIntConst(TupleType, long long);
Tuple *__fastcall AppendSrc(Tuple *, Tuple *);
void __fastcall InsertBefore(Tuple *, Tuple *);
void __fastcall AddToBranchList(Tuple *, Tuple *);
int __fastcall IsInBranchList(Tuple *, Tuple *);
void __fastcall RemoveSwitch(tagFUNC *);

// @ 0x101023f0 open 37% other: the 2012 body is much smaller than the 2005 one (1334 vs 3392 bytes) and its data flow was not re-derived; inlined tuple makers stay calls; profile block order
void __fastcall SwMdLowerJumpTable(Tuple *sw, tagFUNC *f)
{
    Tuple *deflt = sw->dst;
    Tuple *cases;
    for (cases = (Tuple *)sw->field_40; cases; cases = cases->next)
        *(unsigned short *)((char *)cases->ud_link + 0x2c + 0x47) |= 1;
    Tuple *exit = *(Tuple **)(*(char **)((char *)f + 8) + 4);
    exit = *(Tuple **)((char *)exit + 0x20);
    while (exit->kind != 0x18)
        exit = exit->prev;
    Tuple *tbl = (Tuple *)sw->field_48;
    Tuple *lab = MakeDataAddr(0x4fd, SymMakeUserVar(ImageBaseSsr));
    Tuple *br = MakeBranch(0x103, lab, 0, 0, 0, InsertBefore, sw);
    lab->src->operandFlags = (lab->src->operandFlags & ~0xf) | 2;
    InsertBefore(exit, tbl);
    AddToBranchList(tbl, br);
    if (!(sw->field_50 & 2))
        AddToBranchList(deflt, br);
    if (sw->field_3c) {
        // two-level: number the distinct targets, emit them, then the byte table
        short num = 0;
        for (cases = (Tuple *)sw->field_40; cases; cases = cases->next)
            *(unsigned short *)((char *)cases->ud_link + 0x24) = 0;
        for (cases = (Tuple *)sw->field_40; cases; cases = cases->next) {
            unsigned short *mark = (unsigned short *)((char *)cases->ud_link + 0x24);
            if (*mark == 0) {
                num++;
                *mark = (unsigned short)-num;
            }
        }
        int contig = 1;
        for (cases = (Tuple *)sw->field_40; cases; cases = cases->next) {
            unsigned short *mark = (unsigned short *)((char *)cases->ud_link + 0x24);
            if ((short)*mark < 0) {
                *mark = (unsigned short)(-1 - (short)*mark);
                /* emit label entry */
            }
            if (contig && cases->next) {
                int nx = *(int *)((char *)cases->next + 0x10) - 1;
                if (cases->field_14 != nx)
                    contig = 0;
            }
        }
        if (contig) {
            if (!(sw->field_50 & 2)) {
                /* remove default from branch list */
                sw->field_50 |= 2;
            }
        } else if (!(sw->field_50 & 2)) {
            AddToBranchList(deflt, br);
        }
        AddToBranchList((Tuple *)sw->field_3c, br);
    } else {
        // direct table: one entry per value from 0, the gaps point at the default
        int anyGap = 0;
        int v = 0;
        for (cases = (Tuple *)sw->field_40; cases; cases = cases->next) {
            for (; v < *(int *)((char *)cases + 0x10); v++) {
                v++;
                if (!(sw->field_50 & 2)) {
                    AddToBranchList(deflt, br);
                    anyGap = 1;
                }
            }
            for (; v <= cases->field_14; v++) {
                MakeUnaryNoDst(0x74, g_103fa868, MakeLabelRef(cases->ud_link, 0), InsertBefore, exit);
            }
        }
        if (!anyGap)
            sw->field_50 |= 2;
    }
    RemoveSwitch(f);
}
