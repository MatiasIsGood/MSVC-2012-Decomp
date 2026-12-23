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

// @ 0x10109450 forced 0,1,2,3,5,9,10,6,7,8,4
int __fastcall InlBadCandidate(tagCALLGRAPHNODE *node, Tuple *t, int a, tagFUNC *func)
{
    (void)func;
    if (!t->field_34 &&
        ((node->flags_fc & 0x10) || node->field_c) &&
        !Tuple::QueryCallSideEffect(t))
        return 1;
    if (a && !(node->flags_fc & 0x20) &&
        !Tuple::QueryCallSideEffect(t) &&
        InlInvariantArgs(t))
        return 1;
    return 0;
}
