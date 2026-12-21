// Give every node of the DAG its static priority before scheduling starts.
struct tagDAGNODE;

struct tagDAGEDGE {
    tagDAGEDGE *field_0;
    tagDAGEDGE *next;
    tagDAGNODE *node;
    tagDAGNODE *field_c;
    int field_10;
    unsigned short field_14;
    unsigned short field_38;
};

struct Tuple {
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int type;
    int field_14;
    Tuple *prev;
};

struct tagDAGNODE {
    tagDAGNODE *next;           // 0, next in the graph
    tagDAGNODE *prev;           // 4, prev in the graph
    tagDAGEDGE *successors;     // 8
    tagDAGEDGE *predecessors;   // c
    tagDAGNODE *field_10;       // 10
    unsigned short field_14;
    unsigned short field_16;
    int field_18;
    Tuple *atom;                // 1c
    int field_20;
    unsigned short count_a;     // 24
    unsigned short field_26;    // 26
    unsigned short count_b;     // 28
    unsigned short field_2a;
    unsigned heuristic;         // 2c
    unsigned priority;          // 30
    unsigned position;          // 34
    unsigned short field_38;    // 38, distance from the end of the graph
    unsigned short field_3a;
    unsigned char field_3c;
    unsigned char field_3d;
    unsigned short func_unit;   // 3e
    unsigned char field_40;     // 40, scheduler flags
};

struct tagDAGGRAPH {
    tagDAGNODE *first;
    tagDAGNODE *last;
};

struct PairingHeuristics {
    short field_0;
    short field_2;
    short field_4;
    short field_6;
    short field_8;
    short field_a;
    short field_c;
};

extern __declspec(thread) PairingHeuristics *tls_1140c;
extern __declspec(thread) int tls_11450;

void __fastcall SchmdFindCBranchDep(tagDAGNODE *first, tagDAGNODE *last);
int __fastcall SchmdDepIsBreakable(tagDAGEDGE *edge);
unsigned __fastcall SchHeurVal(unsigned v, int n);
void __fastcall DagMakeBackwardControlDep(tagDAGNODE *node);

// The compiler uses a shift by a signed count: negative means shift right.
static __forceinline unsigned weighted(unsigned value, int shift)
{
    return shift >= 0 ? value << shift : value >> -shift;
}

// @ 0x100e65c0 open 95% regalloc: conv ?SchmdFindCBranchDep dead=0 + reg:t592=edx match prologue, both loops and all 5 weighted shifts; only _h$1 eax vs ecx reload and add edi, eax swap remain before layout
void __fastcall SchComputeStaticPriority(tagDAGGRAPH *g)
{
    tagDAGNODE *first = g->first;
    tagDAGNODE *last = g->last;
    SchmdFindCBranchDep(first, last);
    last->field_38 = 0;

    // Count the longest path from each node to the end of the graph.
    for (tagDAGNODE *node = last->prev; node != first->prev; node = node->prev) {
        int best = 0;
        for (tagDAGEDGE *e = node->predecessors; e; e = e->field_0) {
            int d = e->field_c->field_38 + e->field_14;
            if (best < d)
                best = d;
        }
        node->field_38 = (unsigned short)(best + 1);
    }
    first->field_40 |= 1;

    for (tagDAGNODE *node = first; node != last; node = node->next) {
        if (!tls_11450) {
            for (tagDAGEDGE *e = node->predecessors; e; e = e->field_0)
                SchmdDepIsBreakable(e);
        }
        if (node != first && node->count_a == node->count_b)
            DagMakeBackwardControlDep(node);
        if (node->field_40 & 1) {
            for (tagDAGEDGE *e = node->predecessors; e; e = e->field_0) {
                tagDAGNODE *dep = e->field_c;
                if (node->field_38 == dep->field_38 + (e->field_14 + 1))
                    dep->field_40 |= 1;
            }
        }

        unsigned char flags = node->field_40;
        PairingHeuristics *h = tls_1140c;
        unsigned heuristic = weighted((flags >> 1) & 1, h->field_0)
                           + (weighted(node->field_38, h->field_2)
                           + (weighted(flags & 1, h->field_6)
                           + (weighted((flags >> 2) & 1, h->field_a)
                           + weighted(node->field_26, h->field_4))));
        node->heuristic = heuristic;

        Tuple *atom = node->atom;
        if (atom && ((unsigned)atom->type & 0x1f000) == 0x5000)
            node->heuristic = heuristic + SchHeurVal((flags >> 3) & 1, tls_1140c->field_c);
        node->priority = node->heuristic;
    }
}
