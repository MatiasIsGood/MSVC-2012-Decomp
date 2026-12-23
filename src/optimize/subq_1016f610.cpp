// @ 0x1016f610 open 80% regalloc: the body follows the 2005 OptSingleBitQop source with the 2012 callees but c2 assigns different registers (orig t=ebx, c=edx, 1 stays in edi; ours t=edx, c=esi) and the profile build keeps extra shared blocks (0x1016f8fb/0x1016f9f6/0x1016fa0c) we do not reach.
// OptSingleBitQop: (x & single-bit ? a : b) where a and b differ in one bit -
// compute the result with shifts, masks and an or.

class Tuple;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    void Init(int base, unsigned size, unsigned bits);
    static int EquivType(const TupleType &a, const TupleType &b);
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    unsigned long opcode;       // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;      // 0x0e
    unsigned char condition;    // 0x0f
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    unsigned operandFlags;      // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;    // 0x22
    int field_24;               // 0x24
    union { __int64 ival; int field_28; };   // 0x28
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    int field_38;               // 0x38
    int field_3c;               // 0x3c
    unsigned IsLeaf() const { return (1u << kind) & 0xffe; }
};

Tuple *MakeIntConst(TupleType, __int64);
Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *OptInsertConvert(Tuple *, Tuple *, TupleType);
__int64 OptLog2(__int64);
void DetachInstrMemRefRegs(Tuple *);
void UnlinkSrc(Tuple *, Tuple *);
Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
void Free(Tuple *);

Tuple *__fastcall OptSingleBitQop(Tuple *t, Tuple *parent)
{
    Tuple *c = t->src;
    Tuple *a, *b, *x, *andn, *m, *r;
    unsigned __int64 diff;
    int mv;
    int base;
    TupleType ty, wide;

    if (c->opcode != 0x53d)
        return 0;
    if (((1u << c->type.BaseType()) & 0x1e) == 0)
        return 0;
    if (t->field_3c == 2) {
        a = c->next;
        b = a->next;
    } else if (t->field_3c == 1) {
        b = c->next;
        a = b->next;
    } else
        return 0;
    if (((1u << a->kind) & 0x180) == 0 || ((1u << b->kind) & 0x180) == 0)
        return 0;
    diff = (unsigned __int64)(a->ival ^ b->ival);
    if (diff != 0) {
        if ((__int64)diff < 0 || (diff & (diff - 1)) != 0)
            return 0;
    }
    x = c->src;
    if (((1u << x->kind) & 0x180) == 0 || x->ival != 0) {
        if (((1u << x->next->kind) & 0x180) == 0 || x->next->ival != 0)
            return 0;
    } else {
        x = x->next;
    }
    if (x->opcode != 0x531)
        return 0;
    andn = x->src;
    if (((1u << andn->kind) & 0x180) != 0 && andn->ival > 0 && (andn->ival & (andn->ival - 1)) == 0) {
        m = andn;
    } else {
        m = andn->next;
        if (((1u << m->kind) & 0x180) == 0 || m->ival <= 0 || (m->ival & (m->ival - 1)) != 0)
            return 0;
        andn = x->src;
    }
    mv = (int)m->ival;
    if (mv == 0)
        return 0;
    UnlinkSrc(c, x);
    if (a->ival < b->ival) {
        r = MakeTmpBinary(0x533, x->type, x, MakeIntConst(x->type, mv), 0, 0);
        if (!r->IsLeaf()) {
            DetachInstrMemRefRegs(r);
            r->field_24 = 2;
        }
        x = r;
    }
    ty = c->type;
    wide = ((t->type.bits & 0xfff) <= (ty.bits & 0xfff)) ? ty : t->type;
    wide.bits = (wide.bits & 0xfff) | 0x2000;
    if (!TupleType::EquivType(wide, ty) && !TupleType::EquivType(x->type, wide))
        x = OptInsertConvert(x, 0, wide);
    if (diff != mv) {
        int sh;
        if (diff > mv) {
            sh = (int)OptLog2(diff) - (int)OptLog2(mv);
            r = MakeTmpBinary(0x530, x->type, x, MakeIntConst(x->type, sh), 0, 0);
        } else {
            sh = (int)OptLog2(mv) - (int)OptLog2(diff);
            r = MakeTmpBinary(0x537, x->type, x, MakeIntConst(x->type, sh), 0, 0);
        }
        if (!r->IsLeaf()) {
            DetachInstrMemRefRegs(r);
            r->field_24 = 2;
        }
        x = r;
    }
    if (!TupleType::EquivType(x->type, t->type))
        x = OptInsertConvert(x, 0, t->type);
    base = (int)(a->ival & b->ival);
    if (base != 0) {
        r = MakeTmpBinary(0x532, x->type, x, MakeIntConst(x->type, base), 0, 0);
        if (!r->IsLeaf()) {
            DetachInstrMemRefRegs(r);
            r->field_24 = 2;
        }
        x = r;
    }
    if (parent != 0)
        return ReplaceSrc(parent, t, x);
    Free(t);
    return x;
}
