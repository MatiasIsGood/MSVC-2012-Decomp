// build: ltcg
// CFGInsertChecks (bgi.obj): the walk that adds the control-flow checks to a function. The whole-program link knows that
// IsInstructionList does not read its first argument and leaves edx (the tuple) alone.
struct tagSYM {
    int field_0;
    char *field_4;                                  // 0x04
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    char field_e[0x3c - 0xe];
    tagSYM *field_3c;                               // 0x3c
};

enum { TUPLE_IS_INSTR = 1 };

struct tagBLOCK {
    int field_0[7];
    Tuple *first;                                   // 0x1c
    Tuple *last;                                    // 0x20
};

struct Blocks {
    tagBLOCK *first, *last;
};

struct tagFUNC {
    int field_0[2];
    Blocks *blocks;                                 // 0x08
};

void AnalyzeCall(tagFUNC *func, Tuple *call);

// The real body (bgi/instructionlist.cpp, 0x101c8740).
__declspec(noinline) int IsInstructionList(tagFUNC *, Tuple *t)
{
    int r = 0;
    if (t->opcode == 0x579 && *(int *)(t->field_3c->field_4 + 0x34) != 0)
        r = 1;
    else if (t->kind == 0x15 && t->opcode == 0x555)
        r = 1;
    else if (t->opcode == 0x58d)
        r = 1;
    return r;
}

// @ 0x101c5810 exact
int CFGInsertChecks(tagFUNC *func)
{
    int found = 0;
    Tuple *end = func->blocks->last->last;
    Tuple *next;
    for (Tuple *t = func->blocks->first->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->opcode == 0x528)
            found = 1;
        if (!IsInstructionList(func, t) && t->opcode == 0x545)
            AnalyzeCall(func, t);
    }
    return found;
}
