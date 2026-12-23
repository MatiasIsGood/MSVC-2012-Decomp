// Deciding whether an inline candidate is bad.
#pragma pack(push, 1)
class Tuple {
public:
    char pad_0[0x34];
    int field_34;
    static int __fastcall QueryCallSideEffect(Tuple *t);
};
struct tagCALLGRAPHNODE {
    char pad_0[0xc];
    void *field_c;
    char pad_10[0xfc - 0x10];
    unsigned char flags_fc;
};
#pragma pack(pop)

struct tagFUNC;
extern int __fastcall InlInvariantArgs(Tuple *t);

// @ 0x10109450 open regalloc: the original keeps the tuple in esi and the node in edi; the build swaps them
int __fastcall InlBadCandidate(tagCALLGRAPHNODE *node, Tuple *t, int a, tagFUNC *func)
{
    (void)func;
    if (!t->field_34 &&
        ((node->flags_fc & 0x10) || node->field_c) &&
        !Tuple::QueryCallSideEffect(t))
        return 1;
    if (!a)
        return 0;
    if (node->flags_fc & 0x20)
        return 0;
    if (Tuple::QueryCallSideEffect(t))
        return 0;
    if (!InlInvariantArgs(t))
        return 0;
    return 1;
}
