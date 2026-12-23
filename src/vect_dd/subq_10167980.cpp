// build: ltcg
// @ 0x10167980 open 83%
// vect_dd.obj: DataDependence::DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand.
// Walks the operands of a loop-bound expression and fills the coefficient record.
class Tuple;
struct tagSYM;
struct VectInfo;
struct Coefficient;
struct tagTUPLIST;

template <class T> void MscListUnlink(T *item, T **head);

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int field_10;
    int field_14;
    Tuple *prev;                // 0x18
    int field_1c;
    int field_20;
    tagSYM *sym;                // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    int field_38;
    int field_3c;
    static Tuple *Copy(Tuple *, int);
};

struct tagSYM {
    char field_0[9];
    unsigned char flags;
    char field_a[0xe];
    Tuple *definition;          // 0x18
};

struct VectInfo {
    Tuple *lowerBound;          // 0x00
    Tuple *upperBound;          // 0x04
    char field_8[0x18];
    Tuple *iv;                  // 0x20
};

struct Coefficient {
    Coefficient *next;          // 0x00
    Tuple *iv;                  // 0x04
    int field_8;                // 0x08
    int field_c;                // 0x0c
    int field_10;               // 0x10
    int field_14;               // 0x14
    unsigned char field_18, field_19, field_1a, field_1b;
};

class DataDependence {
    static unsigned char __fastcall DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand(
        Tuple *, unsigned char, Coefficient *);
};

static __forceinline int KindMask(unsigned char kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline Tuple *Definition(Tuple *operand)
{
    if (KindMask(operand->kind))
        return operand->sym->definition;
    return 0;
}

static __forceinline bool InductionVariable(Tuple *operand)
{
    if (KindMask(operand->kind)) {
        if (!Definition(operand)) {
            Tuple *link = operand->prev;
            if (link && link->prev && link->prev->kind == 0x1f)
                return ((VectInfo *)link->prev->field_3c)->iv == link;
        }
    }
    return false;
}

unsigned char __fastcall DataDependence::DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand(
    Tuple *t, unsigned char which, Coefficient *coeff)
{
    unsigned char kind;
    int one = 0;

    ++one;
    if (t->opcode == 0x52e) {
        // fall through to the operand walk
    } else if (t->opcode == 0x516) {
        coeff->field_1a = coeff->field_1a == 0xff ? 0 : 0xff;
    } else if (!((1u << which) & 6)) {
        return 0;
    }
    for (Tuple *src = t->src; src; src = src->next) {
        kind = src->kind;
        if (KindMask(kind) && src->sym->definition) {
            if (!DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand(src->sym->definition, which, coeff))
                return 0;
        } else if (InductionVariable(src)) {
            if (!coeff->field_14)
                coeff->field_14 = (int)Tuple::Copy(src, 0);
        } else if (kind == 2) {
            if (!coeff->iv)
                coeff->iv = Tuple::Copy(src, 0);
        } else if (kind == 7) {
            if (!coeff->field_10) {
                coeff->field_10 = (int)Tuple::Copy(src, 0);
                continue;
            }
        }
    }
    return 1;
}
