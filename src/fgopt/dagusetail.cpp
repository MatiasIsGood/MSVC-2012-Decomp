// Remove incoming edges and append newly exposed tails to the ready list.
struct tagDAGNODE;
struct tagGRAPH;
struct tagFGDAGGRAPH {
    char pad_0[8];
    tagDAGNODE *first;
    tagDAGNODE *last;
};
struct tagGRAPHEDGE {
    int field_0;
    tagGRAPHEDGE *next;
    tagDAGNODE *from;
    tagDAGNODE *to;
};
struct tagDAGNODE {
    char pad_0[8];
    tagGRAPHEDGE *edges;
    char pad_c[4];
    tagDAGNODE *next;
    tagDAGNODE *prev;
    char pad_18[4];
    class Tuple *atom;
    char pad_20[4];
    unsigned short incoming;
    unsigned short outgoing;
};
void __fastcall GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);

// @ 0x100b7150 forced 0,1,2,3,5,6,8,9,10,11,7,4
void __fastcall FgDagUseTailNode(tagFGDAGGRAPH *graph, tagDAGNODE *node)
{
    tagGRAPHEDGE *edge = node->edges;
    while (edge) {
        tagDAGNODE *from = edge->from;
        tagGRAPHEDGE *next = edge->next;
        --from->outgoing;
        --edge->to->incoming;
        GrDeleteEdge((tagGRAPH *)graph, edge);
        if (!from->outgoing) {
            if (!from->atom) {
                FgDagUseTailNode(graph, from);
            } else {
                if (!graph->first) {
                    from->prev = 0;
                    graph->first = from;
                } else {
                    graph->last->next = from;
                    from->prev = graph->last;
                }
                from->next = 0;
                graph->last = from;
            }
        }
        edge = next;
    }
}
