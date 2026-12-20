#include "tuple.h"
struct _eh_info;
struct StateUpdate {
    int field_0;
    _eh_info *info;
    int state, previous;
    char field_10[0xc];
};
extern TupleType g_103fa630;
char *getmem(unsigned, unsigned);

// @ 0x100b9ca0 open 90% frame: diagnostic frame align on reproduces the original exactly.
Tuple *EhgUpdateEhState(int state, int previous, _eh_info *info, Tuple *where)
{
    Tuple *t = Tuple::MakeExcept(0x581, g_103fa630);
    Tuple::AppendSrc(t, Tuple::MakeIntConst(g_103fa630, state));
    t->next = where->next;
    where->next = t;
    t->prev = where;
    t->next->prev = t;
    StateUpdate *&update = (StateUpdate *&)t->field_3c;
    update = (StateUpdate *)getmem(0, sizeof(*update));
    update->info = info;
    update->state = state;
    update->previous = previous;
    return t;
}
