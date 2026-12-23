// build: ltcg
// @ 0x10103e40 open
// refcounting.obj: RefCounting::FillRefInstrs - turns call/reference tuples of the
// function into reference instructions and merges them into the graph.
struct tagFUNC;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *field_0;                                  // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;                                    // 0x18
    tagBLOCK *block;
    int line;
    union { void *sym; unsigned char size; };        // 0x24
    union { int field_28; void *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; void *indirect; };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    Tuple *inlineList;                              // 0x3c
    int field_40;
    int field_44;
    unsigned short intrinNum;

    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
    static Tuple *__fastcall FindNextOpcode(Tuple *t, unsigned long opcode);
    static void __fastcall UnlinkList(Tuple *first, Tuple *last);
    static void __fastcall Remove(Tuple *t);
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                   // 0x1c
    Tuple *end;                                     // 0x20
};

struct FlowGraph {
    tagBLOCK *first;                                // 0x00
    tagBLOCK *last;                                 // 0x04
};

struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;                               // 0x08
};

class RefCounting {
    static void __fastcall CompleteRefInstrFromCall(Tuple *, Tuple *);
public:
    static void SummarizeAndCleanupRefInstr(Tuple *);
    static Tuple *__fastcall TryCreateRefInstrFromCall(Tuple *, tagSYMBOL *, Tuple **);
    static void InlineRefInstrs(tagFUNC *, bool);
    static void __fastcall FillRefInstrs(tagFUNC *);
};

class RefCountingOpt : public RefCounting {
public:
    static bool IsEnabled();
};

Tuple *__fastcall SduTreeRoot(Tuple *);
Tuple *__fastcall SduTreeTop(Tuple *);
void __fastcall FgBuildFlowGraph(tagFUNC *, int);

extern __declspec(thread) bool tls_108f0;
extern __declspec(thread) bool tls_108f1;

void __fastcall RefCounting::FillRefInstrs(tagFUNC *func)
{
    if (!RefCountingOpt::IsEnabled())
        return;
    Tuple *end = func->graph->last->end;
    Tuple *next;
    for (Tuple *t = func->graph->first->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;
        if (t->kind == 0xe) {
            tagSYMBOL *callee = Tuple::GetCallFeSym(t);
            if (!callee)
                continue;
            Tuple *top = SduTreeTop(SduTreeRoot(t));
            Tuple *ref = TryCreateRefInstrFromCall(t, callee, &top);
            if (!ref)
                continue;
            CompleteRefInstrFromCall(ref, t);
            SummarizeAndCleanupRefInstr(ref);
            tls_108f0 = true;
            next = ref->next;
        } else if (t->opcode == 0x521 || t->opcode == 0x520 ||
                   t->opcode == 0x522 || t->opcode == 0x523) {
            Tuple *found = Tuple::FindNextOpcode(next, 0x5b9);
            if (next->next == found) {
                tls_108f1 = true;
            } else {
                t->inlineList = next->next;
                Tuple::UnlinkList(next->next, found->prev);
                Tuple::Remove(next);
                Tuple::Remove(found);
                SummarizeAndCleanupRefInstr(t);
                next = found->next;
            }
        }
    }
    if (tls_108f0) {
        if (!tls_108f1) {
            FgBuildFlowGraph(func, 0);
            return;
        }
        tls_108f1 = true;
        InlineRefInstrs(func, false);
    }
}
