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

extern __declspec(thread) Options *tls_850;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_107fc;
extern __declspec(thread) int tls_123f4;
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

// @ 0x100b4030 open 94% layout: the return, option and segment checks split differently into cold code
unsigned FgRemoveDeadCodeAfterBranchOrReturn(tagFUNC *f, Tuple *t)
{
    unsigned removed = 0;
    if (!tls_123f4 && !tls_dcf4)
        return 0;

    Tuple *segment = 0;
    Tuple *n = t->next;
    while (n) {
        Tuple *next = n->next;
        int kind = n->kind;
        if (kind <= 0x15) {
            if (kind == 0x15)
                break;
            if (kind <= 0xf || kind == 0x12) {
                Tuple::Remove(n, 0);
                ++removed;
            } else if (kind == 0x11) {
                if (t->get_kind() != 0xf || !(f->flags & 0x4800000) || segment) {
                    Tuple::RemoveBranch(n);
                    ++removed;
                }
            } else if (kind == 0x13) {
                Tuple::RemoveSwitch(n);
                ++removed;
            } else {
                int op = n->opcode;
                if (op == 0x56d || op == 0x57d)
                    break;
                if (tls_123f4 && (tls_850->flags & 4) && (op == 0x56e || op == 0x57f))
                    break;
                Tuple::Remove(n, 0);
                ++removed;
            }
        } else {
            switch (kind) {
            case 0x16:
                if ((tls_1073c == 2 && t->kind == 0xf && n->opcode != 0x59f) || n->opcode == 0x59e) {
                    Tuple::Remove(n, 0);
                    ++removed;
                } else if (n->opcode == 0x59f) {
                    segment = n;
                }
                break;
            case 0x18:
            case 0x1a:
                next = 0;
                break;
            }
        }
        n = next;
    }
    if (segment && !Tuple::FindNextInstrSegment(segment)) {
        Tuple::Remove(segment, 0);
        --tls_107fc;
        ++removed;
    }
    return removed;
}

static __forceinline bool ExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

// @ 0x10048c20 open 93% layout: the kind switch and the cold segment cleanup are placed differently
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
            case 0x11:
                if (t->kind != 0x11 || t->field_3c || t->opcode == 0x54d)
                    break;
                if ((unsigned)t->opcode > 0x5bb && !ExtendedBranch(t->opcode))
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
                    --tls_107fc;
                    Tuple::Remove(t, 0);
                }
                break;
            }
            t = next;
        }
    } while (changed);
}
