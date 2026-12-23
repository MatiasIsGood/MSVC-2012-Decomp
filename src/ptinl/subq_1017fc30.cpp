// @ 0x1017fc30 open 84% regalloc: the profile build pads the frame, keeps f in [ebp-4] with flag in edi and entry in ecx, and duplicates the call-handling block; our build keeps entry in edi, flag in ebx and merges the EH/tuple-list tail; the switch cases (branch 0x54e, EH opcodes, intrinsic attrs/0xd8/0xdb/0x11e/0x14c, call/Pogo/SSGetEEAlwaysPartialInline/PtInlCGCycle, tuple list 0x555) match
#include "tuple.h"

// Tuple kinds seen in this function's dispatch.
enum { TK_SYM_KIND = 2, TK_BRANCH_KIND = 0xe, TK_EH_KIND = 0x11, TK_INTRINSIC_KIND = 0x12,
       TK_SWITCH_KIND = 0x13, TK_CALL_KIND = 0x14, TK_TUPLIST_KIND = 0x15 };

struct tagCALLGRAPHNODE;
struct tagSYMBOL {
    char field_0[0x58];
    tagCALLGRAPHNODE *cg;          // 0x58
};
struct tagFUNC {
    tagSYMBOL *entry;              // 0x00
};
struct tagCALLGRAPHNODE {
    char field_0[0xb2];
    unsigned char wpa70;           // 0xb2
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;            // 0x08
};
struct tagINTR_INFO {
    unsigned __int64 flags;
    char pad_8[16];
};
extern const tagINTR_INFO Intrin_attrs[];
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

int __fastcall InlIsNormalCall(Tuple *t);
tagSYMBOL *__fastcall GetCandidateEntry(Tuple *t);
bool __fastcall SSGetEEAlwaysPartialInline(tagSYMBOL *sym);
int __fastcall PtInlCGCycle(tagCALLGRAPHNODE *a, tagCALLGRAPHNODE *b, tagCALLGRAPHNODE *c);

// Nonzero when t makes the partial-inline shape impossible; *flag is set when a later step must be conservative.
int __fastcall PtInlThwartedTup(tagFUNC *f, Tuple *t, int *flag)
{
    tagSYMBOL *entry = f->entry;
    switch (t->kind) {
    case TK_BRANCH_KIND:
        if (t->opcode == 0x54e)
            return 1;
        break;
    case TK_EH_KIND:
        if (t->opcode == 0x579 || t->opcode == 0x56d || t->opcode == 0x57d || t->opcode == 0x57b)
            return 1;
        break;
    case TK_INTRINSIC_KIND:
        if ((Intrin_attrs[t->intrinNum].flags & 0x10) == 0)
            *flag |= 1;
        switch (t->intrinNum) {
        case 0xd8:
        case 0xdb:
        case 0x11e:
        case 0x14c:
            return 1;
        }
        break;
    case TK_SWITCH_KIND:
        return 1;
    case TK_CALL_KIND:
        if (PogoMasterFlag.value != 0)
            break;
        if (entry->cg->wpa70 & 1 || entry->cg->wpa70 & 2) {
            if (InlIsNormalCall(t) != 0) {
                tagSYMBOL *callee = GetCandidateEntry(t);
                if (entry == callee)
                    return 1;
                if (SSGetEEAlwaysPartialInline(entry) && SSGetEEAlwaysPartialInline(callee) &&
                    PtInlCGCycle(entry->cg, callee->cg, callee->cg) != 0)
                    return 1;
            }
            *flag = 1;
            return 0;
        }
        *flag = 1;
        break;
    case TK_TUPLIST_KIND:
        if (t->opcode == 0x555)
            return 1;
        *flag = 1;
        return 0;
    }
    if (*flag == 0 && (t->flags & 1) != 0 && t->dst != 0) {
        Tuple *d = t->dst;
        while (d != 0) {
            if (d->kind == TK_SYM_KIND) {
                tagSYM *sym = d->sym;
                if (sym->kind != 4 && sym->kind != 3 && sym->kind != 5 && sym->kind != 6)
                    break;
            }
            if ((1 << (d->kind & 0x1f)) & 0x60)
                break;
            d = d->next;
        }
        if (d != 0)
            *flag = 1;
    }
    return 0;
}
