// Functions of bp.obj, sehgenw.obj and ptinl.obj. The instruction list and the
// thread state are declared here as each function reads them.

class TupleType {
public:
    unsigned bits;           // 0x00
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagBLOCKLIST;
struct tagBV;
struct tagSEHINFO;
struct casenode_st;
struct tagPROBEINFO;

class Tuple {
public:
    void *vtable;                                      // 0x00
    Tuple *next;                                       // 0x04
    int opcode;                                        // 0x08
    unsigned char kind;                                // 0x0c
    unsigned char flags;                               // 0x0d
    unsigned char field_e;                             // 0x0e
    unsigned char condition;                           // 0x0f
    TupleType type;                                    // 0x10
    int field_14;                                      // 0x14
    union { Tuple *prev; Tuple *ud_link; };             // 0x18
    union { tagBLOCK *block; unsigned field_1c; };      // 0x1c
    unsigned short line;                               // 0x20
    unsigned short field_22;                            // 0x22
    union { int field_24; tagSYM *sym; };               // 0x24
    int field_28;                                      // 0x28
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };  // 0x2c
    Tuple *src;                                        // 0x30
    Tuple *dst;                                        // 0x34
    int field_38;                                      // 0x38
    union { int field_3c; Tuple *condSetterList; };     // 0x3c
    int field_40;                                      // 0x40
    int field_44;                                      // 0x44
    unsigned short field_48;                           // 0x48
    unsigned short field_4a;                            // 0x4a
    int field_4c;                                      // 0x4c
    int field_50;                                      // 0x50
    int field_54;                                      // 0x54

