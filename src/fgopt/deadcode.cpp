// build: ltcg
// Dead tuples after a terminator and the repeated pass over the graph.
struct tagBLOCK;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[10];
    Tuple *prev;
    char field_1c[32];
    int field_3c;

    unsigned char get_kind();
    static Tuple *FindPrevInstr(Tuple *);
    static Tuple *FindNextInstrSegment(Tuple *);
    static void Free(Tuple *);
    static void Remove(Tuple *, int);
    static void RemoveBranch(Tuple *);
    static void RemoveSwitch(Tuple *);
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;
    Tuple *last;
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
    char field_c[0xd8];
    unsigned flags;
};

struct Options {
    char field_0[0x388];
    unsigned flags;
};

// The compiler's per-thread state. In this file's own link it starts at +0x60 of the thread's block.
struct ThreadState {
    char field_60[0x850 - 0x60];
    Options *field_850;
    char field_854[0xdcf4 - 0x854];
    int  field_dcf4;
    char field_dcf8[0x1073c - 0xdcf8];
    int  field_1073c;
    char field_10740[0x107fc - 0x10740];
    int  field_107fc;
    char field_10800[0x123f4 - 0x10800];
    int  field_123f4;
};
extern __declspec(thread) ThreadState tls_60;
int FgPretendToRemoveExitGoto(Tuple *);
unsigned char FgRemoveLabelIfUnused(Tuple *);

// These callees leave the tuple arguments live or ignore the second argument.
__declspec(noinline) unsigned char Tuple::get_kind()
{
    return kind;
}

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

__declspec(noinline) Tuple *Tuple::FindNextInstrSegment(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & 1)
            return t;
        if (t->opcode == 0x59f)
            break;
    }
    return 0;
}

// @ 0x100b4030 forced 0,1,3,4,23,24,25,26,34,37,38,2,5,6,7,8,11,22,33,12,13,15,16,17,18,21,27,30,31,32,14/19,20,9,10,28,29~,35,36; shrinkwrap off
unsigned FgRemoveDeadCodeAfterBranchOrReturn(tagFUNC *f, Tuple *t)
{
    unsigned removed = 0;
    if (!tls_60.field_123f4 && !tls_60.field_dcf4)
        return 0;

    Tuple *segment = 0;
    Tuple *next;
    for (Tuple *n = t->next; n; n = next) {
        next = n->next;
        int kind = n->kind;
        if (kind <= 0x15) {
            if (kind == 0x15)
                break;
            if (kind <= 0xf) {
                Tuple::Remove(n, 0);
                ++removed;
            } else if (kind == 0x11) {
                if (t->get_kind() != 0xf || !(f->flags & 0x4800000) || segment) {
                    Tuple::RemoveBranch(n);
                    ++removed;
                }
            } else if (kind == 0x12) {
                Tuple::Remove(n, 0);
                ++removed;
            } else if (kind == 0x13) {
                Tuple::RemoveSwitch(n);
                ++removed;
            } else {
                int op = n->opcode;
                if (op == 0x56d || op == 0x57d)
                    break;
                if (tls_60.field_123f4 && (tls_60.field_850->flags & 4) && (op == 0x56e || op == 0x57f))
                    break;
                Tuple::Remove(n, 0);
                ++removed;
            }
        } else {
            switch (kind) {
            case 0x16:
                if ((tls_60.field_1073c == 2 && t->kind == 0xf && n->opcode != 0x59f) || n->opcode == 0x59e) {
                    Tuple::Remove(n, 0);
                    ++removed;
                } else if (n->opcode == 0x59f) {
                    segment = n;
                }
                continue;
            case 0x18:
            case 0x1a:
                break;
            default:
                continue;
            }
            break;
        }
    }
    if (segment && !Tuple::FindNextInstrSegment(segment)) {
        Tuple::Remove(segment, 0);
        --tls_60.field_107fc;
        ++removed;
    }
    return removed;
}

static __forceinline bool ExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline int IsUnconditionalBranch(Tuple *t)
{
    return t->kind == 0x11 && !t->field_3c && t->opcode != 0x54d &&
           ((unsigned)t->opcode <= 0x5bb || ExtendedBranch(t->opcode));
}

// @ 0x10048c20 forced 0,1,2,3,4,5,6,7,28,29,30,14,15,16,17,23,25,26,27,8,9,10,11,24/12,13,18,19,20,21,22; frame align pad
void FgRemoveAllDeadCodeAfterBranchOrReturn(tagFUNC *f)
{
    int changed;
    do {
        changed = 0;
        Tuple *end = f->graph->last->last;
        Tuple *t = f->graph->first->marker->next;
        while (t != end) {
            Tuple *next = t->next;
            switch (t->kind) {
            case 0xe:
                next = t->next;     // no effect, but the original's switch has an entry of its own for this kind
                break;
            case 0x11:
                if (!IsUnconditionalBranch(t))
                    break;
                // Fall through for an unconditional branch.
            case 0xf:
            case 0x13:
                if (FgRemoveDeadCodeAfterBranchOrReturn(f, t))
                    next = t;
                if (t->opcode == 0x54e || t->opcode == 0x54c)
                    changed |= FgPretendToRemoveExitGoto(t);
                break;
            case 0x1a:
                if (FgRemoveLabelIfUnused(t)) {
                    Tuple *prev = Tuple::FindPrevInstr(next);
                    if (prev)
                        next = prev;
                }
                break;
            case 0x16:
                if (t->opcode == 0x59f && !Tuple::FindNextInstrSegment(t)) {
                    --tls_60.field_107fc;
                    Tuple::Remove(t, 0);
                }
                break;
            }
            t = next;
        }
    } while (changed);
}
