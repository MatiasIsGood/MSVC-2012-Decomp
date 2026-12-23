// @ 0x10105410 open 80% layout: profile-moved blocks and register allocation differ
#include "handlers.h"

tagSYMBOL *newlabel();
unsigned long __fastcall MapOpcode(unsigned long);
void RgnAddErrorTargets(Tuple *);
int RgnIs1ContainedBy2(tagREGION *, tagREGION *);

#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x37];
    Tuple *label;
};
#pragma pack(pop)

#define BR_MACH_LIVE(opc) ((opc) > 0x5bb && (opc) < 0x71d && (opc) != 0x627 && (opc) != 0x63f && (opc) != 0x6ae && (opc) != 0x6af)

static __forceinline Tuple *RgnLabelTargetInstr(Tuple *label)
{
    Tuple *p = Tuple::FindNextInstr(label);
    if (p && p->opcode == 0x57f)
        p = Tuple::FindNextInstr(p);
    return p;
}

void __fastcall RgnCleanupTransfer(tagFUNC *f, Tuple *t)
{
    Tuple *sw;
    Tuple *p;
    unsigned long opc = t->opcode;

    if (opc >= 0x548 && (opc <= 0x54f || opc == 0x551))
        return;

    if (opc == 0x550) {                         // OPSWITCH
        if (t->region == f->root)
            return;
        sw = t;
        if (t->field_50 & 2) {
            sw = (Tuple *)t->field_40;
        }
        while (sw) {
            Tuple *lbl = sw->kind == 0x13 ? (Tuple *)sw->field_3c : (Tuple *)sw->ud_link;
            p = RgnLabelTargetInstr(lbl);
            if (!p || !RgnIs1ContainedBy2(p->region, t->region)) {
                Tuple *n = Tuple::MakeLabel(newlabel());
                Tuple *br = Tuple::MakeBranch(0x54f, 0, lbl, 0, 0, Tuple::InsertAfter, t);
                br->set_region(t->region);
                Tuple::InsertAfter(t, n);
                RgnAddErrorTargets(br);
                Tuple::ReplaceSwitchCaseTarget(sw, n, 1);
            }
            if (sw->kind == 0x13)
                sw = (Tuple *)t->field_40;
            else
                sw = sw->next;
        }
        return;
    }

    if (t->kind == 0x14) {                      // an EH end marker
        Tuple *q;
        p = Tuple::FindNextLabelOrInstr(t);
        while (p) {
            if (p->opcode != 0x54d)
                break;
            q = p->next;
            t = p;
            while (q && !(q->flags & TUPLE_IS_INSTR) && q->kind != 0x1a)
                q = q->next;
            p = q;
        }
        if (p && ((1u << p->kind) & 0xa0000u)) {
            switch (p->opcode) {
            case 0x548: case 0x549: case 0x54a: case 0x54c: case 0x54e: case 0x54f: case 0x551:
                return;
            default:
                t = p;
            }
        } else {
            if (p && p->kind != 0x1a) {
                t = p->prev;
                p = Tuple::MakeLabel(newlabel());
                Tuple::InsertAfter(t, p);
            }
            Tuple *br = Tuple::MakeBranch(0x54f, 0, p, 0, 0, Tuple::InsertAfter, t);
            br->set_region(t->region);
            return;
        }
    }

    if (t->region == f->root)
        return;
    if (Tuple::HasBranchLabel(t)) {
        p = RgnLabelTargetInstr(((tagSYM *)t->src->sym)->label);
        if (p && RgnIs1ContainedBy2(p->region, t->region))
            return;
    }
    {
        tagREGION *rg = t->region;
        if (t->kind == 0x11 &&
            ((t->field_3c == 0 && t->opcode != 0x54d && !BR_MACH_LIVE(t->opcode)) ||
             ((t->field_3c != 0 || t->opcode == 0x54d || BR_MACH_LIVE(t->opcode)) &&
              (t->condition & 0x1f) == 0))) {
            if (rg->kind != 8) {
                RgnAddErrorTargets(t);
                t->opcode = MapOpcode(0x54f);
            } else {
                t->opcode = MapOpcode(0x548);
            }
            t->flags |= 8;
            return;
        }
    }
    {
        Tuple *n = Tuple::MakeLabel(newlabel());
        Tuple::InsertAfter(t, n);
        Tuple *br = Tuple::MakeBranch(0x54f, 0, ((tagSYM *)t->src->sym)->label, 0, 0,
                                      Tuple::InsertAfter, t);
        br->set_region(t->region);
        RgnAddErrorTargets(br);
        Tuple::InvertCBranch(t);
        Tuple::ReplaceBranchTarget(t, n, 0);
    }
}
