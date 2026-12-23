// @ 0x1008ad50 open 66% regalloc: profile-moved cold blocks and register/spill assignment; the cc dispatch, LurGenBinary chain and secondary-IV loop are in place
// build: ltcg
// LurCalculateFinalValues: the final induction-variable values after unrolling.

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
};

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
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *a, Insert insert, Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void ChangeSDSUtoSDMU(Tuple *t);
};

struct tagLUR {
    unsigned char field_0[0x38];
    Tuple *init;                    // 0x38
    Tuple *field_3c;
    Tuple *limit;                   // 0x40
    Tuple *step;                    // 0x44
    Tuple *iv;                      // 0x48
};

// A secondary induction variable of the loop.
struct tagSEC {
    Tuple *iv;                      // 0x00
    Tuple *step;                    // 0x04
    unsigned field_8;
    unsigned field_c;
    unsigned field_10;
    tagSEC *next;                   // 0x14
};

struct tagLOOP {
    unsigned char field_0[0x40];
    tagLUR *lur;                    // 0x40
    tagSEC *secondary;              // 0x44
};

Tuple *__fastcall LurGenBinary(int, int, Tuple *, Tuple *, Tuple *);
int __fastcall LurCanRenameSecondaryIV(tagSEC *);

void __fastcall LurCalculateFinalValues(tagLOOP *loop, unsigned char cc, Tuple *where)
{
    tagLUR *lur = loop->lur;
    Tuple *init = lur->init;
    Tuple *limit = lur->limit;
    Tuple *step = lur->step;
    Tuple *d;
    Tuple *t;
    Tuple *last;
    Tuple *cnt;
    __int64 sv = step->ival;

    if (cc == 5) {
        d = LurGenBinary(0x52d, 0, limit, init, where);
        d = LurGenBinary(0x52c, 0, d->dst, step, where);
        cnt = LurGenBinary(0x534, 0, d->dst, step, where);
    } else {
        if (cc == 3) {
            d = LurGenBinary(0x52d, 0, limit, init, where);
            d->line = where->line;
            d = LurGenBinary(0x52c, 0, d->dst, Tuple::MakeIntConst(step->type, sv - 1), where);
        } else if (cc == 6) {
            d = LurGenBinary(0x52d, 0, Tuple::MakeIntConst(step->type, -sv), init, where);
            d = LurGenBinary(0x52c, 0, d->dst, limit, where);
        } else {
            d = LurGenBinary(0x52d, 0, Tuple::MakeIntConst(step->type, -sv), init, where);
            d = LurGenBinary(0x52c, 0, d->dst, Tuple::MakeIntConst(step->type, sv + 1), where);
        }
        cnt = LurGenBinary(0x534, 0, d->dst, step, where);
    }
    t = LurGenBinary(0x52e, 0, cnt->dst, step, where);
    t->line = where->line;
    t = LurGenBinary(0x52c, 0, t->dst, init, where);
    t->line = where->line;
    Tuple::ChangeSDSUtoSDMU(t->dst);
    last = Tuple::MakeUnary(0x510, t->dst->type, Tuple::Copy(lur->iv, MEMPOOL_DEFAULT), t->dst,
                            Tuple::InsertAfter, t);
    last->line = t->line;
    for (tagSEC *sec = loop->secondary; sec; sec = sec->next) {
        if (!LurCanRenameSecondaryIV(sec))
            continue;
        Tuple *iv = sec->iv;
        Tuple *m = cnt->dst;
        if (!TupleType::EquivType(m->type, iv->type))
            m = Tuple::MakeTmpUnary(0x514, iv->type, m, Tuple::InsertAfter, last)->dst;
        Tuple *a = Tuple::MakeTmpBinary(0x52e, m->type, Tuple::Copy(m, MEMPOOL_DEFAULT),
                                        Tuple::Copy(sec->step, MEMPOOL_DEFAULT), Tuple::InsertAfter, last);
        a->line = last->line;
        Tuple *sum = Tuple::MakeTmpBinary(0x52c, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                          Tuple::Copy(a->dst, MEMPOOL_DEFAULT), Tuple::InsertAfter, a);
        sum->line = a->line;
        last = Tuple::MakeUnary(0x510, sum->dst->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                Tuple::Copy(sum->dst, MEMPOOL_DEFAULT), Tuple::InsertAfter, sum);
        last->line = sum->line;
    }
}
