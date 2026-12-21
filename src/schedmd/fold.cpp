// build: /O2
// Which dependence-graph edges can be folded into the instruction that produces their value.
struct tagDAGNODE;
struct tagDAGEDGE {
    int field_0;
    tagDAGEDGE *next;
    tagDAGNODE *node;
    tagDAGNODE *field_c;            // 0xc: the node this edge leaves
};
struct tagDAGNODE {
    tagDAGNODE *field_0;            // 0: the next node on the search chain
    char field_4[0xc - 4];
    tagDAGNODE *field_c;            // 0xc
    char field_10[6];
    unsigned char kind_16;          // 0x16
};

// Walk the chain from `start` looking for a node that leaves `target`; return it (as a truthy edge) when that
// node is one of the three kinds whose result can be folded into its use, else null.
// @ 0x100e5f70 forced 0,6,1,5,7,8,2,3,4~; speed off
tagDAGEDGE *__fastcall SchmdHasFoldableAGI(tagDAGNODE *start, tagDAGNODE *target)
{
    tagDAGNODE *n = start->field_c;
    while (n) {
        if (n->field_c == target) {
            unsigned char kind = n->kind_16 & 0x1f;
            if (kind == 6 || kind == 8 || kind == 0xa)
                return (tagDAGEDGE *)n;
        }
        n = n->field_0;
    }
    return 0;
}
