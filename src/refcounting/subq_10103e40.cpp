// Fills in the reference-counting instructions of a function's tuples
// (refcounting.obj).

struct tagFUNC;
struct tagSYM;

class Tuple {
public:
    void *vtable;           // 0x00
    Tuple *next;            // 0x04
    int opcode;             // 0x08
    unsigned char kind;     // 0x0c
    unsigned char flags;    // 0x0d
    unsigned char field_e;  // 0x0e
    unsigned char condition;// 0x0f
    unsigned type;          // 0x10
    int field_14;           // 0x14
    Tuple *prev;            // 0x18
    int field_1c;           // 0x1c
    int field_20;           // 0x20
    int field_24;           // 0x24
    int field_28;           // 0x28
    int field_2c;           // 0x2c
    Tuple *src;             // 0x30
    Tuple *dst;             // 0x34
    int field_38;           // 0x38
    int field_3c;           // 0x3c
};

struct tagBLOCK {
    char field_0[4];
    tagBLOCK *next;         // 0x04
    char field_8[0x14];
    Tuple *marker;          // 0x1c
    Tuple *last;            // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;        // 0x00
    tagBLOCK *last;         // 0x04
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;    // 0x08
};

struct ThreadState {
    char field_0[0x108f0];
    char field_108f0;       // 0x108f0
    char field_108f1;       // 0x108f1
};
extern __declspec(thread) ThreadState tls_0;
extern int tls_index;

class RefCountingOpt {
public:
    static bool IsEnabled();
};

class RefCounting {
public:
    static void FillRefInstrs(tagFUNC *f);
};

void InlineRefInstrs(int tls, bool first);
tagSYM *GetCallFeSym(Tuple *t);
Tuple *SduTreeRoot(Tuple *t);
Tuple *SduTreeTop(Tuple *root);
Tuple *TryCreateRefInstrFromCall(Tuple *t, tagSYM *sym, Tuple **top);
void CompleteRefInstrFromCall(Tuple *ref, Tuple *t);
void SummarizeAndCleanupRefInstr(Tuple *ref);
void FgBuildFlowGraph(tagFUNC *f);
Tuple *FindNextOpcode(Tuple *t, int opcode);
void UnlinkList(Tuple *list, Tuple *t);
void Remove(Tuple *t);

// @ 0x10103e40 open 82% layout: loop rotation, tls_index hoisting and the shared instruct tail differ; IsEnabled is RefCountingOpt::IsEnabled
void RefCounting::FillRefInstrs(tagFUNC *f)
{
    if (!RefCountingOpt::IsEnabled())
        return;
    Tuple *end = f->graph->last->last;
    Tuple *t = f->graph->first->marker->next;
    if (t == end)
        return;
    for (; t != end; t = t->next) {
        if (!(t->flags & 1)) {
            InlineRefInstrs(tls_index, 0);
            continue;
        }
        if (t->kind == 0xe) {
            tagSYM *sym = GetCallFeSym(t);
            if (!sym)
                continue;
            Tuple *root = SduTreeRoot(t);
            Tuple *top = SduTreeTop(root);
            Tuple *ref = TryCreateRefInstrFromCall(t, sym, &top);
            if (!ref)
                continue;
            CompleteRefInstrFromCall(ref, t);
            SummarizeAndCleanupRefInstr(ref);
            tls_0.field_108f0 = 1;
        } else if (t->opcode == 0x521 || t->opcode == 0x520 || t->opcode == 0x522 || t->opcode == 0x523) {
            Tuple *next = t->next;
            Tuple *found = FindNextOpcode(next, 0x5b9);
            Tuple *after = next->next;
            if (after != found) {
                t->field_3c = (int)after;
                UnlinkList(next, found->prev);
                Remove(next);
                Remove(found);
                SummarizeAndCleanupRefInstr(t);
            }
        }
    }
    if (tls_0.field_108f0) {
        if (tls_0.field_108f1)
            tls_0.field_108f1 = 1;
        FgBuildFlowGraph(f);
    }
}


