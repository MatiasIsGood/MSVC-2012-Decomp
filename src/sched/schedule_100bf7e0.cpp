// The top-level scheduler: build a DAG for the function, schedule it, then
// splice the new instruction order back into the tuple chain.
class Tuple {
public:
    void *vtable;
    Tuple *next;                // 4
    int opcode;                 // 8
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int type;
    int field_14;
    Tuple *prev;                // 18
    int field_1c;
    unsigned short field_20;    // 20, source line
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
    unsigned long field_48;     // 48
};

struct tagDAGGRAPH;
struct InlinedFrame;
enum tagMEMPOOL { MEMPOOL_SCHED = 8 };

struct tagLINERANGE {
    int field_0;
    int field_4;
    unsigned long field_8;
    int field_c;
    unsigned long field_10;
};

struct SchedTls {
    char pad_0[0xdcc4];
    tagFUNC *func;              // dccc - 8
    char pad_dcc8[0x11408 - 0xdcc8];
    tagDAGGRAPH *graph;         // 11410 - 8
    Tuple *blockHead;           // 11414 - 8
    Tuple *blockTail;           // 11418 - 8
    Tuple *schedTail;           // 1141c - 8
    char pad_11418[0x11448 - 0x11418];
    int beforeRegalloc;         // 11450 - 8
};
extern __declspec(thread) SchedTls tls_8;

int __fastcall SchmdFuncNeedSchedule(tagFUNC *func, int flag);
tagDAGGRAPH *__fastcall DagCreateGraph();
void __fastcall SchmdInitialize();
void __fastcall SchmdAdjustProEpi(tagFUNC *func);
void __fastcall DagInitializeGraph(tagDAGGRAPH *g, int flag);
void __fastcall DagBuildGraph(tagDAGGRAPH *g, Tuple *start, Tuple *end);
void __fastcall SchComputeStaticPriority(tagDAGGRAPH *g);
void __fastcall SchSchedGraph(tagDAGGRAPH *g);
tagLINERANGE *__fastcall LinVirtualToLineRange(unsigned long line);
Tuple *__fastcall SchBlockTail(Tuple *t);
int __fastcall SchNeedSchedule(Tuple *first, Tuple *last);
InlinedFrame *__fastcall TupGetInlinedFrame(Tuple *t);
void __fastcall SchmdRestoreProEpi(tagFUNC *func);
void __fastcall freemem(tagMEMPOOL pool);

// @ 0x100bf7e0 open 90% layout: whole body reconstructed; remaining diffs are cmp ebx, ebx cold guard (0x102d3ab5) and layout
void __fastcall Schedule(tagFUNC *func, int flag)
{
    if (!SchmdFuncNeedSchedule(func, flag))
        return;

    tls_8.beforeRegalloc = 0;
    tls_8.graph = DagCreateGraph();
    SchmdInitialize();
    SchmdAdjustProEpi(func);

    Tuple *t = func->blocks->first->first;
    while (1) {
        tls_8.schedTail = t;
        if (t->opcode == 0x595)
            break;
        t = t->next;
    }

    Tuple *cur = t->next;
    while (cur->opcode != 0x593) {
        Tuple *head = cur;
        tls_8.blockHead = head;
        if (head != cur) {
            tls_8.schedTail->next = cur;
            cur->prev = tls_8.schedTail;
            tls_8.schedTail = tls_8.blockHead->prev;
        }
        tls_8.blockTail = SchBlockTail(tls_8.blockHead);
        if (!tls_8.blockTail) {
            cur = tls_8.blockHead;
            continue;
        }
        Tuple *nextBlock = tls_8.blockTail->next;
        if (SchNeedSchedule(tls_8.blockHead, tls_8.blockTail)) {
            DagInitializeGraph(tls_8.graph, 1);
            Tuple *prevTail = tls_8.schedTail;
            DagBuildGraph(tls_8.graph, tls_8.blockHead, tls_8.blockTail);
            SchComputeStaticPriority(tls_8.graph);
            SchSchedGraph(tls_8.graph);

            int firstLine = 1;
            tls_8.schedTail->next = 0;
            for (Tuple *p = prevTail->next; p; p = p->next) {
                unsigned long line = p->field_20 + tls_8.func->field_48;
                tagLINERANGE *range = LinVirtualToLineRange(line);
                if (!range || range->field_10 - range->field_8 + line != 0xfeefee) {
                    Tuple *donor = 0;
                    if (firstLine) {
                        firstLine = 0;
                        if (p->field_20 < p->prev->field_20) {
                            donor = p->next;
                            while (donor && donor->field_20 == 0)
                                donor = donor->next;
                            if (!donor)
                                continue;
                        }
                    } else {
                        if (p->field_20 < p->prev->field_20)
                            donor = p->prev;
                    }
                    if (donor) {
                        InlinedFrame *a = TupGetInlinedFrame(donor);
                        if (TupGetInlinedFrame(p) == a)
                            p->field_20 = donor->field_20;
                    }
                }
            }
        } else {
            tls_8.schedTail->next = tls_8.blockHead;
            tls_8.blockHead->prev = tls_8.schedTail;
            tls_8.schedTail = tls_8.blockTail;
        }
        cur = nextBlock;
    }

    tls_8.schedTail->next = cur;
    cur->prev = tls_8.schedTail;
    SchmdRestoreProEpi(func);
    freemem(MEMPOOL_SCHED);
}
