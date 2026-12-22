// Rewriting of dead EH-pop state tuples.
#include "accessors.h"

CHECKED_READ(src)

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
    int field_28;
    int field_2c;
    Tuple *src;                                             // 0x30
    char pad_34[8];
    Clause *clause;                                         // 0x3c

    static void __fastcall Remove(Tuple *t, int);
    static void __fastcall RemoveSrc(Tuple *t, Tuple *src);
};

Tuple *__fastcall EhgUpdateEhState(int state, int previous, _eh_info *info, Tuple *t);

// @ 0x101a29b0 open 81% frame: the original uses a 0x1c frame, saves t and more in it, and keeps the rewrite in a cold block; ours has no frame and inlines it
void __fastcall GoptRewriteDeadPopState(Tuple *t)
{
    if (Read_src(t)->next) {
        Tuple *s = Read_src(t)->next;
        if (s) {
            while (s) {
                int mask = (1 << s->kind) & 6;
                Tuple *next = s->next;
                if (mask) {
                    Tuple *more = s->sym->field_18;
                    if (more) {
                        if (more->opcode == 0x57a) {
                            Clause *clause = more->clause;
                            int st = Read_src(more)->kind == 7 ? Read_src(more)->field_28 : clause->state;
                            EhgUpdateEhState(st, clause->funclet->previousState, (_eh_info *)clause->funclet, more);
                            Tuple::Remove(more, 0);
                            Tuple::RemoveSrc(t, s);
                            return;
                        }
                    }
                }
                s = next;
            }
        }
    }
}
