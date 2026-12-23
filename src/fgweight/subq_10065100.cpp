// @ 0x10065100 open 34%
// WGWeightFG: three passes over the blocks assigning execution counts. A block
// whose predecessors are all known gets their count (a loop header x10 plus the
// counts of its exits), split evenly over arcs without a count; whatever is still
// unknown after the third pass gets the entry count.

struct tagBLOCK;
struct tagARC;
struct tagLOOP;

struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    tagARC *preds;              // 0x04
    char field_8[4];
    tagARC *succs;              // 0x0c
    char field_10[0x9c];
    tagLOOP *loop;              // 0xac
    char field_b0[8];
    unsigned number;            // 0xb8
    unsigned char hasCount;     // 0xbc
    char field_bd[0x13];
    __int64 count;              // 0xd0
};
struct tagARC {
    tagARC *next;               // 0x00
    char field_4[0x14];
    __int64 count;              // 0x18
    unsigned char countValid;   // 0x20
    char field_21[3];
    unsigned number;            // 0x24
};
struct tagLOOP {
    char field_0[0x4c];
    unsigned char flags;        // 0x4c
};
struct WGEXITARC { WGEXITARC *next; tagARC *arc; int last; };
struct WGEXITS { WGEXITS *next; tagLOOP *loop; WGEXITARC *list; };

struct tagFLOWGRAPH {
    tagBLOCK *first;            // 0x00
    tagBLOCK *last;             // 0x04
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *fg;           // 0x08
};
struct ThreadState {
    char field_0[0xdc70];
    unsigned char *loopEntryBlock;   // 0xdc70
    unsigned *loopExit;              // 0xdc74
};
extern __declspec(thread) ThreadState tls_0;
extern WGEXITS *LoopExits;
extern int PogoMasterFlag;

enum { WG_COUNT0 = 0x5f5e100 };

tagLOOP *__fastcall WGFindLoop(tagLOOP *loop);
void __fastcall FgTakenNotTaken(tagARC *a, __int64 *taken, __int64 *notTaken);
__int64 __fastcall alldiv(__int64 a, __int64 b);
__int64 __fastcall allmul(__int64 a, __int64 b);

void __fastcall WGWeightFG(struct tagFUNC *f, int zerotrip)
{
    tagBLOCK *b;
    tagARC *a;
    tagARC *ea;
    __int64 total;
    int unknownIn = 0;
    int pass;
    WGEXITS *ex;

    for (b = f->fg->first; b; b = b->next) {
        b->hasCount = 0;
        for (a = b->succs; a; a = a->next)
            a->countValid = 0;
    }
    b = f->fg->first;
    b->hasCount = 1;
    b->count = WG_COUNT0;
    ea = b->succs;
    ea->count = WG_COUNT0;
    ea->countValid = 1;

    pass = 0;
    for (;;) {
        if (pass >= 3) {
            if (!unknownIn)
                break;
            for (b = f->fg->first; b; b = b->next) {
                if (b->hasCount == 0) {
                    b->hasCount = 1;
                    b->count = WG_COUNT0;
                }
                for (a = b->succs; a; a = a->next)
                    if (a->countValid == 0) {
                        a->countValid = 1;
                        a->count = WG_COUNT0;
                    }
            }
            break;
        }
        pass++;
        unknownIn = 0;
        for (b = f->fg->first; b; b = b->next) {
            total = 0;
            ex = 0;
            for (a = b->preds; a; a = a->next) {
                if (a->countValid)
                    total += a->count;
                else
                    unknownIn = 1;
            }
            if (tls_0.loopEntryBlock[b->number] != 0) {
                for (ex = LoopExits; ex != 0; ex = ex->next)
                    if (ex->loop == b->loop)
                        break;
                if (ex != 0 && (b->loop->flags & 1) == 0) {
                    __int64 rest = total;
                    unsigned nx = 0;
                    for (WGEXITARC *x = ex->list; x; x = x->next) {
                        if (x->last != 0) {
                            if (x->arc->countValid)
                                rest -= x->arc->count;
                        } else {
                            if (x->arc->countValid == 0)
                                nx++;
                        }
                    }
                    (void)nx;
                }
            } else {
                total += total;
            }
            if (b->hasCount == 0) {
                if (zerotrip) {
                    if (tls_0.loopExit[b->number] == 0) {
                        __int64 taken, notTaken;
                        FgTakenNotTaken(b->succs, &taken, &notTaken);
                        b->count = total;
                        b->hasCount = 1;
                    }
                }
            }
            b->count = total;
            b->hasCount = 1;
        }
    }
}

