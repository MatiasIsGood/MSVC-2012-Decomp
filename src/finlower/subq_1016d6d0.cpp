// Removes the argument area from a function's stack frame when nothing else lives there.
class Tuple {
public:
    char field_0[4];
    Tuple *next;            // 0x04
    char field_8[4];
    unsigned char kind;     // 0x0c
    unsigned char flags;    // 0x0d
};
struct tagFUNC;
struct tagBLOCK { char field_0[0x1c]; Tuple *first; };
struct tagGRAPH { tagBLOCK *first; };
struct tagFUNC2 {
    char field_0[8];
    tagGRAPH *graph;        // 0x08
};
struct RegEntry { char field_0[0x1f4]; void *reg; };
struct FinLowerState { char field_0[0x113f4]; RegEntry *regs; };
extern __declspec(thread) FinLowerState tls_0;
unsigned char __fastcall StackHasOnlyArgumentArea(tagFUNC *);
Tuple *__fastcall FindSrcRegInterf(Tuple *, void *);
Tuple *__fastcall FindNextOpcode(Tuple *, unsigned long);
void __fastcall Remove(Tuple *);

// @ 0x1016d6d0 open 16% partial: only the head is reconstructed (StackHasOnlyArgumentArea guard, the tuple walk with the kind-0xe stop and FindSrcRegInterf against tls_113f4 + 0x1f4, FindNextOpcode 0x29e + Remove); the rest of the 669-byte body (the two stack-frame comparisons and the cold blocks) is not
void __fastcall TryRemoveArgumentAreaFromStackFrame(tagFUNC *func)
{
    if (!StackHasOnlyArgumentArea(func))
        return;
    tagFUNC2 *f = (tagFUNC2 *)func;
    Tuple *t = f->graph->first->first;
    for (; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->kind == 0xe)
            return;
        if (FindSrcRegInterf(t, &tls_0.regs[0x1f4]))
            break;
    }
    Tuple *op = FindNextOpcode(t, 0x29e);
    Remove(op);
}
