// fgopt.obj / inline.obj functions of 17.00.61030, reconstructed from the disassembly.
// build: ltcg
#include "tuple.h"

// The compiler's thread block keeps the optimiser's state (offsets in the thread's block).
struct FgTls {
    char pad_0[0xdcb0];
    int field_dcb0;                             // 0xdcb0: the address of the line's first tuple
    char pad_dcb4[8];
    int field_dcbc;                             // 0xdcbc: the line of the last tuple
    char pad_dcc0[0x1073c - 0xdcc0];
    int field_1073c;                            // 0x1073c: pogo mode (2: block counts from the profile)
    char pad_10740[0x10770 - 0x10740];
    int field_10770;                            // 0x10770
};
__declspec(thread) FgTls tls_0;

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                           // 0x1c
    Tuple *last;                            // 0x20
};

struct tagFUNC {
    char pad_0[8];
    tagBLOCK **blocks;                      // 0x08
    char pad_c[0x3c];
    int field_48;                           // 0x48
};

unsigned long __fastcall MapOpcode(unsigned long op);
int __fastcall GoptIntCmpEval(__int64 a, __int64 b, int c, unsigned short d, unsigned char e);
void __fastcall PogoTupCondToUncondBranch(Tuple *t, int flag);

// The branch target of a conditional branch: src (0x30) -> 0x24 -> 0x37. Packed: the target sits unaligned.
#pragma pack(push, 1)
struct BranchTarget {
    char pad_0[0x37];
    Tuple *target;
};
struct BranchInfo {
    char pad_0[0x24];
    BranchTarget *field_24;
};
#pragma pack(pop)
// What a symbol operand keeps at 0x18: the tuple that defines it.
struct SymDef {
    char pad_0[0x18];
    Tuple *field_18;
};
// A symbol's flags word at 0x16.
struct SymFlags {
    char pad_0[0x16];
    unsigned short field_16;
};

static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

// Branches whose condition the profile can fold: real conditional branches.
static __forceinline bool ProfileBranch(Tuple *jump)
{
    if (jump->condSetterList)
        return true;
    unsigned op = jump->opcode;
    return op == 0x54d || (op > 0x5bb && !IsExtendedBranch(op));
}

// @ 0x100b31b0 open 81%
void __fastcall FgSimpleFoldCmps(tagFUNC *func)
{
    Tuple *last = func->blocks[1]->last;
    Tuple *next;
    for (Tuple *t = func->blocks[0]->first->next; t != last; t = next) {
        next = t->next;
        if (t->kind != 0x11 || (t->flags & 8))
            continue;
        tls_0.field_dcbc = t->line;
        if (t->line)
            tls_0.field_dcb0 = t->line + func->field_48;
        if (!ProfileBranch(t)) {
            if (!Tuple::HasBranchLabel(t))
                continue;
            Tuple *target = ((BranchInfo *)t->src)->field_24->target;
            Tuple *q = t->next;
            while (q && !(q->flags & 1) && q->kind != 0x1a)
                q = q->next;
            if (target != q)
                continue;
            t->prev->next = t->next;
            t->next->prev = t->prev;
            Tuple::Free(t);
            next = next->prev;
            continue;
        }
        Tuple *setter = ((SymDef *)t->src->next->sym)->field_18;
        if (setter->opcode != 0x53d)
            continue;
        Tuple *s = setter->src;
        if (s->kind != 7 || s->next->kind != 7)
            continue;
        if (tls_0.field_1073c == 2 && t->reg && (((SymFlags *)t->reg)->field_16 & 0x1000))
            continue;
        int folded = GoptIntCmpEval(*(__int64 *)&s->field_28, *(__int64 *)&s->next->field_28,
                                    (setter->type.bits & 0x1f000) == 0x1000,
                                    (unsigned short)(setter->type.bits & 0xfff),
                                    (unsigned char)(t->condition & 0x1f));
        if (tls_0.field_1073c)
            PogoTupCondToUncondBranch(t, folded);
        Tuple::RemoveFromCondSetterList(t, setter);
        Tuple::Remove(setter, 0);
        if (folded == 0) {
            Tuple::Remove(t, 0);
            continue;
        }
        if (tls_0.field_1073c == 2 && tls_0.field_10770) {
            Tuple *label = Tuple::FindOrMakeAnAdjacentLabel(t);
            Tuple *branch = Tuple::MakeBranch(0x54d, 0, label, 0, 0, Tuple::InsertBefore, t);
            branch->flags &= ~8;
        }
        t->opcode = MapOpcode(0x547);
        Tuple::RemoveSrc(t, t->src->next);
        t->condition &= 0xe0;
    }
    tls_0.field_dcbc = 0;
}
