// Redirects an arc to a new block: rewrites the branch that reaches the old
// destination (or breaks the fall-through and inserts a jump).
struct tagFUNC;

class Tuple {
public:
    char pad_00[0x0c];
    unsigned char kind;     // 0x0c
    char pad_0d[0x0b];
    Tuple *prev;            // 0x18
    static Tuple *__fastcall FindNextBB(Tuple *t, unsigned char kind);
    static Tuple *__fastcall FindPrevInstrBB(Tuple *t);
    static void __fastcall ReplaceBranchTarget(Tuple *branch, Tuple *label, int flag);
};

struct tagARC {
    char pad_00[8];
    struct tagBLOCK *source;        // 0x08
    struct tagBLOCK *destination;   // 0x0c
};

struct tagGRAPHNODE {
    tagARC *succs;
};

struct tagBLOCK {
    tagGRAPHNODE n;         // 0x00
    char pad_04[0x14];
    int flags;              // 0x18
    Tuple *marker;          // 0x1c
    Tuple *last;            // 0x20
};

struct tagSYMBOL;

Tuple *__fastcall FgIsTransferTarget(Tuple *t, Tuple *lbl);
tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall FgMakeLabelInBlock(tagSYMBOL *sym, tagBLOCK *b);
tagBLOCK *__fastcall FgBreakFallThrough(tagBLOCK *, tagBLOCK *, Tuple *, tagFUNC *);
void __fastcall FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);

// @ 0x10044c30 open 87%
void __fastcall PtInlRedirect(tagFUNC *f, tagARC *e, tagBLOCK *nb)
{
    Tuple *t = Tuple::FindNextBB(e->destination->marker, 0x1a);
    if (t) {
        Tuple *p = Tuple::FindPrevInstrBB(e->source->last);
        Tuple *br = 0;
        if (p && ((1 << p->kind) & 0xa0000))
            br = FgIsTransferTarget(p, t);
        if (!br && e->source->n.succs != (tagARC *)&nb->n) {
            tagBLOCK *ft = FgBreakFallThrough(e->source, e->destination, e->source->last->prev, f);
            if (e->source->flags & 1)
                ft->flags |= 1;
            if (e->source->flags & 2)
                ft->flags |= 2;
            br = FgIsTransferTarget(Tuple::FindPrevInstrBB(ft->last), t);
        }
        if (br) {
            Tuple *label = Tuple::FindNextBB(nb->marker, 0x1a);
            if (!label)
                label = FgMakeLabelInBlock(newlabel(), nb);
            Tuple::ReplaceBranchTarget(br, label, 1);
        }
    }
    FgChangeSink(e, nb, f);
}
