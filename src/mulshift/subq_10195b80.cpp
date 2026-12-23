// @ 0x10195b80 open 85% other: reconstructed from the 2005 reference plus the 2012 helper names; the 2012 case set and the shared tails differ (ours 596 bytes, original 384)
// MsEmitCode(msnode *, Tuple **, Tuple *): emits the instructions for a mul/shift sequence
// node; the 2005 reference (MSVC-2005-Decomp c2/mulshift.c) gives the shape, the 2012 code
// uses the MakeTmp* helpers and differs in the case set.
struct msnode;
enum MulOp { MO_NONE = 0, MO_NEG, MO_ADDSH, MO_SUBSH, MO_RSUBSH, MO_LEA2, MO_LEA3, MO_LEA4, MO_LEA5, MO_LEA8, MO_LEA9 };
struct msnode {
    msnode *prev;       // +0
    int field_4;
    __int64 val;        // +8
    unsigned cost;      // +0x10
    MulOp op;           // +0x14
    msnode *next;       // +0x18
};
struct TupleType {
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    char field_0[0x10];
    TupleType type;
    char field_14[0x1c];
    Tuple *src;
    Tuple *dst;
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
};
extern TupleType g_103e81c0;
void MsCreateRealCopy(Tuple **, Tuple **, int);
__int64 MsEmitCode(msnode *, Tuple **, Tuple *);
int MsFindMultiple(MulOp);
void MsEmitShift(__int64, __int64, Tuple **, Tuple *);

__int64 MsEmitCode(msnode *n, Tuple **pp, Tuple *t)
{
    __int64 val = n->val;
    Tuple *copy;
    Tuple *c;
    int mult, r;

    switch (n->op) {
    case MO_NONE:
        break;
    case MO_NEG:
        MsEmitCode(n->prev, pp, t);
        *pp = Tuple::MakeTmpUnary(0x516, t->type, *pp, Tuple::InsertBefore, t)->dst;
        break;
    case MO_ADDSH:
        MsCreateRealCopy(pp, &copy, 0);
        r = (int)MsEmitCode(n->prev, pp, t);
        MsEmitShift(val - 1, r, pp, t);
        *pp = Tuple::MakeTmpBinary(0x52c, t->type, *pp, copy, Tuple::InsertBefore, t)->dst;
        break;
    case MO_SUBSH:
        MsCreateRealCopy(pp, &copy, 0);
        r = (int)MsEmitCode(n->prev, pp, t);
        MsEmitShift(val + 1, r, pp, t);
        *pp = Tuple::MakeTmpBinary(0x52c, t->type, *pp, copy, Tuple::InsertBefore, t)->dst;
        break;
    case MO_RSUBSH:
        MsCreateRealCopy(pp, &copy, 0);
        r = (int)MsEmitCode(n->prev, pp, t);
        MsEmitShift(1 - val, r, pp, t);
        *pp = Tuple::MakeTmpBinary(0x52c, t->type, *pp, copy, Tuple::InsertBefore, t)->dst;
        *pp = Tuple::MakeTmpUnary(0x516, t->type, *pp, Tuple::InsertBefore, t)->dst;
        break;
    case MO_LEA2:
    case MO_LEA4:
    case MO_LEA8:
        mult = MsFindMultiple(n->op);
        MsEmitCode(n->prev, pp, t);
        {
            int sign = mult >> 31;
            c = Tuple::MakeIntConst(g_103e81c0, mult);
        }
        *pp = Tuple::MakeTmpBinary(0x530, t->type, *pp, c, Tuple::InsertBefore, t)->dst;
        break;
    case MO_LEA3:
    case MO_LEA5:
    case MO_LEA9:
        mult = MsFindMultiple(n->op);
        MsEmitCode(n->prev, pp, t);
        MsCreateRealCopy(pp, &copy, 0);
        {
            int odd = mult - 1;
            c = Tuple::MakeIntConst(g_103e81c0, odd);
        }
        c = Tuple::MakeTmpBinary(0x530, t->type, *pp, c, Tuple::InsertBefore, t);
        *pp = Tuple::MakeTmpBinary(0x52c, t->type, copy, c->dst, Tuple::InsertBefore, t)->dst;
        break;
    }
    return val;
}
