// misc: question (select) tuple building.
// @ 0x101815b0 open 78% regalloc: the frame is 4 bytes short (0x18 vs 0x1c) because one arm pointer is not spilled, register roles for br/arm1/arm2 are permuted, and the custom-ABI argument setup of MscIsQuestionable/MakeTmpQuestion/MakeUnary differs; register forcing is not available for this build 78%

struct tagFUNC;

class TupleType {
public:
    unsigned bits;                  // 0x0
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    Tuple *block;                   // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    void *field_24;                 // 0x24
    void *field_28;                 // 0x28
    void *field_2c;                 // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c
    unsigned char field_3d;         // 0x3d

    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *Copy(Tuple *t, int pool);
    static Tuple *MakeTmpQuestion(unsigned long op, TupleType type, Tuple *cond, Tuple *yes,
                                  Tuple *no, unsigned char inv,
                                  void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeReturn(unsigned long op, TupleType type, Tuple *dst, Tuple *src,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static int __fastcall ReadsVolatile(Tuple *t);
    static Tuple *Volatilize(Tuple *t, int flag);
    static void InsertBefore(Tuple *before, Tuple *t);
    static void InsertAfter(Tuple *after, Tuple *t);
};

struct QuestionInfo {
    Tuple *branch;                  // 0x00
    char pad_4[0x18];
    Tuple *field_1c;                // 0x1c
    Tuple *field_20;                // 0x20
    Tuple *field_24;                // 0x24
    unsigned char field_28;         // 0x28
};

struct tagFUNC {
    char pad_0[0x48];
    int field_48;                   // 0x48, the function's base line
};

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long offset);
extern const unsigned char TupCCInverse[];

int __fastcall MscIsQuestionable(Tuple *arm2, Tuple *def, TupleType type, Tuple *arm1,
                                 unsigned char inv, int flag, int condBit);
void __fastcall MscQuestionRemoveBranch(QuestionInfo &info);
Tuple *__fastcall FindTreeRoot(Tuple *t);
Tuple *__fastcall OptExpr(Tuple *t);

// Rewrite  if (c) goto L1; x = a; goto L2; L1: x = b; L2:  as  x = c ? b : a
Tuple *__fastcall BuildQuestion(tagFUNC *func, QuestionInfo &info, int flag)
{
    Tuple *br = info.branch;
    Tuple *dst1 = info.field_1c;
    Tuple *arm2 = info.field_20;
    Tuple *arm1 = info.field_24;
    unsigned char inv = info.field_28;

    if (!TupleType::EquivType(arm2->type, arm1->type))
        arm1 = Tuple::ChangeLeafType(arm1, arm2->type);
    char *tls = *(char **)(__readfsdword(0x2c) + (unsigned)tls_index * 4);
    *(int *)(tls + 0xdcbc) = br->line;
    if (br->line != 0)
        *(int *)(tls + 0xdcb0) = func->field_48 + br->line;
    if (!TupleType::EquivType(arm2->type, arm1->type))
        arm1 = Tuple::ChangeLeafType(arm1, arm2->type);
    *(int *)(tls + 0xdcbc) = br->line;
    if (br->line != 0)
        *(int *)(tls + 0xdcb0) = func->field_48 + br->line;

    if (MscIsQuestionable((Tuple *)((Tuple *)br->src->next->field_24)->prev, arm2, arm2->type,
                          arm1, TupCCInverse[inv], flag, (br->condition >> 5) & 1) != 0) {
        Tuple *cond = br->src;
        Tuple *copy = Tuple::Copy(arm1, 0);
        copy->block = (Tuple *)((unsigned)copy->block & ~0x2000u);
        Tuple *q = Tuple::MakeTmpQuestion(0x50b, arm2->type, cond, arm1, copy, inv,
                                          Tuple::InsertBefore, br);
        q->field_3d = (br->condition >> 5) & 1;
        if (dst1 == 0) {
            Tuple::MakeReturn(0x528, arm2->type, 0, q->dst, Tuple::InsertAfter, q);
        } else {
            Tuple *res = Tuple::MakeUnary(0x510, arm2->type, dst1, q->dst,
                                          Tuple::InsertAfter, q);
            if (Tuple::ReadsVolatile(res) != 0)
                Tuple::Volatilize(res, 0);
        }
        MscQuestionRemoveBranch(info);
        if (flag != 0 && q->prev == (Tuple *)((Tuple *)q->src->field_24)->prev)
            OptExpr(FindTreeRoot(q));
        return q;
    }
    return br;
}

