struct tagDAGNODE {
    int field_0;
    int field_4;
    void *successors;
    void *predecessors;
    tagDAGNODE *next;          // 0x10
    tagDAGNODE *prev;          // 0x14
};

struct tagFGDAGGRAPH {
    int field_0;
    int field_4;
    tagDAGNODE *head;          // 0x8
    tagDAGNODE *tail;          // 0xc
};

// @ 0x100b8c30 forced 0,1,3,2
void __fastcall FgDagAddToReadyList(tagFGDAGGRAPH *graph, tagDAGNODE *node)
{
    if (graph->head == 0) {
        node->prev = 0;
        graph->head = node;
    } else {
        graph->tail->next = node;
        node->prev = graph->tail;
    }
    node->next = 0;
    graph->tail = node;
}

// @ 0x101a0540 forced 0,1,3,4,5,6,2
void __fastcall FgDagRemoveFromReadyList(tagFGDAGGRAPH *graph, tagDAGNODE *node)
{
    if (graph->head == node)
        graph->head = node->next;
    else
        node->prev->next = node->next;
    if (graph->tail == node)
        graph->tail = node->prev;
    else
        node->next->prev = node->prev;
}
