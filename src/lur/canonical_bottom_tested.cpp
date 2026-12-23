// Whether a loop has the canonical form with its test at the bottom (lur.obj), and why not.
struct tagLOOP;
enum LUR_ANALYSIS_RESULT { LUR_OK = 0, LUR_CONDITION = 7, LUR_EXITS = 9, LUR_NO_COMPARE = 0xb, LUR_NOT_COUNTED = 0x1a };

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c: 0x11 a conditional branch
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;        // 0x0f: bits 0 to 4
    unsigned char field_10[0x3c - 0x10];
    Tuple *condSetter;              // 0x3c
};

struct tagBLOCK;

// An edge of the flow graph.
struct Edge {
    Edge *next;                     // 0x00
    unsigned char field_4[8];
    tagBLOCK *target;               // 0x0c
};

struct tagBLOCK {
    unsigned char field_0[0xc];
    Edge *successors;               // 0x0c
    unsigned char field_10[0xac - 0x10];
    tagLOOP *loop;                  // 0xac
};

struct LurExit {
    tagBLOCK *block;                // 0x00
    LurExit *next;                  // 0x04
};

struct tagLOOP {
    unsigned char field_0[0x24];
    LurExit *exits;                 // 0x24
    unsigned char field_28[0x4c - 0x28];
    unsigned char flags;            // 0x4c
};

extern __declspec(thread) unsigned char tls_f5ad;       // a test for "not equal" will do

// @ 0x100883a0 open 85%
int LurCanonicalBottomTestedWithAnalysis(tagLOOP *loop, Tuple *branch, unsigned char counted,
                                         LUR_ANALYSIS_RESULT *result)
{
    *result = LUR_OK;
    if (!branch || branch->kind != 0x11) {
        *result = LUR_NO_COMPARE;
        return 0;
    }
    if (!branch->condSetter) {
        unsigned op = branch->opcode;
        if (op != 0x54d &&
            (op <= 0x5bb || op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)) {
            *result = LUR_NO_COMPARE;
            return 0;
        }
    }
    unsigned char condition = branch->condition & 0x1f;
    bool canonical = condition == 6 || condition == 5 || condition == 4 || condition == 3;
    if (tls_f5ad)
        canonical |= condition == 2;
    if (!canonical) {
        *result = LUR_CONDITION;
        return 0;
    }
    if (counted && !(loop->flags & 2)) {
        *result = LUR_NOT_COUNTED;
        return 0;
    }
    int count = 0;
    for (LurExit *e = loop->exits; e; e = e->next)
        count++;
    if (count != 1) {
        // Every exit has to leave the loop for the same block.
        tagBLOCK *target = 0;
        for (LurExit *e = loop->exits; e; e = e->next) {
            for (Edge *s = e->block->successors; s; s = s->next) {
                if (s->target->loop == loop)
                    continue;
                if (target && target != s->target) {
                    *result = LUR_EXITS;
                    return 0;
                }
                target = s->target;
            }
        }
    }
    return 1;
}
