// @ 0x10098b90 open 89% regalloc: the original zeroes prev at the entry and keeps a second local ([ebp-8] for t), while this build sinks the zeroing into the loop preheader and keeps t in esi; the cold list-fix block is not split
// EhSyncCleanDtor from ehexcept.obj (also in the 2005 compiler, ehexcept.c 10c6a640):
// unlink and free the destructor-action node of the EH list and fix the list links.
#include "tuple.h"

struct _eh_info {
    char field_0[0xc];
    _eh_info *orig;                             // 0xc
    unsigned long kindFlags;                    // 0x10
};
struct _eh_list {
    _eh_list *next;                             // 0
    _eh_list *prev;                             // 4
    _eh_list *last;                             // 8
};
struct _eh_node {
    _eh_node *next;                             // 0
    Tuple *data;                                // 4
};
struct _eh_aux {
    int f00;                                    // 0
    int f04;                                    // 4
    char field_8[8];
    _eh_node *f0c;                              // 0x10
};

// The aux block of a tuple, read again at each use as the original does.
__forceinline _eh_aux *T_AUX(Tuple *t) { return ((_eh_aux *)t->field_3c); }

void __fastcall EhSyncCleanDtor(Tuple *t, _eh_info *state, _eh_list *node)
{
    _eh_node *n, *prev = 0;
    _eh_info *s;

    if (state->orig)
        state = state->orig;
    if (t->opcode == 0x57b) {                    // OPDTORACTION
        if (!(state->kindFlags & 0x400))
            return;
        n = T_AUX(t)->f0c;
        s = *(_eh_info **)((char *)(T_AUX((Tuple *)n->data)) + 4);
        while (state != s) {
            _eh_node *nx = n->next;
            s = *(_eh_info **)((char *)(T_AUX((Tuple *)nx->data)) + 4);
            prev = n;
            n = nx;
        }
        Tuple::Remove(n->data, 0);               // UNLINK_FREE
        if (prev == 0)
            T_AUX(t)->f0c = n->next;
        else
            prev->next = n->next;
        if (T_AUX(t)->f0c) {
            Tuple::Unlink(t);
            Tuple::InsertBefore(T_AUX(t)->f0c->data, t);
        }
    }
    if ((state->kindFlags & 0x400) && (--T_AUX(t)->f00, node != 0)) {
        _eh_list *fix;
        if (node->prev == 0) {
            T_AUX(t)->f04 = (int)node->next;
            if (node->next == 0)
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
        ((_eh_list *)T_AUX(t)->f04)->last = fix;
    }
}
