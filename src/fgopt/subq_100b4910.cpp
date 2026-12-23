// Merges two branches that test the same compare: drops the second compare.

class Tuple;

class Tuple {
public:
    Tuple *prev;              // 0x00
    Tuple *next;              // 0x04
    int opcode;               // 0x08
    unsigned char kind;       // 0x0c
    unsigned char iflags;     // 0x0d
    unsigned char field_0e;
    unsigned char field_0f;
    char field_10[8];
    Tuple *field_18;          // 0x18
    char field_1c[0xc];
    void *pogo;               // 0x28
    char field_2c[4];
    Tuple *src;               // 0x30
    char field_34[8];
    Tuple *ccsetters;         // 0x3c
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) char tls_0[];
extern unsigned TupCCChain[];

int __fastcall ItfKilledInRange(Tuple *leaf, Tuple *start, Tuple *end);
int __fastcall FindSrcRegInterf(void *src, void *interf);
int __fastcall IsSttniCmp(Tuple *t);
Tuple *__fastcall MakePhysReg(int reg, int kind);
Tuple *__fastcall FgCompareMergeHelper(Tuple *cmp, Tuple *br, Tuple *cmp0, int useTarget, int bit);
Tuple *__fastcall FgFindCompare(Tuple *br, Tuple *(__fastcall *next)(Tuple *));
Tuple *__fastcall FindNextLabelOrInstr(Tuple *t);
int __fastcall FgAreSameCompare(Tuple *br, Tuple *found, Tuple *cmp, int flag);
void __fastcall TupReplaceBranchTarget(Tuple *br, Tuple *label, int flag);
void __fastcall Remove(Tuple *t);
Tuple *__fastcall FindOrMakeAnAdjacentLabel(Tuple *t);
void __fastcall RemoveBranch(Tuple *t);
void __fastcall TupFreeList(void *list);
int __fastcall FgMdInstrsMatch(Tuple *a, Tuple *b);

#define K(t) ((t)->kind)
#define TCC(t) ((t)->field_0f & 0x1f)
#define IFL_SETSCC 4

// @ 0x100b4910 open 49% layout: the 2012 body is larger than the 2005 source (IsSttniCmp, FindSrcRegInterf, extra branch checks) and the profile moved 474 bytes to the cold area; my port keeps the 2005 flow and only approximates the new middle 49%
int __fastcall FgCompareMerge(Tuple *cmp, Tuple *br, Tuple **pnext)
{
    Tuple *s;
    Tuple *tf;
    Tuple *c1;
    Tuple *r;
    Tuple *found;
    unsigned char merged;
    unsigned char bitFlag = 0;

    if (tls_1073c == 1)
        return 0;
    if (cmp->next != br) {
        for (s = cmp->src; s != 0; s = s->next)
            if (ItfKilledInRange(s, cmp->next, br->field_18))
                return 0;
    }
    if (IsSttniCmp(cmp)) {
        void *p = *(void **)((char *)cmp + 0x34);
        Tuple *leaf = MakePhysReg(*(int *)((char *)*(void **)((char *)p + 0x28) + 0x20),
                                  *(int *)((char *)p + 0x10));
        if (ItfKilledInRange(leaf, cmp->next, br->field_18))
            bitFlag = 1;
    }
    tf = FindNextLabelOrInstr(br->field_18);
    c1 = tf;
    merged = 0;
    if (K(br) == 0x11 && br->ccsetters != 0) {
        Tuple *p = br->src;
        p = *(Tuple **)((char *)p + 0x24);
        p = *(Tuple **)((char *)p + 0x37);
        s = p->next;
        if (K(s) == 0x16)
            c1 = s;
        else if ((cmp->iflags & IFL_SETSCC) != 0 && s != 0 && (s->iflags & 1) != 0
                 && FindSrcRegInterf((void *)(tls_0 + 0x89e4 + *(int *)(tls_0 + 0x113f4)), s) != 0)
            c1 = s;
    }
    r = FgCompareMergeHelper(cmp, br, c1, 1, bitFlag);
    if (r != 0) {
        merged = 1;
        TupReplaceBranchTarget(br, FindOrMakeAnAdjacentLabel(r), 0);
    }
    found = FgFindCompare(br, FindNextLabelOrInstr);
    if (found != 0 && (cmp->iflags & IFL_SETSCC) != 0 && (found->iflags & IFL_SETSCC) != 0) {
        Tuple *pc = cmp->prev;
        Tuple *pf = found->prev;
        if (!(pc->iflags & 1 && pf->iflags & 1 && (pc->iflags & IFL_SETSCC) && (pf->iflags & IFL_SETSCC)))
            found = 0;
        else if (!FgMdInstrsMatch(pc, pf))
            return merged;
    }
    r = FgCompareMergeHelper(cmp, br, found, 0, bitFlag);
    if (r == 0)
        return merged;
    FgAreSameCompare(br, found, cmp, 1);
    if (K(r) == 0x11 && r->ccsetters != 0) {
        unsigned c1cc = TCC(br);
        unsigned c2cc = TCC(r);

        if (c1cc != c2cc && (TupCCChain[c2cc] & (1u << c1cc)) == 0) {
            if ((TupCCChain[c1cc] & (1u << c2cc)) && br->field_18 == r->field_18
                && FindNextLabelOrInstr(br) == found) {
                if (tls_1073c == 2) {
                    __int64 *dst = (__int64 *)((char *)r->pogo + 0x20);
                    __int64 *src = (__int64 *)((char *)br->pogo + 0x20);
                    *dst += *src;
                }
                RemoveBranch(br);
            }
        } else {
            TupFreeList(r->ccsetters);
            r->ccsetters = 0;
            Remove(r);
        }
    }
    if (*pnext == found)
        *pnext = found->next;
    return 1;
}
