enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    // TupleType arguments are copy-constructed into their stack slots.
    TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;
};

// The strides of an unrolled loop (lur.obj): the step of an induction variable, and the code that adds n steps at once.
class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    unsigned field_14;
    Tuple *prev;                    // 0x18
    unsigned field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    unsigned field_24;
    __int64 ival;                   // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, Insert insert, Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Insert insert, Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
};

struct tagLUR {
    unsigned char field_0[0x44];
    Tuple *step;                    // 0x44: the constant the induction variable grows by
    Tuple *iv;                      // 0x48
};

// A secondary induction variable of the loop.
struct tagSEC {
    Tuple *iv;                      // 0x00
    Tuple *step;                    // 0x04
    unsigned char field_8[0x14 - 8];
    tagSEC *next;                   // 0x14
};

struct tagLOOP {
    unsigned char field_0[0x40];
    tagLUR *lur;                    // 0x40
    tagSEC *secondary;              // 0x44
};

struct tagCONS_CELL {
    Tuple *tuple;                   // 0x00
    void *field_4;
    tagCONS_CELL *next;             // 0x08
};

// The thread's state from offset 8 on.
struct LurThreadState {
    char field_0[0xf5a7];
    unsigned char field_f5a7;       // 0xf5a7: a conversion may end the cycle
};
extern __declspec(thread) LurThreadState tls_8;

void LurRestoreIvStrides(tagLOOP *loop);
int LurCanRenameSecondaryIV(tagSEC *sec);
int LurAdmissibleConstIvInc(Tuple *t);
__int64 LurObtainConstIvInc(Tuple *t, Tuple **constant);
Tuple *LurNegate(Tuple *t);

// The step of the induction variable whose cycle of definitions is given: the constant, and its value in *step.
// @ 0x10089be0 open 78%
Tuple *LurDeriveStep(tagCONS_CELL *cycle, __int64 *step)
{
    int phis = 0;
    Tuple *constant = 0;
    Tuple *increment = 0;
    *step = 0;
    for (; cycle; cycle = cycle->next) {
        LurThreadState *state = &tls_8;
        if (state->field_f5a7 && cycle->tuple->opcode == 0x514 && !cycle->next)
            break;
        Tuple *t = cycle->tuple;
        if (t->opcode != 0x510 && t->opcode != 0x529 && t->opcode != 0x52c && t->opcode != 0x52d)
            return 0;
        if (t->opcode == 0x529) {
            if (++phis > 2)
                return 0;
        }
        if (t->opcode == 0x52c || t->opcode == 0x52d) {
            if (increment || (increment = t, !LurAdmissibleConstIvInc(t))) {
                *step = 0;
                return 0;
            }
            if (t->opcode == 0x52c) {
                *step += LurObtainConstIvInc(t, &constant);
            } else {
                if (t->src->next->kind != 7)
                    return 0;
                *step -= LurObtainConstIvInc(t, &constant);
            }
        }
    }
    if (*step == 0 || *step != (int)*step) {
        *step = 0;
        return 0;
    }
    if (increment->opcode == 0x52c)
        return constant;
    return LurNegate(constant);
}

// Adds n steps to the induction variable after `where`, and to every secondary one that may be renamed.
// @ 0x10173850 open 93%
Tuple *LurGenerateNewStrideCode(tagLOOP *loop, int n, Tuple *stride, Tuple *, Tuple *where)
{
    LurRestoreIvStrides(loop);
    Tuple *iv = loop->lur->iv;
    __int64 step = loop->lur->step->ival;
    Tuple *sum = Tuple::MakeTmpBinary(0x52c, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                      Tuple::MakeIntConst(iv->type, n * step), Tuple::InsertAfter, where);
    sum->line = stride->line;
    Tuple *dst = sum->dst;
    Tuple *move = Tuple::MakeUnary(0x510, dst->type, Tuple::Copy(iv, MEMPOOL_DEFAULT), dst, Tuple::InsertAfter, sum);
    move->line = sum->line;
    for (tagSEC *sec = loop->secondary; sec; sec = sec->next) {
        if (LurCanRenameSecondaryIV(sec)) {
            iv = sec->iv;
            sum = Tuple::MakeTmpBinary(0x52c, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                       Tuple::MakeIntConst(iv->type, n * sec->step->ival), Tuple::InsertBefore,
                                       move->prev);
            sum->line = move->line;
            dst = sum->dst;
            Tuple::MakeUnary(0x510, dst->type, Tuple::Copy(iv, MEMPOOL_DEFAULT), dst, Tuple::InsertAfter, sum)->line =
                sum->line;
        }
    }
    return move;
}
