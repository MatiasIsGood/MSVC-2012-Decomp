// Batch 210: RgnRemoveOpleave (rgn.obj), OptFinalPeeps (optimize.obj) and MscExpandRestoreLoc (misc.obj).
// Every object file sees its own layout of the shared records, so Tuple below is one class whose members are
// unions where the three views disagree: each function uses the member its object's code reads.

struct tagFUNC;
struct tagREGION
{
    int id;                 // 0x00
    int kind;               // 0x04
};

class BottomUpInformation
{
public:
    bool get_ipIsNoReturn();
};

class TupleType
{
public:
    unsigned bits;          // 0x00
};

class Tuple
{
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    union {
        struct {
            unsigned char kind;                         // 0x0c
            unsigned char flags;                        // 0x0d
            unsigned char field_e;                      // 0x0e
            unsigned char condition;                    // 0x0f
        };
        int field_c;                                    // 0x0c: misc.obj reads a word here
    };
    TupleType type;                                     // 0x10
    int field_14;                                       // 0x14
    int field_18;                                       // 0x18
    union { void *field_1c; unsigned operandFlags; };    // 0x1c
    int field_20;                                       // 0x20
    union {                                             // 0x24
        unsigned char mode;                             //   a byte counter, or the pure-expression mode
        int field_24_int;
        struct tagSYM *sym;                             //   a leaf's symbol
    };
    int field_28;                                       // 0x28
    void *field_2c;                                     // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    int field_38;                                       // 0x38
    void *field_3c;                                     // 0x3c

    TupleType &get_tupleType();
    static int HasBranchLabel(Tuple *t);
    static Tuple *FindPrevInstrEBB(Tuple *t);
    static Tuple *FindNextInstr(Tuple *t);
    static void RemoveBranch(Tuple *t);
    static void RemoveLabel(Tuple *t);
    static int HasFallThrough(Tuple *t);
    static Tuple *FindNextLabelOrInstr(Tuple *t);
    static void InvertCBranch(Tuple *t);
    static void ReplaceBranchTarget(Tuple *t, Tuple *dest, int flag);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static void DetachInstrMemRefRegs(Tuple *t);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                              void (__fastcall *insert)(Tuple *, Tuple *), Tuple *extra);
};

unsigned long MapOpcode(unsigned long op);
extern const char g_100193d8[];
extern "C" int __cdecl memcmp(const void *, const void *, unsigned);

#pragma pack(push, 1)
struct tagSYM
{
    int field_0;               // 0x00
    void *field_4;             // 0x04
    char field_8[0x18];        // 0x08
    unsigned char field_20;     // 0x20
    char field_21[0x13];
    unsigned char field_34;     // 0x34
    union {
        char field_35[6];       // 0x35
        struct {
            char field_35_2[2];
            Tuple *label;       // 0x37
        };
    };
    unsigned field_3b_low : 15;  // 0x3b
    unsigned isReg : 1;         // bit 15
    char field_3f[0x19];        // 0x3f
    void *field_58;            // 0x58
};
#pragma pack(pop)

struct RgnBranchInfo
{
    char field_0[0x3f];
    int field_3f;           // 0x3f
    char field_43[4];
    unsigned char field_47; // 0x47
};

// What Tuple::field_1c points at in rgn.obj.
struct RgnOperandRec
{
    char field_0[4];
    int field_4;            // 0x04
};

// What tagSYM::field_58 points at: the bottom-up state of the symbol at 0x50.
struct RgnSymTarget
{
    char field_0[0x50];
    BottomUpInformation bottomUp; // 0x50
};

// The instruction list of a function, as rgn.obj reads it.
struct RgnInstrList
{
    char field_0[0x1c];
    Tuple *field_1c;        // 0x1c
};

struct RgnEndList
{
    char field_0[0x20];
    Tuple *field_20;        // 0x20
};

struct RgnFuncInfo
{
    RgnInstrList *field_0;
    RgnEndList *field_4;
};

