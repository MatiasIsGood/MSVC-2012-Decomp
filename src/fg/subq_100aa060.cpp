// Rebuilds the blocks and arcs of the flow graph only (no label coalescing, pragmas ignored).

struct Tuple;
struct tagFUNC;
struct tagFGRAPH;
struct tagBLOCK;

struct Tuple {
    Tuple *prev;              // 0x00
    Tuple *next;              // 0x04
    int opcode;               // 0x08
    unsigned char kind;       // 0x0c
    char field_0d[0x1b];
    tagBLOCK *field_28;       // 0x28
};

struct tagBLOCK {
    tagBLOCK *field_0;        // 0x00
    tagBLOCK *field_4;        // 0x04
    char field_08[0x14];
    Tuple *first;             // 0x1c
    Tuple *end;               // 0x20
    char field_24[0x94];
    int field_b8;             // 0xb8
    char field_bc[2];
    unsigned short field_be;  // 0xbe
    unsigned short field_c0;  // 0xc0
};

struct tagFGRAPH {
    tagBLOCK *first;          // 0x00
    tagBLOCK *last;           // 0x04
    int field_08;             // 0x08
    int field_0c;             // 0x0c
    unsigned field_10;        // 0x10
    unsigned field_14;        // 0x14
    unsigned field_18;        // 0x18
    void *field_1c;           // 0x1c
    void *field_20;           // 0x20
};

struct tagSSR {
    char field_0[0xb2];
};

struct tagCGNODE {
    char field_0[0x34];
};

struct tagFUNC {
    void *entry;              // 0x00
    char field_4[4];
    tagFGRAPH *fg;            // 0x08
    char field_c[0xd8];
    unsigned flags;           // 0xe4
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) char tls_0[];

char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall Free(void *);
void __fastcall FgBuildBasicBlocks(tagFUNC *);
void __fastcall FgAddAllArcs(tagFUNC *);
void __fastcall PogoFgAnnotateFlowGraph(tagFUNC *);

// @ 0x100aa060 open 30% partial: only the tuple-scan/free head, the flow-graph reallocation and the tail (FgBuildBasicBlocks/FgAddAllArcs/pogo annotate) are reconstructed; the per-thread memory-pool release walk is not 30%
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *f, bool flag)
{
    tagBLOCK *last = f->fg->last;
    Tuple *end = last->end;
    Tuple *firstTuple = f->fg->first->first;
    Tuple *t = firstTuple->next;

    while (t != end) {
        Tuple *blk = t;
        t = t->next;
        if (blk->kind == 25) {
            Tuple *prev = blk->prev;
            Tuple *next = blk->next;
            if (next)
                prev->next = next;
            if (prev)
                next->prev = prev;
            blk->prev = 0;
            blk->next = 0;
            Free(blk);
            break;
        }
    }
    if ((f->flags & 0x80000) == 0) {
        tagFGRAPH *fg = (tagFGRAPH *)getmem(3, 0x34);
        fg->first = 0;
        fg->last = 0;
        fg->field_08 = 0;
        fg->field_0c = 0;
        fg->field_10 = 3;
        fg->field_14 = 0xe0;
        fg->field_18 = 0x38;
        fg->field_1c = 0;
        fg->field_20 = 0;
        f->fg = fg;
        tagBLOCK *blocks = (tagBLOCK *)getmem(fg->field_10, fg->field_14);
        blocks->field_4 = fg->last;
        if (fg->first == 0) {
            fg->first = blocks;
            fg->last = blocks;
            blocks->end = end;
            blocks->field_be = 0;
            blocks->field_c0 = 0xffff;
            blocks->first = firstTuple;
            blocks->field_b8 = -1;
            firstTuple->field_28 = blocks;
        }
    }
    *(int *)(tls_0 + 0xdc4c) = 1;
    FgBuildBasicBlocks(f);
    FgAddAllArcs(f);
    if (tls_1073c == 2)
        PogoFgAnnotateFlowGraph(f);
}
