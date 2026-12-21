// Reversing the condition of a branch tuple whose probe says it is inverted (pogo.obj).
class Tuple {
public:
    char pad_0[0xf];
    unsigned char condition;   // 0x0f
    char pad_10[0x18];
    void *field_28;            // 0x28: the branch's probe
};

struct tagPOGOBRANCHPROBE {
    char pad_0[0x15];
    unsigned char field_15;    // 0x15
};

// The DLL has both as arrays of unsigned char (?TupCCInverse@@3QBEB), not of char.
extern const unsigned char TupCCInverse[];
extern const unsigned char TupCCReverse[];
int __fastcall PogoBranchInverted(Tuple *);

// An inverted branch's condition goes through the inverse table first and then, like any other, through the
// reverse table: the original's inverted path jumps to the second table's load, not to the store.
// @ 0x10207d70 exact
void __fastcall PogoTupReverseCBranch(Tuple *t)
{
    tagPOGOBRANCHPROBE *p = (tagPOGOBRANCHPROBE *)t->field_28;
    if (p) {
        if (PogoBranchInverted(t))
            p->field_15 = TupCCReverse[TupCCInverse[t->condition & 0x1f]];
        else
            p->field_15 = TupCCReverse[t->condition & 0x1f];
    }
}
