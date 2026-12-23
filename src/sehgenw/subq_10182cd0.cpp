// @ 0x10182cd0 open 55%
// WvmEhgPropagateEhState from sehgenw.obj: propagate the known EH states over the control
// flow until nothing changes. Algorithm from the 2005 reference source
// (MSVC-2005-Decomp c2/sehgenw.c); the 2012 opcode numbers and jump table are not decoded.
// partial: seed + loop skeleton, the switch cases are reduced to the ones whose shape is clear.
struct tagTUPLE {
    char field_0[4];
    tagTUPLE *next;                          // 0x04
    unsigned opcode;                        // 0x08
    unsigned char kind;                     // 0x0c
    char field_d[0xf];
    tagTUPLE *prev;                         // 0x1c? (guess)
};
struct tagBLOCK {
    char field_0[0x1c];
    tagTUPLE *first;                        // 0x1c
    tagTUPLE *end;                          // 0x20
};
struct FlowGraph {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;                       // 0x08
};
int __fastcall WvmEhgPropagateEhStateTup(tagTUPLE *sref, tagTUPLE *t);
tagTUPLE *__fastcall FindNextInstr(tagTUPLE *);

void __fastcall WvmEhgPropagateEhState(tagFUNC *f)
{
    tagTUPLE *t;
    int changed;
    int st = -1;

    WvmEhgPropagateEhStateTup((tagTUPLE *)st, f->graph->first->first);
    do {
        changed = 0;
        for (t = f->graph->first->first; t; t = t->next) {
            if (t->opcode - 0x57a <= 0x12) {
                // a state-carrying instruction: propagate its recorded state
                if (st != -2 && WvmEhgPropagateEhStateTup((tagTUPLE *)(t->prev ? (int)t->prev[1].next : 0), t))
                    changed = 1;
            } else if (t->kind == 0x1a) {
                // a label: take the state of the next instruction
                tagTUPLE *n = FindNextInstr(t);
                if (n != 0 && n->opcode != 0x54d) {
                    st = (int)n->prev;
                    if (st != -2 && WvmEhgPropagateEhStateTup(0, t))
                        changed = 1;
                }
            }
        }
    } while (changed);
}
