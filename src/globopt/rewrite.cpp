// Rewriting of dead EH-pop state tuples.
#include "accessors.h"

CHECKED_READ(src)
CHECKED_READ(field_18)

struct tagSYM {
    char field_0[0x18];
    class Tuple *field_18;
};

struct _eh_info;
struct _eh_try_info {
    char field_0[0x10];
    int state;
    char field_14[0xc];
    void *firstCatch;
};

struct Clause {
    void *handler;
    struct Funclet {
        char field_0[0x14];
        int previousState;
        char field_18[0x1c];
        void *function;
    } *funclet;
    int state;
    int field_c;
    _eh_try_info *tryInfo;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    char pad_10[0x14];
    union { unsigned char symByte; tagSYM *sym; };           // 0x24
    __int64 value;                                          // 0x28
    Tuple *src;                                             // 0x30
    char pad_34[8];
    Clause *clause;                                         // 0x3c

    static void __fastcall Remove(Tuple *t, int);
    static void __fastcall RemoveSrc(Tuple *t, Tuple *src);
};

Tuple *__fastcall EhgUpdateEhState(int state, int previous, _eh_info *info, Tuple *t);

// Nonzero for a register or symbol leaf. The mask is kept in a local, or the test of it becomes a `test`.
static __forceinline int LeafMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Takes a state-popping tuple out of the list and hands its states to the enclosing scope.
static __forceinline void RemovePopState(Tuple *pop)
{
    __int64 state = Read_src(pop)->kind == 7 ? Read_src(pop)->value : pop->clause->state;
    Clause *clause = pop->clause;
    EhgUpdateEhState((int)state, clause->funclet->previousState, (_eh_info *)clause->funclet, pop);
    Tuple::Remove(pop, 0);
}

// @ 0x101a29b0 open 91% frame: the original keeps t at -0xc and the popped tuple at -8 across the calls, in a frame of 0x1c; this body spills only t and needs 0xc
void __fastcall GoptRewriteDeadPopState(Tuple *t)
{
    if (!Read_src(t)->next)
        return;
    Tuple *next;
    for (Tuple *s = Read_src(t)->next; s; s = next) {
        next = s->next;
        if (LeafMask(s) && Read_field_18(s->sym) && Read_field_18(s->sym)->opcode == 0x57a) {
            RemovePopState(Read_field_18(s->sym));
            Tuple::RemoveSrc(t, s);
            return;
        }
    }
}
