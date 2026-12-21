// build: /Ob1
#include "tuple.h"

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x35];
    unsigned char labelKind;
    char field_36;
    Tuple *label;
    unsigned field_3b;
    int branchCount;
};
#pragma pack(pop)

extern __declspec(thread) tagFUNC *tls_dccc;
extern const unsigned short g_1002ba08[];
__declspec(noreturn) void assert(const unsigned short *, int);
void EhFreeLabel(tagSYMBOL *);
void free_seh_label(tagFUNC *, tagSYMBOL *);
tagSYMBOL *newlabel();

// @ 0x1019f0f0 forced 0,1,2,5,3/4
void Tuple::RemoveNBRefLabel(Tuple *label)
{
    tagSYMBOL *sym = (tagSYMBOL *)label->field_2c;
    switch (sym->labelKind) {
    case 'G': return;
    case 'S': free_seh_label(tls_dccc, sym); break;
    case 'V': EhFreeLabel(sym); break;
    }
}

// @ 0x1019b110 forced 0,1,2,3,4,6/5
Tuple *Tuple::GetCopiedLabel(Tuple *label, Tuple *first, Tuple *copy)
{
    while (first != label && first) {
        first = first->next;
        copy = copy->next;
    }
    if (copy->kind != KIND_LABEL)
        assert(g_1002ba08, 0x9b7);
    return copy;
}

// @ 0x10181300 forced 0,1,4,5,7,6,2,3; frame align pad
Tuple *Tuple::FindOrMakeAnAdjacentLabel(Tuple *t)
{
    Tuple *label = (t->flags & TUPLE_IS_INSTR) ? t->next : t;
    while (label->kind == KIND_BLOCK)
        label = label->next;
    if (label->kind != KIND_LABEL) {
        label = MakeLabel(newlabel());
        InsertAfter(t, label);
    }
    return label;
}

// Branch-list entries use the type and field_14 slots for the branch and
// the tail pointer. Only the head carries the tail.
struct BranchRef {
    void *vtable;
    BranchRef *next;
    char field_8[8];
    Tuple *branch;
    BranchRef *tail;
};

// @ 0x10048b10 open 90% regalloc: label stays in esi and branch in edi instead of edi and edx
void Tuple::RemoveFromBranchList(Tuple *label, Tuple *branch)
{
    BranchRef *head = (BranchRef *)label->src;
    BranchRef *removed;
    if (head->branch == branch) {
        removed = head;
        label->src = (Tuple *)head->next;
        if (head->next)
            head->next->tail = head->tail;
    } else {
        BranchRef *prev = head;
        while (prev->next->branch != branch)
            prev = prev->next;
        removed = prev->next;
        prev->next = removed->next;
        if (((BranchRef *)label->src)->tail == removed)
            ((BranchRef *)label->src)->tail = prev;
    }
    Free((Tuple *)removed);
    --((tagSYMBOL *)label->field_2c)->branchCount;
}

// @ 0x10048ab0 forced 0,2,3,4,5,6,7,1; frame align pad; conv ?MakeLabelRef@Tuple@@SIPAV1@PAV1@H@Z dead=1
void Tuple::ReplaceBranchTarget(Tuple *branch, Tuple *target, int index)
{
    if (branch->kind != 0x11) {
        ReplaceSwitchCaseTarget(branch, target, index);
        return;
    }
    Tuple *old = branch->src;
    if (old->kind == 4)
        RemoveFromBranchList(((tagSYMBOL *)old->field_24)->label, branch);
    if (target->kind == KIND_LABEL) {
        AddToBranchList(target, branch);
        target = MakeLabelRef(target, 0);
    }
    ReplaceAndUnlinkSrc(branch, old, target);
    Free(old);
}
