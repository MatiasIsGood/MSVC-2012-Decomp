#include "fleet/pogo_s021.h"

void __fastcall PogoTupRemoveBranch(Tuple *t);
void __fastcall PogoTupRemoveCall(Tuple *t);
void __fastcall PogoTupRemoveProbe(Tuple *t);

// @ 0x10207a40 exact
void __fastcall PogoTupRemove(Tuple *t)
{
    if (!(t->flags & TUPLE_IS_INSTR))
        return;
    PogoProbeData *p = (PogoProbeData *)t->field_28;
    if (!p)
        return;
    // The probe kind is compared in place twice; it is not loaded into a register.
    if (*(volatile int *)((char *)p + 4) == 0x13)
        PogoTupRemoveBranch(t);
    else if (*(volatile int *)((char *)p + 4) == 0x12)
        PogoTupRemoveCall(t);
    else if (t->kind == 0x14 && t->opcode == 0x58f)
        PogoTupRemoveProbe(t);
    t->field_28 = 0;
}

struct ArgSymbol {
    char field_0[0x18];
    Tuple *definition;
};

// Remove a call tuple and its argument tuples from the profile data.
// @ 0x10207ce0 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void __fastcall PogoTupRemoveCallAndArgs(Tuple *t)
{
    Tuple *arg = t->src->next;
    while (arg) {
        unsigned mask = (1u << arg->kind) & 6;
        __assume(mask <= 6); // Keep the full-width and before branching.
        // The original advances only on the symbol path.
        if (mask) {
            Tuple::Remove(((ArgSymbol *)arg->field_24)->definition, 0);
            arg = arg->next;
        }
    }
    Tuple::Remove(t, 0);
}

// Whether a symbol might be inlined at its entry point.
// @ 0x102055c0 open other: the original uses lea ecx,[ecx+0x50] for the nested this, the build uses add ecx,0x50
int __fastcall PogoMightInline(tagSYMBOL *sym)
{
    if (InlMightInlineEntry(sym, 0) && !(sym->field_20 & 0x80)) {
        if (sym->field_34 != 4 || !(sym->field_3b & 0x8000) ||
            !sym->bui->get_ipIsNoReturn())
            return 1;
    }
    return 0;
}
