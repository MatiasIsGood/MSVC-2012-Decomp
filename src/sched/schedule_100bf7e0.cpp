// build: ltcg /Ob1
// The top-level scheduler: cut the function into blocks, build a dependency graph for each, schedule it, then splice
// the new instruction order back into the tuple chain.
class Tuple {
public:
    void *vtable;
    Tuple *next;                // 4
    int opcode;                 // 8
    unsigned char kind;         // c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int type;
    int field_14;
    Tuple *prev;                // 18
    int field_1c;
    unsigned short line;        // 20, source line within the function
};

struct Block {
    char pad[0x1c];
    Tuple *first;               // 1c
};

struct BlockHolder {
    Block *first;               // 0
};

struct tagFUNC {
    int field_0;
    int field_4;
    BlockHolder *blocks;        // 8
    char rest[0x3c];
    unsigned long firstLine;    // 48
    char pad_4c[0xe4 - 0x4c];
    unsigned flags;             // e4
};

struct tagDAGNODE;
struct tagDAGEDGE;
struct tagDAGGRAPH {
    tagDAGNODE *last, *first;
    int field_8, field_c;
    unsigned pool, nodeSize, edgeSize;
    tagDAGNODE *freeNodes;
    tagDAGEDGE *freeEdges;
};
struct InlinedFrame;
enum tagMEMPOOL { MEMPOOL_SCHED = 8 };

struct tagLINERANGE {
    int field_0;
    int field_4;
    unsigned long firstVirtual; // 8
    int field_c;
    unsigned long firstLine;    // 10
};

struct tagMOD {
    char field_0[0x394];
    unsigned flags;             // 394
};

struct SchedTls {
    char pad_0[0x850];
    tagMOD *module;             // 850
    char pad_854[0xda50 - 0x854];
    int field_da50;             // da50
    int field_da54;             // da54
    char pad_da58[0xdcbc - 0xda58];
    int field_dcbc;             // dcbc, cleared around every pass
    char pad_dcc0[0xdccc - 0xdcc0];
    tagFUNC *func;              // dccc
    char pad_dcd0[0xdcf4 - 0xdcd0];
    int optimize;               // dcf4
    char pad_dcf8[0x1073c - 0xdcf8];
    int profileMode;            // 1073c
    char pad_10740[0x11410 - 0x10740];
    tagDAGGRAPH *graph;         // 11410
    Tuple *blockHead;           // 11414
    Tuple *blockTail;           // 11418
    Tuple *schedTail;           // 1141c
    char pad_11420[0x11450 - 0x11420];
    int preSchedule;            // 11450
};
__declspec(thread) SchedTls tls_0;

typedef void (__fastcall *DagWalkFn)(tagDAGNODE *);
typedef void (__fastcall *DagDepFn)(tagDAGNODE *, tagDAGNODE *, tagDAGEDGE *, unsigned);

char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall SchmdInitialize(tagFUNC *func);
void __fastcall SchmdAdjustProEpi(tagFUNC *func);
void __fastcall DagInitializeGraph(tagDAGGRAPH *g, int flag);
void __fastcall DagBuildGraph(tagDAGGRAPH *g, Tuple *start, Tuple *end);
void __fastcall SchComputeStaticPriority(tagDAGGRAPH *g);
void __fastcall SchSchedGraph(tagDAGGRAPH *g);
tagLINERANGE *__fastcall LinVirtualToLineRange(unsigned long line);
int __fastcall SchNeedSchedule(Tuple *first, Tuple *last);
InlinedFrame *__fastcall TupGetInlinedFrame(Tuple *t);
void __fastcall SchmdRestoreProEpi(tagFUNC *func);
void __fastcall freemem(tagMEMPOOL pool);
void __fastcall MscClean(tagFUNC *func);
void __fastcall LoFinalRunAtEnd(tagFUNC *func);
extern "C" void __fastcall ExitPass(unsigned long code);
extern volatile long AbortInProgress;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// Neither parameter is read, so nothing is passed for the second one of Schedule.
__declspec(noinline) int __fastcall SchmdFuncNeedSchedule(tagFUNC *func, int flag)
{
    return tls_0.profileMode != 1;
}

