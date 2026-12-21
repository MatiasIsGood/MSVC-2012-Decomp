// build: ltcg
#include "tuple.h"

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned num;
};
struct tagNCOLLIFETIME {
    char pad_0[0x14];
    tagNCOLTUPNUMLIST *defs;
};
struct tagNCOLLOAD {
    char pad_0[0x14];
    unsigned pos;
    int field_18;
    unsigned char flags;
};
extern __declspec(thread) Tuple **tls_f654;
int NColPointReachesPoint(unsigned, unsigned);
int NColInterveningDef(unsigned, unsigned, tagNCOLTUPNUMLIST *);

// The result is a single reaching definition, or zero. The optional list may
// still hold several definitions with matching opcodes and equivalent sources.
// @ 0x100c9ee0 open 93% regalloc: the build keeps the multiple flag in esi and spills the list node. The original keeps the node in ebx and the output base in esi.
unsigned NColUniqueReachingDef(tagNCOLLIFETIME *life, tagNCOLLOAD *load, unsigned *base)
{
    unsigned pos = load->pos;
    unsigned result = 0;
    int multiple = 0;
    Tuple *first = 0;
    unsigned *defs = base;
    if (defs)
        *defs = 0;
    tagNCOLTUPNUMLIST *p = life->defs;
    if (!p)
        return 0;
    do {
        unsigned def = p->num;
        if ((def == pos && (load->flags & 1)) ||
            (NColPointReachesPoint(def, pos) && !NColInterveningDef(def, pos, life->defs))) {
            if (base) {
                Tuple *instr = tls_f654[def];
                if (!first)
                    first = instr;
                else if (first->opcode != instr->opcode ||
                         !Tuple::LeafListsAreEquivalent(first->src, instr->src)) {
                    *base = 0;
                    return 0;
                }
                *defs++ = def;
                *defs = 0;
            }
            if (result)
                multiple = 1;
            result = def;
        }
        p = p->next;
    } while (p);
    return multiple ? 0 : result;
}
