// EhSyncCleanDtor (ehexcept.obj): removes `state`'s OPNEWSTATE from the OPDTORACTION group `t`, and
// `node` from its list; the tuples left in the group are relinked in front of the first one.
#include "tuple.h"

struct _eh_info {
    _eh_info *hashNext;                    // 0x00
    int field_4;                           // 0x04
    _eh_info *stackNext;                   // 0x08
    _eh_info *orig;                        // 0x0c
    unsigned kindFlags;                    // 0x10
    int state;                             // 0x14
    _eh_info *outer;                       // 0x18
    int parentState;                       // 0x1c
    char field_20[0xc];
    unsigned field_2c;                     // 0x2c
};

struct _eh_list {
    _eh_list *next;                        // 0x00
    _eh_list *prev;                        // 0x04
    _eh_list *last;                        // 0x08
    _eh_info *info;                        // 0x0c
};

struct _eh_aux {
    int f00;                               // 0x00
    void *f04;                             // 0x04
    unsigned flags08;                      // 0x08
    char pad_c[4];
    void *f0c;                             // 0x10
};

struct _eh_node {
    _eh_node *next;                        // 0x00
    Tuple *data;                           // 0x04
};

void __fastcall Remove(Tuple *t);
void __fastcall Unlink(Tuple *t);
void __fastcall InsertBefore(Tuple *where, Tuple *t);

// @ 0x10098b90 open 86% regalloc: the body follows the 2005 source; T_AUX(t) read inline at each use (not a local) and the EHNODE order (next, data) were worth 7 points. Registers and the profiled cold piece differ, and the path that already proved kindFlags & 0x400 still re-tests it
void __fastcall EhSyncCleanDtor(Tuple *t, _eh_info *state, _eh_list *node)
{
    // T_AUX(t) is used inline at every place; the original reloads t->field_3c each time.
    if (state->orig)
        state = state->orig;
    if (t->opcode == 0x57b) {
        if (!(state->kindFlags & 0x400))
            return;
        _eh_node *n = (_eh_node *)((_eh_aux *)t->field_3c)->f0c;
        _eh_info *s = *(_eh_info **)(((Tuple *)n->data)->field_3c + 4);
        _eh_node *prev = 0;
        while (state != s) {
            _eh_node *nx = n->next;
            s = *(_eh_info **)(((Tuple *)nx->data)->field_3c + 4);
            prev = n;
            n = nx;
        }
        Remove(n->data);
        if (!prev)
            ((_eh_aux *)t->field_3c)->f0c = n->next;
        else
            prev->next = n->next;
        if (((_eh_aux *)t->field_3c)->f0c) {
            Tuple *first = ((_eh_node *)((_eh_aux *)t->field_3c)->f0c)->data;
            Unlink(t);
            InsertBefore(first, t);
        }
    }
    if ((state->kindFlags & 0x400) && (--((_eh_aux *)t->field_3c)->f00, node != 0)) {
        _eh_list *fix;
        if (!node->prev) {
            ((_eh_aux *)t->field_3c)->f04 = node->next;
            if (!node->next)
                return;
            node->next->prev = 0;
            fix = node->last;
        } else {
            node->prev->next = node->next;
            fix = node->prev;
            if (node->next) {
                node->next->prev = fix;
                return;
            }
        }
        ((_eh_list *)((_eh_aux *)t->field_3c)->f04)->last = fix;
    }
}
