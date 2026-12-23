// @ 0x1011a8b0 open 69% regalloc: esp-based double-aligned frame (frame align on), region-completion block with tls_dcf4/RgnMdPadEh/dop2_EncodeAndRelated and the 0x579/0x57d early exit only approximated, profile-driven block order
// RgnMdCompleteFunclets (rgnmd.obj): walks the function and its funclet
// functions, turns the EH marker tuples into their final opcodes, drops the
// rest and pads/encodes each funclet.
#include "tuple.h"

struct tagFUNC;
struct tagREGION;
struct tagBLOCK;
struct RegionList {
    tagREGION *region;             // 0x00
    RegionList *next;              // 0x04
};
struct tagREGION {
    int field_0;                   // 0x00
    int kind;                      // 0x04
    int field_8;                   // 0x08
    RegionList *children;          // 0x0c
    tagREGION *parent;             // 0x10
    char field_14[0x34];           // 0x14
    tagFUNC *funclet;              // 0x48
};
struct tagBLOCK {
    char field_0[8];
    Tuple *field_8;                // 0x08
    char field_c[0x10];
    Tuple *marker;                 // 0x1c
    Tuple *last;                   // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;               // 0x00
    tagBLOCK *last;                // 0x04
};
struct tagFUNC {
    char field_0[8];               // 0x00
    tagFLOWGRAPH *graph;           // 0x08
    char field_c[0x24];            // 0x0c
    RegionList *regions;           // 0x30
    char field_34[0x40];           // 0x34
    char field_74[0xc];            // 0x74
    char field_80[8];              // 0x80
};

extern __declspec(thread) unsigned char tls_0[0x13000];
#define DCCC (*(tagFUNC **)(tls_0 + 0xdccc))
#define DCF4 (*(int *)(tls_0 + 0xdcf4))
#define DD00 (*(int *)(tls_0 + 0xdd00))
#define T123F4 (*(int *)(tls_0 + 0x123f4))

extern int FWvmSafe;
extern TupleType g_103fa844;

unsigned long __fastcall MapOpcode(unsigned long);
void __fastcall Free(Tuple *);
void __fastcall RgnMdPadEh(tagFUNC *);
void __fastcall dop2_EncodeAndRelated(tagFUNC *);
void __fastcall MdmEnsureNotIllegalEnd(tagFUNC *);
int __fastcall SehShouldMaterializeTuple(Tuple *);

void __fastcall RgnMdCompleteFunclets(tagFUNC *root)
{
    tagFUNC *saved = DCCC;
    tagFUNC *func = root;
    RegionList *p = func->regions;
    int flag = 0;

    do {
        DCCC = func;
        while (p && p->region->kind != 7 && p->region->kind != 8 && p->region->kind != 6 && p->region->kind != 5)
            p = p->next;
        if (p)
            p->region->field_8 = MapOpcode(0x4f6);
        Tuple *last = func->graph->last->last;
        for (Tuple *t = func->graph->first->marker->next; t != last;) {
            Tuple *next = t->next;
            if (t->kind == 0x14 || t->opcode == 0x54d) {
                switch (t->opcode) {
                case 0x579:
                case 0x57d:
                    flag = 0;
                    break;
                case 0x571: {
                    Tuple *prev = Tuple::FindPrevLabelOrInstr(t);
                    t->block->field_8 = prev;
                    if (SehShouldMaterializeTuple(t))
                        Tuple::MakeInstr(0x16a, g_103fa844, Tuple::InsertBefore, t);
                    break;
                }
                case 0x56d:
                    if (!FWvmSafe)
                        flag = 1;
                    break;
                default:
                    t->prev->next = next;
                    next->prev = t->prev;
                    Free(t);
                    break;
                }
            }
            t = next;
        }
        if (p) {
            tagFUNC *funclet = p->region->funclet;
            if (!FWvmSafe)
                MdmEnsureNotIllegalEnd(funclet);
            DCCC = funclet;
            int *words = (int *)funclet;
            words[0x74 / 4] = words[0x80 / 4];
            words[0x7c / 4] = words[0x84 / 4];
            words[0x78 / 4] = words[0x84 / 4];
            if (p->region->kind == 7) {
                DD00 = 1;
                DCF4 = 0;
                RgnMdPadEh(funclet);
                if (DCF4 == 0) {
                    dop2_EncodeAndRelated(funclet);
                    DD00 = flag == 0;
                    DCF4 = flag;
                }
            }
        }
        if (func == root)
            func = 0;
        else
            p = p->next;
        if (T123F4 || !p)
            break;
        if (p->region->kind >= 5 && p->region->kind <= 8)
            break;
        func = p->region->funclet;
    } while (func);
    DCCC = saved;
}
