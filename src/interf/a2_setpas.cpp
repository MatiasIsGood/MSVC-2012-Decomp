// interf.obj: PAS index numbers for the tuples of a WPA phase.
#include "internal.h"

enum WPA_PHASE { WPAP_BEGIN };

Tuple *__fastcall EhFuncletTuples(Tuple *t);
void __fastcall WpaBUEnterTupList(Tuple *t, WPA_PHASE phase);

// @ 0x10098ec0 forced 0,12,11,14,15,1,2,3,4,8,9,10,5,7,6,16,13
void __fastcall ItfWPASetPasIndexTupList(Tuple *list, WPA_PHASE phase)
{
    for (Tuple *t = list; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        switch (t->opcode) {
        case 0x555:
            ItfWPASetPasIndexTupList((Tuple *)t->field_3c, phase);
            break;
        case 0x579:
            WpaBUEnterTupList(EhFuncletTuples(t), phase);
            break;
        default: {
            // Mark every indirect operand, destinations before sources.
            Tuple *leaf = t->dst;
            int pass = 0;
            for (;;) {
                while (leaf) {
                    if (leaf->kind == 6)
                        leaf->field_28 = 1;
                    leaf = leaf->next;
                }
                if (pass++)
                    break;
                leaf = t->src;
                if (!leaf)
                    break;
            }
        }
        }
    }
}