    static Tuple *__fastcall FindNext(Tuple *, unsigned char);
    static Tuple *__fastcall FindNextLabelOrInstr(Tuple *);
    static Tuple *__fastcall MakeLabel(tagSYMBOL *);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
    static void __fastcall InsertAfter(Tuple *, Tuple *);
    static void __fastcall ReplaceBranchTarget(Tuple *, Tuple *, int);
    static void __fastcall MoveRangeBefore(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *,
                                        void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeIntConst(TupleType, __int64);
    static Tuple *__fastcall MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                                       void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *,
                                            void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeTmpVar(TupleType);
    static Tuple *__fastcall FindDstSym(Tuple *, tagSYM *);
    static void __fastcall Remove(Tuple *, int);
    static Tuple *__fastcall FindOrMakeAnAdjacentLabel(Tuple *);
};

// A symbol, as the tuple fields see it
#pragma pack(push, 1)
struct tagSYM {
    char field_0[8];         // 0x00
    int field_8;             // 0x08
    char field_c[0x2b];      // 0x0c
    Tuple *label;            // 0x37
};
#pragma pack(pop)

extern TupleType g_103ea4a0;
extern TupleType g_103fa150;
char *__fastcall getmem(unsigned, unsigned);

// ---- bp.obj: BpBlockProbabilities ----

// The edge of a block's successor list
struct Edge {
    Edge *next;              // 0x00
    int field_4;             // 0x04
    tagBLOCK *from;          // 0x08
    tagBLOCK *to;            // 0x0c
    char field_10[0x18];     // 0x10
    __int64 probability;     // 0x28
};

// The basic block, as these functions read it
struct tagBLOCK {
    tagBLOCK *next;          // 0x00
    char field_4[8];         // 0x04
    Edge *succs;             // 0x0c
    char field_10[8];        // 0x10
    unsigned char field_18;  // 0x18
    char field_19[3];        // 0x19
    Tuple *first;            // 0x1c
    Tuple *end;              // 0x20
    char field_24[0x94];     // 0x24
    unsigned id;             // 0xb8
    char field_bc[0x14];     // 0xbc
    int field_d0;            // 0xd0
    int field_d4;            // 0xd4
};

// The compiler thread state, laid out from offset 0 as the original reads it.
struct CommonState {
    CommonState *next;       // 0x00
    int state;               // 0x04
    int last;                // 0x08
};
struct DbListEntry {
    DbListEntry *next;       // 0x00
    tagSYM *field_4;         // 0x04
    __int64 count;           // 0x08
    char field_10[0xc];      // 0x10
    Tuple *field_1c;         // 0x1c
};
struct ThreadBlock {
    char field_0[0xdb14];
    Tuple *field_db14;       // 0xdb14
    char field_db18[0x34];
    DbListEntry *field_db4c; // 0xdb4c
    char field_db50[0xdd48 - 0xdb50];
    int field_dd48;          // 0xdd48
    char field_dd4c[0x1073c - 0xdd4c];
    int field_1073c;         // 0x1073c
    char field_10740[0x12988 - 0x10740];
    CommonState *field_12988; // 0x12988
    CommonState *field_1298c; // 0x1298c
    int field_12990;         // 0x12990
    char field_12994[0x129a4 - 0x12994];
    tagSEHINFO *field_129a4;  // 0x129a4
    tagSEHINFO *field_129a8;  // 0x129a8
};
__declspec(thread) ThreadBlock tls_0;

// One branch-prediction heuristic and the profile bits it sets
typedef int (__fastcall *BpTestFn)(tagBLOCK *, tagBLOCK *);
struct BpHeuristic {
    double weight;           // 0x00
    BpTestFn test;           // 0x08
    int maskA;               // 0x10
    int maskB;               // 0x14
    int field_18;            // 0x18
    int field_1c;            // 0x1c
};
extern BpHeuristic g_100061b8[];

double DSCombine(double a, double b);
void __fastcall BpAnnotateBranchTuple(Tuple *, tagBLOCK *);
void __fastcall BpAnnotateSwitchTuple(Tuple *, tagBLOCK *);

// The opcodes the pogo pass treats apart from ordinary branches
static __forceinline int BpIsEhOpcode(unsigned op)
{
    return op <= 0x5bb || op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline void BpSpreadEvenly(Edge *e, int n)
{
    int share = 100000000 / n;
    for (; e; e = e->next)
        e->probability = share;
}

// @ 0x10082a10 open 84% regalloc: the heuristic table is materialized in a register instead of indexed absolutely, the edge cursor and back count land in other registers, and the frame is 0x10 smaller
void __fastcall BpBlockProbabilities(tagBLOCK *block)
{
    int hasProfile = tls_0.field_1073c == 0;
    Tuple *branch = block->end->prev;
    Edge *first = block->succs;
    int n = 0, back = 0;
    for (Edge *e = first; e; e = e->next) {
        if (e->from->id >= e->to->id)
            back++;
        n++;
    }
    if (n < 2) {
        if (n == 1)
            first->probability = 100000000;
        return;
    }
    if (back != 0) {
        if (back < n) {
            for (Edge *e = first; e; e = e->next) {
                if (e->from->id >= e->to->id)
                    e->probability = 0x53ec600 / back;
                else
                    e->probability = 0xb71b00 / (n - back);
            }
            if (!hasProfile)
                return;
            block->field_d4 = 0;
            block->field_d0 = 0x80;
        } else {
            BpSpreadEvenly(first, n);
        }
    } else if (n > 2) {
        BpSpreadEvenly(first, n);
    } else {
        // Two successors and no back edge: ask the heuristics how the branch splits
        double p = 0.5;
        int bitsA = 0, bitsB = 0;
        tagBLOCK *target = block->next;
        if (branch->kind != 0x11 ||
            (!branch->field_3c && branch->opcode != 0x54d && !BpIsEhOpcode(branch->opcode)))
            target = first->to;
        Edge *match;
        Edge *other = 0;
        tagBLOCK *otherTarget = 0;
        for (Edge *e = first; e; e = e->next) {
            if (e->to == target) {
                match = e;
            } else {
                otherTarget = e->to;
                other = e;
            }
        }
        if (!otherTarget) {
            BpSpreadEvenly(first, n);
        } else {
            for (int i = 0; i < 10; i++) {
                int r = g_100061b8[i].test(block, otherTarget);
                if (r != -1) {
                    p = DSCombine(p, r == 1 ? g_100061b8[i].weight : 1.0 - g_100061b8[i].weight);
                    bitsA |= g_100061b8[i].maskA;
                    bitsB |= g_100061b8[i].maskB;
                }
            }
            int q = (int)(p * 100000000.0);
            other->probability = q;
            match->probability = 100000000 - q;
            if (!hasProfile)
                return;
            block->field_d0 = bitsA;
            block->field_d4 = bitsB;
        }
    }
    if (!hasProfile)
        return;
    if (branch->kind == 0x11) {
        if (branch->field_3c || branch->opcode == 0x54d || !BpIsEhOpcode(branch->opcode))
            BpAnnotateBranchTuple(branch, block);
    } else if (branch->kind == 0x13) {
        BpAnnotateSwitchTuple(branch, block);
    }
}

// ---- sehgenw.obj: ComEhRecalcStates - recompute the EH state of every tuple ----

// A tuple's EH record, and the sub-records it points at
struct EhState {
    char field_0[0x10];      // 0x00
    int field_10;            // 0x10
    int field_14;            // 0x14
    int field_18;            // 0x18
    char field_1c[0xc];      // 0x1c
    int field_28;            // 0x28
    int field_2c;            // 0x2c
};
struct tagSEHINFO {
    union {
        tagSEHINFO *nextLink;   // 0x00: a list link
        EhState *state;         // 0x00: the state record
    };
    EhState *field_8;        // 0x08
    int field_c;             // 0x0c
    EhState *field_10;       // 0x10
    int field_14;            // 0x14
    int field_18;            // 0x18
    char field_1c[4];        // 0x1c
    Tuple *field_20;         // 0x20
    char field_24[0x1c];     // 0x24
    unsigned flags;          // 0x40
};

struct tagBLOCKLIST {
    tagBLOCK *first;         // 0x00
    tagBLOCK *last;          // 0x04
};
struct tagFUNC {
    char field_0[8];
    tagBLOCKLIST *blocks;    // 0x08
};

// What a label tuple's field_2c points at; only the EH state is written here.
#pragma pack(push, 1)
struct LabelInfo {
    char field_0[0x3b];
    int ehState;             // 0x3b
};
#pragma pack(pop)

int __fastcall ComEHState();
int __fastcall ComEHStatePush();
tagSEHINFO *__fastcall TCFenclosingSEHTry();
tagSEHINFO *__fastcall TCFenclosingSEHTryOrHandler();
tagSEHINFO *__fastcall TCFgetCatch();
void __fastcall TCFpushSEH(tagSEHINFO *);
void __fastcall TCFpushCatch(tagSEHINFO *);
tagSYMBOL *__fastcall newlabel();
unsigned long __fastcall MapOpcode(unsigned long);

static __forceinline CommonState *EhPop()
{
    CommonState *p = tls_0.field_1298c;
    tls_0.field_1298c = p->next;
    p->next = tls_0.field_12988;
    tls_0.field_12988 = p;
    return p;
}

static __forceinline void EhPushFree(tagSEHINFO *p)
{
    tls_0.field_129a4 = p->nextLink;
    p->nextLink = tls_0.field_129a8;
    tls_0.field_129a8 = p;
}

// @ 0x10183b80 open 89% other: the jump tables are local labels instead of g_10183d90/g_10183d68, the TLS base load is relocated, and the frame is 4 bytes smaller
void __fastcall ComEhRecalcStates(tagFUNC *func)
{
    tls_0.field_1298c = 0;
    tls_0.field_12988 = 0;
    tls_0.field_12990 = tls_0.field_dd48;
    tls_0.field_129a8 = 0;
    tls_0.field_129a4 = 0;
    Tuple *end = func->blocks->last->end;
    Tuple *t = func->blocks->first->first->next;
    while (t != end) {
        Tuple *next = t->next;
        switch (t->opcode) {
        case 0x548: {
            Tuple *found = Tuple::FindNextLabelOrInstr(t);
            if (found == t->src->sym->label) {
                int depth = 0;
                Tuple *u;
                for (u = found->next; u; u = u->next) {
                    if (u->kind == 0x16) {
                        if (u->opcode == 0x5a3)
                            depth++;
                        else if (u->opcode == 0x5a4)
                            depth--;
                    } else if (u->flags & 1) {
                        if (u->opcode == 0x547 && depth == 0)
                            break;
                        if (u->opcode == 0x548 && Tuple::FindNextLabelOrInstr(u) != u->src->sym->label)
                            break;
                    }
                }
                tagSEHINFO *entry = ((tagSEHINFO *)TCFgetCatch())->nextLink;
                while (entry->nextLink)
                    entry = entry->nextLink;
                Tuple *where = Tuple::FindNextLabelOrInstr(entry->field_20);
                Tuple *label = Tuple::MakeLabel(newlabel());
                Tuple::InsertBefore(where, label);
                Tuple::ReplaceBranchTarget(t, label, 0);
                Tuple::MoveRangeBefore(where, found, u);
            } else {
                t->opcode = MapOpcode(0x547);
            }
            break;
        }
        case 0x57e:
            TCFpushCatch((tagSEHINFO *)t->field_3c);
            break;
        case 0x589:
            EhPushFree(tls_0.field_129a4);
            break;
        }
        t = next;
    }
    for (t = func->blocks->first->first; t; t = t->next) {
        if (t->kind == 0x1a) {
            ((LabelInfo *)t->field_2c)->ehState = ComEHState();
        } else if (t->kind == 0x14) {
            tagSEHINFO *r;
            switch (t->opcode) {
            case 0x56d:
                r = (tagSEHINFO *)t->field_3c;
                tagSEHINFO *enclosing;
                r->field_c = ComEHStatePush();
                enclosing = TCFenclosingSEHTry();
                r->field_14 = enclosing ? enclosing->field_c : tls_0.field_dd48;
                enclosing = TCFenclosingSEHTryOrHandler();
                r->field_18 = enclosing ? enclosing->field_c : tls_0.field_dd48;
                TCFpushSEH(r);
                r->flags &= ~8;
                break;
            case 0x56e:
                EhPop();
                ((tagSEHINFO *)t->field_3c)->flags |= 8;
                break;
            case 0x570:
            case 0x572:
                ((tagSEHINFO *)t->field_3c)->flags &= ~8;
                EhPop();
                break;
            case 0x57e:
                ((tagSEHINFO *)t->field_3c)->field_10->field_10 = ComEHStatePush();
                break;
            case 0x57f:
                ((tagSEHINFO *)t->field_3c)->state->field_2c = ComEHStatePush();
                break;
            case 0x580:
                ((tagSEHINFO *)t->field_3c)->field_10->field_14 = EhPop()->last;
                break;
            case 0x586:
            case 0x58b:
                ((tagSEHINFO *)t->field_3c)->field_8->field_18 = ComEHStatePush();
                break;
            case 0x587:
            case 0x58c:
                ((tagSEHINFO *)t->field_3c)->field_8->field_14 = EhPop()->last;
                break;
            case 0x589:
                ((tagSEHINFO *)t->field_3c)->state->field_28 = EhPop()->last;
                break;
            }
        }
    }
}

// ---- ptinl.obj: PtInlFinishRemainder ----

struct tagBV {
    char field_0[4];
    unsigned char field_4;   // 0x04
};
struct PROBEINFO {
    char field_0[0x16];
    unsigned short field_16; // 0x16
    char field_18[8];
    int field_20;           // 0x20
    int field_24;           // 0x24
    int field_28;           // 0x28
    int field_2c;           // 0x2c
};
struct casenode_st {
    casenode_st *next;      // 0x00
    casenode_st *field_4;    // 0x04
    int field_8;            // 0x08
    int field_c;            // 0x0c
    int field_10;           // 0x10
    int field_14;           // 0x14
    Tuple *field_18;        // 0x18
    char field_1c[0x2c];
};

tagBV *__fastcall BvAllocPbv(int);
void __fastcall SbvFree(tagBV *);
void __fastcall PtInlCodeMotion(tagFUNC *, tagBLOCKLIST **, unsigned long *);
void __fastcall PtInlFindRemainderParams(tagFUNC *, tagBLOCKLIST *, tagBV *, tagBV *);
Tuple *__fastcall PtInlUpdateEntryParamList(tagFUNC *, Tuple *, tagBV *, tagBV *, tagBV *, unsigned long);
void __fastcall PtInlClearFuncAttribs(tagFUNC *);
void __fastcall RdrSetXmmFlagsFromTuple(tagFUNC *, Tuple *);
void __fastcall PtInlKeepBlock(tagFUNC *, tagBLOCK *, Tuple *, tagBV *, tagBV *);
void __fastcall PtInlDeleteBlock(tagFUNC *, tagBLOCK *, Tuple **, int);
unsigned int __fastcall PogoGetProfileCount(int, __int64 *);
PROBEINFO *__fastcall PogoSetBranchInfo(Tuple *, int, unsigned);
Tuple *__fastcall SwGenSwitch(casenode_st *, Tuple *);

// @ 0x1017e630 open 80% regalloc: the TupleType global is loaded through a register, stack slots differ, and the cold pogo code is a best-effort shape
void __fastcall PtInlFinishRemainder(tagFUNC *func, tagBLOCKLIST *list, unsigned long limit)
{
    Tuple *end = Tuple::FindNext(list->first->first, 0x17);
    if (tls_0.field_db4c) {
        for (DbListEntry *entry = tls_0.field_db4c; entry; entry = entry->next)
            for (Tuple *u = end->next; u; u = u->next) {
                if (!(u->flags & 1))
                    continue;
                if (Tuple::FindDstSym(u, entry->field_4)) {
                    Tuple::Remove(u, 0);
                    break;
                }
            }
    } else {
        if (!tls_0.field_1073c)
            PtInlCodeMotion(func, &list, &limit);
    }
    tagBLOCKLIST *current = list;
    tagBV *bv1 = BvAllocPbv(9);
    bv1->field_4 = 9;
    tagBV *bv2 = BvAllocPbv(9);
    bv2->field_4 = 9;
    PtInlFindRemainderParams(func, current, bv1, bv2);
    tagBV *bv3 = BvAllocPbv(9);
    bv3->field_4 = 9;
    Tuple *params = PtInlUpdateEntryParamList(func, end, bv1, bv2, bv3, limit);
    SbvFree(bv1);
    PtInlClearFuncAttribs(func);
    Tuple *kept = 0;
    for (Tuple *u = (Tuple *)end->field_2c; u; u = u->next)
        RdrSetXmmFlagsFromTuple(func, u);
    tagBLOCK *b = func->blocks->first->next;
    tagBLOCK *stop = func->blocks->last->next;
    while (b != stop) {
        tagBLOCK *nb = b->next;
        if (b->field_18 & 2) {
            PtInlKeepBlock(func, b, kept, bv2, bv3);
            kept = 0;
        } else {
            PtInlDeleteBlock(func, b, &kept, 1);
        }
        b = nb;
    }
    SbvFree(bv2);
    SbvFree(bv3);
    tls_0.field_db14 = end;
    if (tls_0.field_db4c) {
        for (DbListEntry *entry = tls_0.field_db4c; entry; entry = entry->next) {
            Tuple *un = Tuple::MakeUnary(0x510, g_103ea4a0,
                                        Tuple::MakeSym(0x4fc, g_103ea4a0, entry->field_4),
                                        Tuple::MakeIntConst(g_103ea4a0, (__int64)tls_0.field_db14),
                                        Tuple::InsertAfter, 0);
            tls_0.field_db14 = un;
            un->line = 0;
            un->dst->field_1c |= 0x2000;
        }
    } else if (limit > 1) {
        Tuple *branchTuple = func->blocks->first->end->prev;
        if (tls_0.field_1073c == 2) {
            __int64 remaining = 0;
            PogoGetProfileCount(0, &remaining);
            int index = 0;
            for (DbListEntry *entry = tls_0.field_db4c; entry; entry = entry->next) {
                if (entry->field_4) {
                    Tuple *cmp = Tuple::MakeTmpCompare(0x53d, g_103ea4a0, params,
                            Tuple::MakeIntConst(g_103ea4a0, index), Tuple::InsertAfter, branchTuple);
                    Tuple *br = Tuple::MakeBranch(0x546, 1,
                            Tuple::FindOrMakeAnAdjacentLabel(entry->next->field_1c),
                            cmp->dst, cmp, Tuple::InsertAfter, cmp);
                    PROBEINFO *info = PogoSetBranchInfo(br, 3, 0);
                    __int64 count = entry->count;
                    info->field_20 = (int)count;
                    info->field_24 = (int)(count >> 32);
                    remaining -= count;
                    info->field_28 = (int)remaining;
                    info->field_2c = (int)(remaining >> 32);
                    info->field_16 |= 0x10;
                } else {
                    Tuple::MakeBranch(0x547, 0,
                            Tuple::FindOrMakeAnAdjacentLabel(entry->next->field_1c),
                            0, 0, Tuple::InsertAfter, branchTuple);
                }
                index++;
            }
        } else {
            casenode_st *head = 0, *tail = 0;
            int n = 0;
            for (DbListEntry *entry = tls_0.field_db4c; entry; entry = entry->next) {
                casenode_st *node = (casenode_st *)getmem(8, 0x48);
                node->field_4 = tail;
                if (tail)
                    tail->next = node;
                else
                    head = node;
                node->field_14 = 0;
                node->field_c = 0;
                node->field_10 = n;
                node->field_8 = n;
                node->field_18 = Tuple::FindOrMakeAnAdjacentLabel(entry->next->field_1c);
                node->next = 0;
                n++;
                tail = node;
            }
            Tuple *tmp = Tuple::MakeTmpVar(g_103ea4a0);
            Tuple *un = Tuple::MakeUnary(0x510, g_103ea4a0, tmp, params,
                                        Tuple::InsertBefore, func->blocks->first->end);
            SwGenSwitch(head, un);
        }
    }
    Tuple *label = Tuple::FindOrMakeAnAdjacentLabel(current->first->first);
    Tuple::MakeBranch(0x547, 0, label, 0, 0, Tuple::InsertBefore, func->blocks->first->end);
}
