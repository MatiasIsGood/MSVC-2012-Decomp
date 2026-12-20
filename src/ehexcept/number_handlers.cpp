// build: ltcg
#include "catch_records.h"
struct tagSYM {
    char field_0[9];
    unsigned char flags, flags_a;
    tagSYM *root, *next;
};
struct tagFUNC {
    char field_0[0x48];
    unsigned lineBase;
    char field_4c[0x9c];
    unsigned flags;
};
struct ThreadState {
    char field_0[0xdb2c];
    int nextState;
    char field_db30[0x10];
    _eh_info *current;
    char field_db44[0x16c];
    unsigned line;
    char field_dcb4[8];
    unsigned relativeLine;
};
__declspec(thread) ThreadState tls_0;
tagSYM *SymMakeUserVar(tagSYMBOL *);
int EhGenFunclet(Tuple *);
Tuple *EhgUpdateEhState(int, int, _eh_info *, Tuple *);

// The linked callers keep EDX across these two calls.
__declspec(noinline) void SymSetAddrTaken(tagSYM *sym)
{
    if (!(sym->flags & 2))
        for (tagSYM *p = sym->root; p; p = p->next)
            p->flags |= 2;
}

__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

// @ 0x10193020 forced 0,1,2,7,9,3,5,6,8,4; shrinkwrap off; speed off
void NumOPCATCH(Tuple *t)
{
    if (exceptData(t)->handler == exceptData(t)->tryInfo->first) {
        ehstate_pop();
        exceptData(t)->tryInfo->catchState = tls_0.nextState - 1;
        ehstate_push(new_ehinfo(6, 0, 0));
    }
    exceptData(t)->info = tls_0.current;
    tagSYMBOL *variable = exceptData(t)->handler->variable;
    if (variable) {
        tagSYM *sym = SymMakeUserVar(variable);
        if (sym->root->next)
            SymSetAddrTaken(sym);
        else
            sym->flags |= 2;
        sym->flags_a |= 4;
    }
    if (exceptData(t)->handler->funclet)
        EhGenFunclet(t);
}

// @ 0x101a4840 open 96% schedule: second line load precedes the TLS store; end-state arithmetic swaps ECX and EDX.
void NumOPEHENDTRY(Tuple *t, tagFUNC *func)
{
    _eh_try_info *owner = exceptData(t)->tryInfo;
    _eh_info *info = owner->info;
    ehstate_pop();
    if (func->flags & 2) {
        exceptData(t)->tryInfo->endState = tls_0.nextState - (owner->finallyInfo != 0) - 1;
    } else {
        exceptData(t)->tryInfo->endState = tls_0.nextState - 1;
        Tuple *next = Tuple::FindNextInstr(t);
        if (next) {
            // Read the line again after updating the thread's current line.
            tls_0.relativeLine = ((volatile Tuple *)next)->line;
            if (next->line)
                tls_0.line = func->lineBase + next->line;
        }
        EhgUpdateEhState(info->previousState, -2, 0, t);
    }
}