struct tagFUNC
{
    char field_0[8];
    RgnFuncInfo *field_8;   // 0x08
    char field_c[0x20];
    tagREGION *root;        // 0x2c
};

static __forceinline bool IsBranchOpcode(int op)
{
    if (op == 0x54d)
        return true;
    if (op <= 0x5bb)
        return false;
    if (op >= 0x71d)
        return false;
    if (op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
        return false;
    return true;
}

// @ 0x10118dd0 open 87% regalloc: the original holds the loop limit in eax and next in ebx and shares one branch-removal block; this build spills the flag and merges the walk-back
void RgnRemoveOpleave(tagFUNC *func, int)
{
    int count = 0;
    for (Tuple *t = func->field_8->field_0->field_1c; t; t = t->next) {
        if (t->kind == 0x16 && t->opcode == 0x59f)
            ++count;
        t->mode = (unsigned char)count;
    }

    Tuple *end = func->field_8->field_4->field_20;
    Tuple *next = 0, *saved = 0, *p, *nx, *x, *a, *b, *q, *r;
    int removed;
    for (Tuple *t = func->field_8->field_0->field_1c->next; t != end; t = next) {
        saved = next = t->next;
        if (t->opcode != 0x54f)
            continue;
        removed = 0;
        p = t;
        if (Tuple::HasBranchLabel(t)) {
            do
                p = Tuple::FindPrevInstrEBB(p);
            while (p && p->opcode == 0x54d);

            nx = Tuple::FindNextInstr(t);
            if (func->root->kind == 6 || ((RgnOperandRec *)t->field_1c)->field_4 == 5) {
                removed = 1;
            } else {
                x = t->src->sym->label;
                if (nx == Tuple::FindNextInstr(x) && (!nx || t->mode == nx->mode))
                    removed = 1;
            }
            if (!removed) {
                if (p) {
                    if ((p->flags & 1) && !Tuple::HasFallThrough(p)) {
                        removed = 1;
                    } else {
                        if (p->kind == 0xe) {
                            if (p->src->kind == 4 && p->src->sym->field_34 == 4) {
                                if (p->src->sym->field_20 & 0x80) {
                                    removed = 1;
                                } else {
                                    if (p->src->sym->field_34 == 4 && p->src->sym->isReg
                                        && ((RgnSymTarget *)p->src->sym->field_58)->bottomUp.get_ipIsNoReturn())
                                        removed = 1;
                                    if (!removed
                                        && memcmp(p->src->sym->field_4, g_100193d8, 14) == 0)
                                        removed = 1;
                                }
                            }
                        }
                        if (p->kind == 0x11) {
                            if (p->field_3c != 0 || IsBranchOpcode(p->opcode)) {
                                if (Tuple::HasBranchLabel(p)) {
                                    unsigned char k = p->condition & 0x1f;
                                    if (k != 0 && k < 0x11) {
                                        a = Tuple::FindNextInstr(p->src->sym->label);
                                        b = Tuple::FindNextInstr(t);
                                        if (b == a && a->mode == t->mode) {
                                            Tuple::InvertCBranch(p);
                                            Tuple::ReplaceBranchTarget(p, t->src->sym->label, 0);
                                            Tuple::RemoveBranch(t);
                                            removed = 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                if (!removed) {
                    r = t->src->sym->label;
                    if (Tuple::FindNextLabelOrInstr(t) == r && r->mode == t->mode) {
                        Tuple::RemoveBranch(t);
                        continue;
                    }
                }
            }
        }
        if (removed) {
            Tuple::RemoveBranch(t);
            q = t->src->sym->label;
            RgnBranchInfo *info = (RgnBranchInfo *)q->field_2c;
            if (info->field_3f == 0 && !(info->field_47 & 1)) {
                if (next == q)
                    next = q->next;
                else
                    next = saved;
                Tuple::RemoveLabel(q);
            }
        } else {
            t->opcode = (int)MapOpcode(0x103);
            t->flags &= ~8;
        }
    }
}

