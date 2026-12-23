// @ 0x10065550 open 66% regalloc: the 2005 source's walk is reproduced with the 2012 offsets (block number 0xb8, loop 0xac, TLS tables 0xdc70/0xdc74), but the single-successor chain test and the register choices still differ; the arc/dst field offsets are not pinned down yet.
// WGIdentifyBackArcs: for every loop entry block, walk back over its predecessors
// and mark the arcs from blocks numbered at or after the header, plus the chain of
// single-successor/single-predecessor blocks, as back arcs of the header's loop
// (fgweight.obj). A header with no back arc is not a loop entry.
struct tagLOOP;
struct ARC;

struct tagBLOCK {
    tagBLOCK *next;                 // 0x0
    tagBLOCK *prev;                 // 0x4
    struct ARC *preds;              // 0x8
    char field_c[0xa0];
    tagLOOP *loop;                  // 0xac
    char field_b0[8];
    int number;                     // 0xb8
};

struct ARC {
    char field_0[4];
    ARC *next_pred;                 // 0x4
    tagBLOCK *src;                  // 0x8
    char field_c[0x18];
    int number;                     // 0x24
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x0
    tagBLOCK *last;                 // 0x4
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;            // 0x8
};

extern __declspec(thread) char tls_dc70[];       // LoopEntryBlock
extern __declspec(thread) tagLOOP *tls_dc74[];    // LoopBackArc

void __fastcall WGIdentifyBackArcs(tagFUNC *f)
{
    for (tagBLOCK *b = f->graph->first; b; b = b->next) {
        int num = b->number;
        if (tls_dc70[num] != 0) {
            tagBLOCK *cur = b;
            int found = 0;
            do {
                for (ARC *a = cur->preds; a; a = a->next_pred) {
                    if (a->src->number >= b->number) {
                        ARC *p = a;
                        tls_dc74[a->number] = b->loop;
                        found = 1;
                        while (p->src->preds != 0 && p->src->preds->next_pred == 0) {
                            tls_dc74[p->number] = b->loop;
                            p = (ARC *)p->src->preds;
                            if (p == a)
                                break;
                        }
                    }
                }
                if (found)
                    break;
                cur = cur->prev;
            } while (cur != 0 && cur->loop == b->loop);
            if (found == 0)
                tls_dc70[num] = 0;
        }
    }
}
