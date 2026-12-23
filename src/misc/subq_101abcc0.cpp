// MscTupleCouldBeInLoop: whether a tuple could belong to a loop, for the
// exception state of inlined calls. Walks the tuple list and its prev links.
#include "tuple.h"

struct tagSYMBOL;
struct tagFUNCINFO;
struct BottomUpInformation { bool get_ipIsNoThrow(); };

struct tagFUNC {
    tagSYMBOL *sym;                     // 0x0
    char field_4[0xe0];
    unsigned flags;                     // 0xe4
};

struct tagFUNCINFO {
    char field_0[0x50];
    BottomUpInformation bui;            // 0x50
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                     // 0x20
    char field_24[0x10];
    unsigned char storage;              // 0x34
    char field_35[6];
    unsigned bits;                      // 0x3b
    char field_3f[0x19];
    tagFUNCINFO *info;                  // 0x58
};
#pragma pack(pop)

// The thread's state: the current function pointer sits at 0xdccc.
struct FuncState {
    char field_0[0xdcc4];
    tagFUNC *func;
};
struct ThreadState {
    char field_0[8];
    FuncState state;
};
extern __declspec(thread) ThreadState tls_0;

char *getmem(unsigned pool, unsigned size);

struct LoopTarget {
    LoopTarget *next;                   // 0x0
    tagSYM *sym;                        // 0x4
};

// @ 0x101abcc0 open
unsigned char __fastcall MscTupleCouldBeInLoop(Tuple *start, Tuple *end, Tuple *t)
{
    Tuple *p = start;

    while (p != end) {
        if (p->kind == 0x1a) {
            int flag = (tls_0.state.func->flags >> 0x17) & 1;
            LoopTarget *targets = 0;

            for (p = t; p != start && p != end; p = p->prev) {
                if (p->kind == 0x1a) {
                    LoopTarget *node = (LoopTarget *)getmem(8, sizeof(LoopTarget));
                    node->sym = p->indirectSym;
                    node->next = targets;
                    targets = node;
                }
                if (p->kind == 0x11) {
                    if (p->opcode != 0x54e) {
                        LoopTarget *q;
                        for (q = targets; q; q = q->next)
                            if (q->sym == p->src->sym)
                                break;
                        if (!q)
                            return 1;
                    }
                }
                if (flag) {
                    if (p->kind == 0xe) {
                        tagSYMBOL *sym = Tuple::GetCallFeSym(p);
                        if (!sym)
                            return 1;
                        if (!(sym->flags & 0x800)
                            && (sym->storage != 4 || !(sym->bits & 0x8000) || !sym->info->bui.get_ipIsNoThrow()))
                            return 1;
                    }
                }
            }
            break;
        }
        p = p->next;
        if (!p)
            break;
    }
    return p == start;
}