// Neither callback is read, so Schedule does not load them.
__declspec(noinline) tagDAGGRAPH *__fastcall DagCreateGraph(DagWalkFn walk, DagDepFn dep)
{
    tagDAGGRAPH *g = (tagDAGGRAPH *)getmem(8, 0x38);
    g->last = 0;
    g->first = 0;
    g->field_8 = 0;
    g->field_c = 0;
    g->freeNodes = 0;
    g->freeEdges = 0;
    g->pool = 8;
    g->nodeSize = 0x44;
    g->edgeSize = 0x18;
    tls_0.field_da50 = 0;
    tls_0.field_da54 = 0;
    return g;
}

// SchBlockTail keeps the walked tuple in ecx over this call: the body, which only reads ecx, has to be known.
__declspec(noinline) Tuple *__fastcall SchmdTupEndsSchBlock(Tuple *first)
{
    Tuple *t = first;
    for (int i = 0; i < 2; i++) {
        switch ((unsigned)t->opcode) {
        case 0x1f:
        case 0xe7: case 0xe8: case 0xe9: case 0xea:
        case 0xf2: case 0xfd: case 0x116: case 0x11a:
        case 0x11e: case 0x11f: case 0x120: case 0x121: case 0x122: case 0x123:
        case 0x125: case 0x126: case 0x127: case 0x135: case 0x158: case 0x1a8:
        case 0x1d7: case 0x1d8: case 0x1d9: case 0x1da: case 0x1db: case 0x1dc:
        case 0x204: case 0x205: case 0x207:
        case 0x21f: case 0x220: case 0x221: case 0x222: case 0x223: case 0x224:
        case 0x225: case 0x226: case 0x227: case 0x228: case 0x229: case 0x22a: case 0x22b:
        case 0x22c: case 0x22d: case 0x22e: case 0x22f: case 0x230:
        case 0x286: case 0x28e: case 0x29a:
        case 0x2a7: case 0x2af: case 0x2b0: case 0x2b1:
        case 0x2c4: case 0x2c5: case 0x2c6: case 0x2c7: case 0x2c8:
        case 0x2c9: case 0x2ca: case 0x2cb: case 0x2cc:
        case 0x4e8: case 0x4e9: case 0x4ea: case 0x4eb: case 0x4ec: case 0x4ed: case 0x4ee:
        case 0x4ef: case 0x4f0: case 0x4f2: case 0x4f3: case 0x577:
            return first;
        default:
            t = t->next;
            break;
        }
    }
    return 0;
}

// Its second parameter is not read, so SchBlockTail does not load it.
__declspec(noinline) Tuple *__fastcall SchmdBlockTailForPreSched(Tuple *start, Tuple *second)
{
    Tuple *tail = 0;
    int count = 0;
    Tuple *t = start;
    while (t) {
        unsigned char kind = t->kind;
        switch (kind) {
        case 0x11:
            return t;
        case 0x16:
            if (t->opcode == 0x599)
                return t->prev;
            break;
        case 0x1a:
            return t;
        }
        if (count >= 0x50) {
            tail = t;
            break;
        }
        t = t->next;
        count++;
    }
    return tail;
}

// The last tuple of the scheduling block that begins at `start`, or null when no block does.
// @ 0x10188910 forced 0,2,3,4,5,6,7,8,9,10,12,13,15,14,19,11,18,1/16,17; reg t205 ecx
__declspec(noinline) Tuple *__fastcall SchBlockTail(Tuple *start)
{
    Tuple *last = 0;
    Tuple *first = start;
    if (start->opcode == 0x597) {
        last = start;
        first = start->next;
    }
    int steps = 0;
    for (Tuple *t = first; t; t = t->next) {
        if (steps > 0x50)
            break;
        Tuple *tail = SchmdTupEndsSchBlock(t);
        if (tail)
            return tail;
        switch (t->kind) {
        case 0x11:
        case 0x13:
        case 0x1a:
            return t;
        case 0x18:
            return last;
        case 0x16:
            if (t->opcode == 0x597)
                return last;
            break;
        }
        last = t;
        steps++;
    }
    if (tls_0.preSchedule && last)
        return SchmdBlockTailForPreSched(first, last);
    return last;
}

// The thread state through a pointer that is known to be good. Schedule tests the block's head and tail this way just
// after it stored them: c2 then forwards the stored register into the compare too late to fold it (cmp ebx, ebx).
static __forceinline SchedTls *SchState()
{
    SchedTls *state = &tls_0;
    __assume(state != 0);
    return state;
}

