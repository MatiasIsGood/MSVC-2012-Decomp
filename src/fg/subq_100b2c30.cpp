// @ 0x100b2c30 open 59% other: the 2005 body is in the 2005 tree (fg.c 10b26e50) but is written with jumps; this is the jump-free restructure of the same run-merging algorithm (inRun/allPinned/runStart/keep/lastc, FgCantCoalesceLabel, FgCoalesceLabelGroup, pragma opcodes 0x597/0x59f and PogoFlag==1 && 0x5b8), so the block layout around the run end differs from the original's jump-shaped code and the frame is 0x18 vs 0x1c

struct tagLABELSSR {
    char field_0[0x35];
    signed char subcls;            // 0x35
    char field_36[0x11];
    unsigned short flags;          // 0x47
};
class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    unsigned long opcode;          // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char field_f;         // 0x0f
    char field_10[0x1c];
    union { unsigned long field_2c; tagLABELSSR *labelSsr; };  // 0x2c
};
struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    char field_4[0x18];
    Tuple *first;                  // 0x1c
    Tuple *end;                    // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;           // 0x08
};

extern __declspec(thread) int tls_1073c;   // PogoFlag
int __fastcall FgCantCoalesceLabel(Tuple *l);
void __fastcall FgCoalesceLabelGroup(Tuple *a, Tuple *b, Tuple *c);

// Merge runs of adjacent labels into the one worth keeping (user labels first); a label that must stay
// ("pinned") ends the group before it.
void __fastcall FgCoalesceLabels(tagFUNC *f)
{
    int inRun = 0;
    int allPinned = 0;             // the run holds a pinned label
    Tuple *t = f->graph->first->first->next;
    Tuple *runStart = 0;
    Tuple *keep = 0;               // the label the run is merged into
    Tuple *lastc = 0;              // last label of the run so far

    for (;;) {
        Tuple *cur = t;
        Tuple *prevLast = lastc;
        if (cur == 0)
            return;
        t = cur->next;
        if (cur->kind == 0x16) {    // pragma
            unsigned long op = cur->opcode;
            if (!(op == 0x597 || op == 0x59f || (tls_1073c == 1 && op == 0x5b8)))
                continue;
        } else if (cur->kind != 0x1a) {
            // not a label: end the run
            if (inRun) {
                if (prevLast)
                    FgCoalesceLabelGroup(runStart, keep, prevLast);
                inRun = 0;
            }
            continue;
        }
        if (inRun) {
            int cant = FgCantCoalesceLabel(cur);
            tagLABELSSR *ssr = cur->labelSsr;
            if ((ssr->flags & 1) && !(keep->labelSsr->flags & 1))
                keep = cur;
            lastc = cur;
            if (cant || ssr->subcls == 'Z' || ssr->subcls == 0) {
                if (!allPinned || !cant) {
                    allPinned = 1;
                    keep = cur;
                } else {
                    if (prevLast)
                        FgCoalesceLabelGroup(runStart, keep, prevLast);
                    lastc = 0;
                    runStart = cur;
                    keep = cur;
                }
            }
        } else {
            int cant = FgCantCoalesceLabel(cur);
            inRun = 1;
            lastc = 0;
            runStart = cur;
            keep = cur;
            allPinned = cant || cur->labelSsr->subcls == 'Z' || cur->labelSsr->subcls == 0;
        }
    }
}
