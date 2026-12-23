// @ 0x10165880 open 85% frame: the original uses and esp,-8 (c2force proves frame:align=on applies) and esp-relative locals; SwUseIgnore argument order and the PGO recursion are guesses
// SwChooseMethod: choose linear search, jump table or binary search for these cases and emit it.
struct tagPROBEINFO;
struct tagFUNC;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    int field_1c;
    int line;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};
struct casenode_st {
    casenode_st *next;      // +0
    casenode_st *prev;      // +4
    int f8;                 // +8
    int fc;                 // +c
    int f10;                // +10
    int f14;                // +14
    Tuple *t;               // +18
    int rest[11];           // +1c .. +47
};
struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;                 // +0xe4
};
extern __declspec(thread) char tls_0[];
extern __declspec(thread) tagFUNC *tls_dcd0;

void __fastcall SwNumCases(casenode_st *, long, unsigned long *, unsigned __int64 *, unsigned long *, unsigned int *);
int __fastcall SwSelectType(casenode_st *, unsigned __int64, unsigned long, long, unsigned int, Tuple *);
int __fastcall SwNoDefPossibleCollapseCount(casenode_st *, Tuple *);
casenode_st *__fastcall SwCopyNodeList(casenode_st *, Tuple *);
long __fastcall SwTidyCases(casenode_st *, int);
Tuple *__fastcall Unlink(Tuple *);
void __fastcall Free(Tuple *);
Tuple *__fastcall PogoSwDeadSwitch(Tuple *);
Tuple *__fastcall MakeBranch(int, Tuple *, Tuple *, Tuple *, Tuple *, void *, Tuple *);
int __fastcall SwUseIgnore(int, int, casenode_st *, unsigned __int64, unsigned long, long, unsigned int,
                           casenode_st *, unsigned __int64, unsigned long, long, unsigned int);
void __fastcall InsertAfter(Tuple *, Tuple *);
void __fastcall InsertListAfter(Tuple *, Tuple *);
Tuple *__fastcall SwLinearSearch(casenode_st *, Tuple *, long, Tuple *, Tuple *, __int64, __int64);
Tuple *__fastcall SwJumpTable(casenode_st *, Tuple *, long, Tuple *, Tuple *, Tuple *, Tuple *, int,
                              tagPROBEINFO *, __int64, __int64);
long __fastcall SwSplitList(casenode_st *, long, long, long);
Tuple *__fastcall SwBinarySearch(casenode_st *, Tuple **, Tuple *, Tuple *);
void __fastcall PogoSwAdjustBinarySplit(Tuple *);

Tuple *__fastcall SwChooseMethod(casenode_st *cases, Tuple *sw, long n, Tuple *sel, Tuple *where,
                                 tagPROBEINFO *probe, __int64 count, __int64 count2, int int64sw)
{
    
    unsigned long span, nranges;
    unsigned __int64 range;
    unsigned int nlabels;
    int method;
    Tuple *a;
    Tuple *b;

    if (n == 0)
        return MakeBranch(0x547, 0, sw, 0, 0, InsertListAfter, where);
    SwNumCases(cases, n, &span, &range, &nranges, &nlabels);
    method = SwSelectType(cases, range, nranges, n, nlabels, sel);
    if (*(int *)(tls_0 + 0x11504) != 0 && SwNoDefPossibleCollapseCount(cases, sw) != 0) {
        casenode_st *copy = SwCopyNodeList(cases, sw);
        Tuple *assumeA = sw->next;
        Tuple *assumeB;
        long n2;

        if (*(int *)(tls_0 + 0x1073c) == 1)
            assumeA = assumeA->next;
        assumeB = assumeA->next;
        Unlink(assumeA);
        Unlink(assumeB);
        n2 = SwTidyCases(copy, 1);
        if (n2 == 0) {
            Free(assumeA);
            Free(assumeB);
            if (*(int *)(tls_0 + 0x1073c) == 2)
                where = PogoSwDeadSwitch(where);
            return MakeBranch(0x547, 0, copy->t, 0, 0, InsertListAfter, where);
        }
        *(int *)(tls_0 + 0x11504) = 0;
        {
            unsigned long span2, nranges2;
            unsigned __int64 range2;
            unsigned int nlabels2;
            int method2;
            SwNumCases(copy->next, n2, &span2, &range2, &nranges2, &nlabels2);
            method2 = SwSelectType(copy->next, range2, nranges2, n2, nlabels2, sel);
            if (SwUseIgnore(method, method2, copy->next, range2, nranges2, n2, nlabels2, cases, range, nranges, n, nlabels) == 0) {
                InsertAfter(sw, assumeA);
                InsertAfter(assumeA, assumeB);
                *(int *)(tls_0 + 0x11504) = 1;
            } else {
                if (*(int *)(tls_0 + 0x1073c) == 2)
                    count += copy->rest[8];
                method = method2;
                Free(assumeA);
                Free(assumeB);
                cases = copy->next;
                n = n2;
            }
        }
    }
    if (method == 0) {
        if (*(int *)(tls_0 + 0x1073c) != 0 && *(int *)(tls_0 + 0x108b0) == 0)
            *(int *)(tls_0 + 0x108b0) = 1;
        return SwLinearSearch(cases, sw, n, sel, where, count, count2);
    }
    if (method == 1) {
        tls_dcd0->flags |= 0x8000;
        if (*(int *)(tls_0 + 0x1073c) != 0 && *(int *)(tls_0 + 0x108b0) == 0)
            *(int *)(tls_0 + 0x108b0) = 2;
        return SwJumpTable(cases, sw, n, 0, 0, sel, where, int64sw, probe, count, count2);
    }
    {
        long split = SwSplitList(cases, n, 0, 0) - 1;
        long left = split;
        casenode_st *mid = cases;
        Tuple *lab;

        if (split == n)
            left = split = n / 2;
        for (; split != 0; split--)
            mid = mid->next;
        lab = SwBinarySearch(mid, &a, sel, where);
        if (*(int *)(tls_0 + 0x1073c) != 0 && *(int *)(tls_0 + 0x108b0) == 0)
            *(int *)(tls_0 + 0x108b0) = 3;
        if (*(int *)(tls_0 + 0x1073c) == 2) {
            PogoSwAdjustBinarySplit(mid->t);
            b = SwChooseMethod(cases, sw, left, sel, lab, probe, count - *(long *)&mid->rest[8],
                                mid->rest[2], 0);
            InsertListAfter(b, a);
            return SwChooseMethod(mid->next, sw, n - 1 - left, sel, a, probe,
                                  *(long *)&mid->rest[8], mid->rest[3], 0);
        }
        b = SwChooseMethod(cases, sw, left, sel, lab, 0, 0, 0, 0);
        InsertListAfter(b, a);
        return SwChooseMethod(mid->next, sw, n - 1 - left, sel, a, 0, 0, 0, 0);
    }
}