// @ 0x100bf7e0 forced 0,1,3,2,4,10,11,12,13,20,24,25,27,28,5,7,9,26,14,15,16,17,18,19,21,22,23,29,30/6,8; conv ?SchmdInitialize@@YIXPAUtagFUNC@@@Z dead=0; prio _cur$1 30; spill k1429; reg t580 ecx; reg t582 ecx
void __fastcall Schedule(tagFUNC *func, int flag)
{
    if (!SchmdFuncNeedSchedule(func, flag))
        return;

    tls_0.preSchedule = 0;
    tls_0.graph = DagCreateGraph(0, 0);      // what is passed cannot be seen: neither argument is loaded
    SchmdInitialize(func);
    SchmdAdjustProEpi(func);

    Tuple *t;
    for (t = func->blocks->first->first;; t = t->next) {
        tls_0.schedTail = t;
        if (t->opcode == 0x595)
            break;
    }

    Tuple *cur = t->next;
    while (cur->opcode != 0x593) {
        tls_0.blockHead = cur;
        if (SchState()->blockHead != cur) {
            tls_0.schedTail->next = cur;
            cur->prev = tls_0.schedTail;
            tls_0.schedTail = tls_0.blockHead->prev;
        }
        tls_0.blockTail = SchBlockTail(tls_0.blockHead);
        if (!SchState()->blockTail) {
            cur = tls_0.blockHead;
            continue;
        }
        Tuple *nextBlock = tls_0.blockTail->next;
        if (SchNeedSchedule(tls_0.blockHead, tls_0.blockTail)) {
            DagInitializeGraph(tls_0.graph, 1);
            Tuple *prevTail = tls_0.schedTail;
            DagBuildGraph(tls_0.graph, tls_0.blockHead, tls_0.blockTail);
            SchComputeStaticPriority(tls_0.graph);
            SchSchedGraph(tls_0.graph);

            // The instructions have moved: give each one a line that does not run backwards.
            int firstTuple = 1;
            tls_0.schedTail->next = 0;
            for (Tuple *p = prevTail->next; p; p = p->next) {
                unsigned long line = p->line + tls_0.func->firstLine;
                tagLINERANGE *range = LinVirtualToLineRange(line);
                if (range && range->firstLine - range->firstVirtual + line == 0xfeefee)
                    continue;
                Tuple *donor = 0;
                if (firstTuple) {
                    firstTuple = 0;
                    if (p->line < p->prev->line) {
                        donor = p->next;
                        while (donor && donor->line == 0)
                            donor = donor->next;
                        if (!donor)
                            continue;
                    }
                } else {
                    if (p->line < p->prev->line)
                        donor = p->prev;
                }
                if (donor) {
                    InlinedFrame *a = TupGetInlinedFrame(donor);
                    if (TupGetInlinedFrame(p) == a)
                        p->line = donor->line;
                }
            }
        } else {
            tls_0.schedTail->next = tls_0.blockHead;
            tls_0.blockHead->prev = tls_0.schedTail;
            tls_0.schedTail = tls_0.blockTail;
        }
        cur = nextBlock;
    }

    tls_0.schedTail->next = cur;
    cur->prev = tls_0.schedTail;
    SchmdRestoreProEpi(func);
    freemem(MEMPOOL_SCHED);
}

// The caller of Schedule. It stands last, so that in the linked file a named function follows Schedule and ends it
// before its cold piece. Its own marker is in src/main/emitfunction.cpp.
void __fastcall dop2_PreEncode(tagFUNC *func)
{
    if (tls_0.optimize && !FWvmSafe.value) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.field_dcbc = 0;
        MscClean(func);
        tls_0.field_dcbc = 0;
    }
    if (tls_0.optimize && !FWvmSafe.value && !(func->flags & 0x4000000) && !(tls_0.module->flags & 0x4000000) &&
        !(func->flags & 0xa00000)) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.field_dcbc = 0;
        Schedule(func, 0);              // the second parameter is never read
        tls_0.field_dcbc = 0;
    }
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.field_dcbc = 0;
    LoFinalRunAtEnd(func);
    tls_0.field_dcbc = 0;
}
