// Building and removing dependence edges in the scheduling DAG.
// build: ltcg
struct tagDAGEDGE;

struct tagDAGNODE {
    char fill_0[8];                      // 0 .. 7
    tagDAGEDGE *predecessors;            // 8
    char fill_c[0x34];                   // 0xc .. 0x3f
    unsigned char flags;                 // 0x40
};

struct tagDAGEDGE {
    int field_0;
    tagDAGEDGE *next;                    // 4
    tagDAGNODE *node;                    // 8
    int field_c;                         // 0xc .. 0xf
    unsigned mode;                       // 0x10
};

tagDAGEDGE *__fastcall DagBackwardDep(tagDAGNODE *on, tagDAGNODE *node);
tagDAGEDGE *__fastcall DagMakeDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode);

// Add a dependence if it is not already there, merging the modes when it is.
// @ 0x100e4dc0 forced 0,2,3,1; frame align pad
tagDAGEDGE *__fastcall DagMakeOrUpdateDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode)
{
    tagDAGEDGE *e = DagBackwardDep(on, node);
    if (e) {
        e->mode |= mode;
        return e;
    }
    return DagMakeDep(on, node, mode);
}

// The edge of `node` that comes from `on`, if there is one.
tagDAGEDGE *__fastcall DagBackwardDep(tagDAGNODE *on, tagDAGNODE *node)
{
    tagDAGEDGE *e;
    for (e = node->predecessors; e; e = e->next) {
        if (e->node == on)
            break;
    }
    return e;
}
