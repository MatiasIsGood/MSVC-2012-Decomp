// @ 0x10175b90 open 86%
// VECT_ScalarExpand (vect_cg.obj): expands a scalar operand of a vector instruction into the
// matching vector form. Reconstructed from the 2012 listing only (no 2005/2008 source exists).
struct tagSYM;
struct tagBLOCK;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};
class Tuple {
public:
    void *vtable;              // 0
    Tuple *next;               // 4
    int opcode;                // 8
    unsigned char kind;        // c
    unsigned char flags;       // d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;            // 0x10
    int field_14;
    Tuple *prev;               // 0x18
    char field_1c[8];
    union { int field_24; tagSYM *sym; };
    union { int field_28; tagBLOCK *block; };
    union { int field_2c; Tuple *parameters; };
    Tuple *src;                // 0x30
    Tuple *dst;                // 0x34
    int field_38;
    int field_3c;              // 0x3c
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *,
                                void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *PrependSrc(Tuple *, Tuple *);
};
struct tagBLOCK {
    tagBLOCK *next;            // 0
    char pad_4[0x18];
    Tuple *marker;             // 0x1c
    Tuple *last;               // 0x20
};
struct tagSYM {
    char pad_0[0x28];
    tagBLOCK *field_28;        // 0x28
};
enum ISA_AVAILABILITY { ISA_NONE };
class VectorOpcodeTable {
public:
    unsigned short match(unsigned long opcode, TupleType type, int width, ISA_AVAILABILITY isa) const;
};
extern VectorOpcodeTable g_10304000;

unsigned char __fastcall VECT_IsAddressInstruction(Tuple *);
int __fastcall VECT_CgMdUseSetIntrinsic(Tuple *, Tuple *);
TupleType VECT_CgVectorizeType(TupleType, int, TupleType *);
Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);

void __fastcall VECT_ScalarExpand(Tuple *t, int width, ISA_AVAILABILITY isa)
{
    tagBLOCK *first = t->field_3c ? ((Tuple *)t->field_3c)->sym->field_28 : 0;
    tagBLOCK *last = (tagBLOCK *)((Tuple *)t->field_3c)->parameters->field_28;
    Tuple *p = 0;
    Tuple *q = 0;
    Tuple *list;
    Tuple *value;
    Tuple *tmp;
    Tuple *copy;
    Tuple *op;
    int number;
    int count;
    int n;
    unsigned char changed = 0;

    for (tagBLOCK *blk = first; blk != last; blk = blk->next) {
        for (p = blk->marker->next; p != blk->last; p = p->next) {
            if ((p->flags & 1) && !VECT_IsAddressInstruction(p))
                break;
        }
        if (p == blk->last) {
            if (blk->last->prev->kind == 0x1f)
                break;
            continue;
        }
        q = p->src;
        if (!q)
            continue;
        while (q) {
            if (q->kind == 7 || q->kind == 8 || q == ((tagBLOCK *)t->field_3c)->last)
                break;
            if (((1u << q->kind) & 6) && q->sym->field_28 != 0)
                break;
            q = q->next;
        }
        if (!q)
            continue;
        {
            Tuple *def = q->prev;
            if (def && def->prev && def->prev->kind == 0x1f &&
                def == ((tagBLOCK *)def->prev->field_3c)->last && blk->last == def) {
                if (VECT_CgMdUseSetIntrinsic(p, q)) {
                    number = 0x2f6;
                } else {
                    number = g_10304000.match(0x56b, q->type, width, isa);
                    TupleType vecType;
                    VECT_CgVectorizeType(q->type, width, &vecType);
                    value = Tuple::MakeTmpUnary(0x50d, q->type, q, Tuple::InsertBefore, p);
                    op = Tuple::MakeTmpIntrinsic(number, vecType, value->dst, Tuple::InsertBefore, p);
                    ReplaceSrc(p, q, op->dst);
                }
            }
        }
        if (q->kind != 2) {
            if (changed) {
                list = Tuple::MakeTmpUnary(0x50d, q->type, q, Tuple::InsertBefore, p);
                tmp = Tuple::MakeTmpUnary(0x50d, copy->type, copy, Tuple::InsertBefore, p);
                number = g_10304000.match(0x52c, q->type, width, isa);
                Tuple::MakeTmpIntrinsic(number, q->type, list->dst, Tuple::InsertBefore, tmp->dst);
                continue;
            }
            copy = Tuple::MakeTmpVar(q->type);
            number = g_10304000.match(0x56c, q->type, width, isa);
            op = Tuple::MakeIntrinsic(number, q->type, q, copy, Tuple::InsertBefore, p);
            n = width / (q->type.bits & 0xfff) / 8;
            for (int i = 0; i < n; ++i) {
                Tuple *c = Tuple::MakeIntConst(q->type, i);
                Tuple *u = Tuple::MakeTmpUnary(0x50d, q->type, c, Tuple::InsertBefore, p);
                Tuple::PrependSrc(op, u->dst);
            }
            list = Tuple::MakeTmpUnary(0x50d, copy->type, copy, Tuple::InsertBefore, p);
            tmp = Tuple::MakeTmpUnary(0x50d, op->type, op, Tuple::InsertBefore, p);
            number = g_10304000.match(0x52c, q->type, width, isa);
            Tuple::MakeTmpIntrinsic(number, q->type, list->dst, Tuple::InsertBefore, tmp->dst);
            changed = 1;
        }
    }
}
