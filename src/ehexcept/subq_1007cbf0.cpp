// @ 0x1007cbf0 open 97% regalloc: the how==2 while loop keeps u in esi (original: ecx with an explicit u==root test) and c2 narrows `and eax,7`/`and edx,6` to `and al,7`/`test dl,6` for size
// Turns a pop of exception states into the store of the state that is left.
#include "tuple.h"

struct _eh_list;
struct _eh_info;
struct EHPOP {
    int count;
    _eh_list *list;
    unsigned field_8;
    unsigned field_8_3 : 4;
    unsigned keep : 1;
    unsigned field_8_8 : 24;
    int field_c;
    void *uses;
};
struct _eh_list {
    _eh_list *next;
    _eh_list *prev;
    _eh_list *tail;
    _eh_info *info;
};
struct _eh_info {
    _eh_info *hashNext;
    _eh_info *next;
    _eh_info *stackNext;
    int field_c;
    unsigned flags;
    int state;
    int previousState;
    Tuple *list;
    int field_20;
    int field_24;
    int field_28;
    int uses;
};
struct tagSYM {
    char field_0[0x18];
    tagSYM *def;
};

_eh_list *ehlist_add(_eh_list *, _eh_info *);
_eh_info *ehstate_pop();
extern "C" void __fastcall Remove(Tuple *);
Tuple *SduTreeRoot(Tuple *);
void SduHoistTuple(Tuple *);

static __forceinline EHPOP *Pop(Tuple *t) { return (EHPOP *)t->field_3c; }

void canon_OPPOPSTATE(Tuple *t)
{
    int left = Pop(t)->count;
    _eh_list *states = 0;
    int count = 0;
    _eh_info *s;

    if ((Pop(t)->field_8 % 8) != 2) {
        do {
            s = ehstate_pop();
            if ((s->flags & 0xff) != 7) {
                Tuple::FreeList(s->list);
                s->list = 0;
                if (!(s->flags & 0x200)) {
                    states = ehlist_add(states, s);
                    s->uses++;
                    count++;
                }
            }
            left--;
        } while (left > 0);
        if (count != 0) {
            Pop(t)->count = count;
            Pop(t)->list = states;
            return;
        }
        Remove(t);
        return;
    }
    if (t->dst) {
        Tuple *u = Tuple::FindUse(t, 0);
        Tuple *d = u->dst;
        if (d && (((1u << d->kind) & 6u) != 0) && d->sym->def) {
            Tuple *root = SduTreeRoot(u)->next;
            if (u != root) {
                while (u->opcode != 0x57a || u->dst == 0) {
                    u = u->next;
                    if (u == root)
                        return;
                }
                SduHoistTuple(u);
            }
        }
    }
}
