// @ 0x100b58e0 open 44%
// Cross jumping: `jcc Lx; i1; jmp L; Lx: i2; L:` where i1 and i2 write the same thing: hoist one of them (fgopt.obj).
struct tagSYM;
class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    void *vtable;             // +0
    Tuple *next;              // +4
    int opcode;               // +8
    unsigned char kind;       // +c
    unsigned char flags;      // +d
    unsigned char field_e;    // +e
    unsigned char condition;  // +f
    TupleType type;           // +10
    int f14;                  // +14
    Tuple *prev;              // +18
    int f1c;                  // +1c
    int f20;                  // +20
    int f24;                  // +24
    int f28;                  // +28
    int f2c;                  // +2c
    Tuple *src;               // +30
    Tuple *dst;               // +34
};

struct tagSYMBOL {
    char pad_00[0x28];
    int cls;                  // +0x28
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_1073c;
extern int Speed;

Tuple *__fastcall sub_100b57a0(Tuple *);              // FindPrevLabelOrInstrBB
int __fastcall sub_100b55e0(Tuple *, Tuple *);         // AreSameFinalLeaf
void __fastcall sub_1007cda0(Tuple *);                 // RemoveBranch
void __fastcall sub_10112700(Tuple *, Tuple *);        // MoveBefore
void __fastcall sub_10048300(Tuple *);                 // InvertCBranch
void __fastcall sub_10048ab0(Tuple *, Tuple *, int);   // ReplaceBranchTarget
int __fastcall sub_10202470(Tuple *, int);             // PogoBiasedBranch
void __fastcall sub_10111510(Tuple *, Tuple *);        // InsertBefore
int __fastcall sub_100ddb70(Tuple *, Tuple *);          // ItfPartialInterf

Tuple *__fastcall FgCrossJumpRemove(Tuple *jmp)
{
    int independent = 1;
    Tuple *i1 = sub_100b57a0(jmp);
    Tuple *L;
    Tuple *i2;
    Tuple *lx;
    Tuple *jcc;

    if (!(jmp->src->kind == 5 && ((tagSYMBOL *)jmp->src->f24)->cls == 3 && (L = (Tuple *)jmp->src->f24) != 0))
        return 0;
    i2 = sub_100b57a0(L);
    if (i1 == 0 || i2 == 0 || i1->kind != 1 || i2->kind != 1)
        return 0;
    if (i1->dst == 0 || i1->src == 0 || i2->dst == 0 || i2->src == 0)
        return 0;
    if (i1->dst->kind == 6 || i2->dst->kind == 6 || i1->opcode == 0x298 || i2->opcode == 0x298)
        return 0;
    if (!sub_100b55e0(i1->dst, i2->dst))
        return 0;
    {
        unsigned t1 = (unsigned)i1->type.bits >> 12, t2 = (unsigned)i2->type.bits >> 12;
        if (t1 == 5 || t2 == 5 || t1 == 0xd || t1 == 0xe || t1 == 0xf || t2 == 0xd || t2 == 0xe || t2 == 0xf)
            return 0;
    }
    if ((i1->dst->kind == 5 || i1->src->kind == 5) && (i2->dst->kind == 5 || i2->src->kind == 5))
        independent = 0;
    else if (!((i1->dst->kind != 5 && i1->src->kind != 5) || (i2->dst->kind != 5 && i2->src->kind != 5)))
        independent = 0;
    lx = sub_100b57a0(i2);
    if (lx == 0 || lx->kind != 0x18 || sub_100b57a0(lx) != jmp)
        return 0;
    jcc = sub_100b57a0(i1);
    if (jcc == 0 || jcc->kind != 0x10 || jcc->f20 == 0 || (Tuple *)jcc->src->f24 != lx)
        return 0;
    if (tls_1073c == 2 && Speed != 0 && sub_10202470(jcc, 0))
        return 0;
    if (independent) {
        // i1 can move above the jcc when its destination does not feed the jcc and i2 does not read it
        if (sub_100ddb70(jcc->src, i1->dst))
            independent = 0;
        else if (sub_100ddb70(i1->dst, i2->src))
            return 0;
        if (independent) {
            sub_1007cda0(jmp);
            sub_10112700(i1, jcc);
            sub_10048300(jcc);
            sub_10048ab0(jcc, L, 0);
            return L;
        }
    }
    if (sub_100ddb70(jcc->src, i2->dst))
        return 0;
    {
        Tuple *s0 = i1->src;
        int xorSelf = i1->opcode == 0x34 && s0->kind == 4 && s0->next != 0 && s0->next->kind == 4
                      && i1->dst->f24 == s0->f24 && s0->f24 == s0->next->f24;

        if (!xorSelf && sub_100ddb70(i2->dst, i1->src))
            return 0;
    }
    {
        Tuple *r;

        for (r = (Tuple *)lx->f24; r != 0; r = r->next)
            if (r != jcc)
                return 0;
    }
    sub_1007cda0(jmp);
    sub_10112700(i2, jcc);
    sub_10111510(jcc, i1);
    sub_10048ab0(jcc, L, 0);
    return L;
}
