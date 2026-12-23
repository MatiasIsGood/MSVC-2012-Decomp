// build: /Oy
// EhRenameStates (ehexcept.obj): assign the exception-handling state of every block by walking the
// block graph depth first. A block remembers the state it was entered with, its tuples move the
// running state (push for the state tuples, the state itself into every instruction), and when the
// successors are done the state is popped back to the remembered one.
#include "tuple.h"

struct tagEDGE {
    tagEDGE *next_succ;                    // 0x00
    tagEDGE *next_pred;                    // 0x04
    struct tagBLOCK *src;                  // 0x08
    struct tagBLOCK *dst;                  // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                        // 0x00
    tagBLOCK *prev;                        // 0x04
    tagEDGE *preds;                        // 0x08
    tagEDGE *succs;                        // 0x0c
    char pad_10[8];
    unsigned flags;                        // 0x18
    Tuple *first;                          // 0x1c
    Tuple *last;                           // 0x20
    char pad_24[0x70 - 0x24];
    int state;                             // 0x70
};

extern __declspec(thread) int tls_dbf8;

void __fastcall EhPushState(Tuple *t, tagBLOCK *block);
void __fastcall EhPopState(Tuple *t, tagBLOCK *block);

// @ 0x10085130 open 90% regalloc: the double-aligned frame comes from an align(8) local (ours reserves 0xc after `and esp,-8`, the original `push ecx`), the saved TLS base and block go to different slots ([esp+0xc]/[esp+0x10] in the original), and the backward state scan and successor/pop blocks are laid out differently
void __fastcall EhRenameStates(tagBLOCK *block)
{
    __declspec(align(8)) int entryState = tls_dbf8;
    block->flags |= 1;
    block->state = entryState;
    int pushed = 0;
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        if (t->opcode == 0x581 || t->opcode == 0x57e || t->opcode == 0x548)
            EhPushState(t, block);
        else if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        t->field_2c = tls_dbf8;
        if (pushed || t->opcode == 0x54e)
            pushed = 1;
    }
    if (!pushed) {
        for (tagEDGE *e = block->succs; e; e = e->next_succ) {
            if (!(e->dst->flags & 1))
                EhRenameStates(e->dst);
        }
    }
    for (Tuple *t = block->last->prev; t != block->first; t = t->prev) {
        if (t->opcode == 0x581 || t->opcode == 0x57e || t->opcode == 0x548)
            EhPopState(t, block);
    }
    while (entryState < tls_dbf8)
        EhPopState(0, block);
}
