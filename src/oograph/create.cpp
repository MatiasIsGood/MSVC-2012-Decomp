struct tagGRAPHNODE { char field_0[0x20]; unsigned token; };
struct tagOOHASH;
struct tagGRAPH {
    tagGRAPHNODE *first, *last;
    unsigned nodes, edges, pool, nodeSize, edgeSize;
    void *freeNodes, *freeEdges;
    char field_24[0x10];
    tagGRAPHNODE *root;
    tagOOHASH *hash;
};
struct tagOOHASH {
    tagGRAPHNODE *buckets[1000];
    tagGRAPH *graph;
};
char *getmem(unsigned, unsigned);
tagGRAPHNODE *GrAllocNode(tagGRAPH *);
tagGRAPHNODE *GrInsertNode(tagGRAPH *, tagGRAPHNODE *);

// @ 0x1013dae0 exact
tagOOHASH *ooCreateGraph(int)
{
    tagGRAPH *graph = (tagGRAPH *)getmem(4, sizeof(tagGRAPH));
    graph->first = 0;
    graph->last = 0;
    graph->nodes = 0;
    graph->edges = 0;
    graph->pool = 4;
    graph->nodeSize = 0x38;
    graph->edgeSize = 0x10;
    graph->freeNodes = 0;
    graph->freeEdges = 0;
    tagOOHASH *hash = (tagOOHASH *)getmem(4, sizeof(tagOOHASH));
    for (unsigned i = 0; i < 1000; ++i)
        hash->buckets[i] = 0;
    graph->hash = hash;
    hash->graph = graph;
    tagGRAPHNODE *root = GrAllocNode(graph);
    GrInsertNode(graph, root);
    graph->root = root;
    root->token = 0;
    return hash;
}
