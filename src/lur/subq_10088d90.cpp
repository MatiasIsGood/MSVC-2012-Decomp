// @ 0x10088d90 open 4%
struct tagLOOP;
class Tuple;

enum LUR_ANALYSIS_RESULT { LUR_ANALYSIS_NONE = 0 };

extern int NoCodeGenPass;
extern __declspec(thread) char tls_0[];

struct TlsLoopState {
    char pad_0[0xefcc];
    Tuple *field_efcc;      // +0xefcc
    int field_efd0;         // +0xefd0
    char pad_efd4[0xf5af - 0xefd4];
    unsigned char field_f5ad;  // +0xf5ad
    char pad_f5ae[2];
    unsigned char field_f5b0;   // +0xf5b0
};

typedef int (*LurInsertFn)(Tuple *, Tuple *);

struct TupleType {
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};
struct tagSymLike {
    char pad_0[8];
    unsigned char field_8;
    unsigned char field_9;
    char pad_a[2];
    void *field_c;
    int field_10;
};

class Tuple {
public:
    void *field_0;
    Tuple *next;        // +4
    int opcode;         // +8
    unsigned char kind; // +0xc
    unsigned char flags; // +0xd
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;     // +0x10
    int field_14;       // +0x14
    Tuple *prev;        // +0x18
    char pad_1c[8];
    tagSymLike *field_24;  // +0x24
    Tuple *field_28;    // +0x28
    Tuple *field_2c;    // +0x2c
    Tuple *src;         // +0x30
    Tuple *dst;         // +0x34
    int field_38;       // +0x38
    int field_3c;       // +0x3c
    int field_40;       // +0x40
    int field_44;       // +0x44
    unsigned short field_48;  // +0x48
    unsigned short field_4a;
    int field_4c;       // +0x4c
    int field_50;       // +0x50

    static Tuple *Copy(Tuple *t, int pool);
    static Tuple *FindUse(Tuple *t, Tuple **out);
};

extern int LurStillInLoop(tagLOOP *, Tuple *);
extern int LurTmpRestrictToSi32(Tuple *);
extern int LurGatherCycle(tagLOOP *, Tuple *);
extern int LurDeriveInitial(tagLOOP *, Tuple *, int, int *, int *, int *);
extern int LurDeriveStep(tagLOOP *, Tuple *, Tuple **);
extern int LurDeriveFinal(Tuple *, Tuple **, Tuple **);
extern int LurPostIncremented(Tuple *, Tuple *, Tuple *, Tuple *, int);
extern int LurAdmissibleConstIvInc(Tuple *);
extern int LurTupIsRegionConstWithAnalysis(tagLOOP *, Tuple *, int *, int);
extern int EquivType(TupleType *, TupleType *);
extern void *getmem(int pool, int size);
extern int alldiv(int, int, int, int);

int LurLinearTestWithAnalysis(tagLOOP *loop, Tuple *t, __int64 *pval, LUR_ANALYSIS_RESULT *analysis, Tuple **out)
{
    TlsLoopState *st = (TlsLoopState *)tls_0;
    Tuple *src = t->src;
    Tuple *p = src->next;
    Tuple *q;
    int found = 0;

    *pval = 0;
    *analysis = LUR_ANALYSIS_NONE;
    *out = 0;
    if (src->kind == 7)
        return 0;
    if (p->kind == 7)
        return 0;
    if (NoCodeGenPass)
        return 0;
    if (p->kind == 1) {
        q = p;
    } else if (p->kind == 2) {
        if (p->field_24->field_10 != 0)
            return 0;
        q = p;
    } else
        return 0;
    if (!q->prev)
        return 0;

    if ((t->kind == 1 || t->kind == 2) && q->field_24->field_10 == 0 && !q->prev)
        return 0;
    if (!found)
        return 0;

    st->field_efcc = 0;
    st->field_efd0 = 0;
    LurGatherCycle(loop, q);
    if (!st->field_efcc)
        return 0;
    if (!LurDeriveInitial(loop, q, 0, 0, 0, 0))
        return 0;
    if (!LurDeriveStep(loop, q, 0))
        return 0;
    if (!LurDeriveFinal(q, 0, 0))
        return 0;
    if (!LurPostIncremented(q, q, q, q, 0))
        return 0;
    {
        Tuple *node = (Tuple *)getmem(0x16, 0x68);
        node->field_48 = (unsigned short)(unsigned long)Tuple::Copy(t->dst, 0);
        node->field_38 = (int)Tuple::Copy(q, 0);
        node->field_3c = t->field_3c;
        node->field_40 = (int)Tuple::Copy(q, 0);
        node->field_44 = (int)Tuple::Copy(q, 0);
        node->field_4c = t->field_4c;
        node->field_50 = t->field_50;
        *analysis = LUR_ANALYSIS_NONE;
    }
    return 1;
}
