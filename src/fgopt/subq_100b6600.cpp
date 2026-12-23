// Flow-graph optimisations on one function (fgopt.obj).

struct tagBLOCK;
struct tagFLOWGRAPH {
    tagBLOCK *first;        // 0x00
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;    // 0x08
};

struct tagBLOCK {
    tagBLOCK *next;         // 0x00
    char field_4[8];
    void *field_c;          // 0x0c
};

// @ 0x100b6600 open 3% partial: the block walk entry only; the flow optimisation passes are not reconstructed
int __fastcall FgFlowOpts(tagFUNC *f)
{
    tagBLOCK *block = f->graph->first->next;
    int changed = 0;

    if (!block)
        return 0;
    for (; block; block = block->next) {
        tagBLOCK *next = block->next;
        if (!next)
            break;
        if (!block->field_c)
            continue;
        changed++;
    }
    return changed;
}

