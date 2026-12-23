// One round of the late flow optimisations over the blocks of a function
// (fgopt.obj).

struct tagBLOCK;
struct tagFGDAGGRAPH;

struct tagFLOWGRAPH {
    tagBLOCK *first;        // 0x00
    tagBLOCK *last;         // 0x04
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;    // 0x08
};

struct tagBLOCK {
    tagBLOCK *next;         // 0x00
    tagBLOCK *field_4;      // 0x04
    char field_8[0x14];
    tagBLOCK *field_1c;     // 0x1c
    tagBLOCK *field_20;     // 0x20
};

enum FG_MERGE_ENUM { FG_MERGE_NONE = 0 };

// @ 0x100b3600 open 3% partial: the block chain bounds only; the late flow optimisation loop body is not reconstructed
int __fastcall FgDoLateFlowOptsOnce(tagFUNC *f, FG_MERGE_ENUM merge, tagFGDAGGRAPH *graph,
                                    tagFGDAGGRAPH *graph2, int *changed)
{
    tagBLOCK *end = f->graph->last->field_20;
    tagBLOCK *block = f->graph->first->field_1c->field_4;
    int result = 0;

    if (block == end)
        return 0;
    for (; block != end; block = block->next) {
        if (block->field_20 == 0)
            continue;
        result++;
    }
    *changed = result;
    return result;
}

