// Removing a chain of conditional then unconditional branches.
class Tuple;
#pragma pack(1)
struct S4 { char pad[4]; Tuple *field_4; };
struct S37 { char pad[0x37]; S4 *field_37; };
struct S24 { char pad[0x24]; S37 *field_24; };
#pragma pack()
class Tuple {
public:
    char pad0[4];
    Tuple *next;                // +4
    int opcode;                 // +8
    unsigned char kind;         // +0xc
    unsigned char flags;        // +0xd
    char pad_e[0x22];
    S24 *field_30;              // +0x30
    char pad34[8];
    int field_3c;               // +0x3c
    static int __fastcall HasBranchLabel(Tuple *);
};
extern __declspec(thread) int tls_1073c;
void __fastcall FgRemoveBranch(Tuple *);
void __fastcall PogoTupCondToUncondBranch(Tuple *, int);

static __forceinline S4 *TargetOf(Tuple *t)
{
    return t->field_30->field_24->field_37;
}

// @ 0x100b34b0 open 89% regalloc: with speed off and counts the two target chains are left: the original finishes the one of t in ecx before it starts the other
int __fastcall FgRemoveChainCondUncondBranches(Tuple *t)
{
    Tuple *s = t->next;
    while (s) {
        unsigned char k = s->kind;
        if (k == 0x1a)
            return 0;
        if (k != 0x11 && (s->flags & 1))
            return 0;
        if (k == 0x11 && s->field_3c == 0) {
            unsigned long op = (unsigned long)s->opcode;
            if (op != 0x54d) {
                bool branch = op <= 0x5bb || op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
                if (branch && Tuple::HasBranchLabel(s) && !(s->flags & 8) &&
                    TargetOf(t) == TargetOf(s)) {
                    if (tls_1073c)
                        PogoTupCondToUncondBranch(t, 0);
                    FgRemoveBranch(t);
                    return 1;
                }
            }
        }
        s = s->next;
    }
    return 0;
}
