// @ 0x10170d30 open 77% layout: profile block order and duplicated transform blocks; register allocation differs (original keeps t in ebx and checks the opcode before loading src)
// OptPushLengthConvert: push a lengthening convert down into its operand (only
// to sizes below 5) (optimize.obj).
class Tuple;

class TupleType {
public:
    unsigned bits;                  // 0x00; bits 12..16: the base type
    static bool EquivType(const TupleType &, const TupleType &);
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

// A Tuple with the fields this function reads.
class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    char field_d[3];
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;
    union { int field_24; void *sym; };
    char field_28[8];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;
    static void DetachInstrMemRefRegs(Tuple *t);
};

// The optimizer's "something changed" flag is thread-local.
struct ThreadState {
    char pad_0[0xf6ec];
    int changed;                    // 0xf6ec
};
extern __declspec(thread) ThreadState tls_0;

// 2012 opcode numbers (the same as src/optimize/tdcanon.cpp and neighbours).
enum {
    OP_CONVERT = 0x514,
    OP_NEG = 0x516,
    OP_ADD = 0x52c,
    OP_SUB = 0x52d,
    OP_MUL = 0x52e,
    OP_SHL = 0x530,
    OP_AND = 0x531,
    OP_OR = 0x532,
    OP_XOR = 0x533,
    OP_SHR = 0x537,
    OP_QUESTION = 0x552,
};

Tuple *OptLiftSrc(Tuple *, Tuple *);
Tuple *OptInsertConvert(Tuple *, Tuple *, TupleType);
void OptChangeDstType(Tuple *, TupleType);

Tuple *__fastcall OptPushLengthConvert(Tuple *t, Tuple *parent, int unused)
{
    if (t->opcode != OP_CONVERT)
        return t;
    Tuple *c = t->src;
    TupleType tyT = t->type;
    TupleType tyC = c->type;
    unsigned szT = tyT.bits & 0xfff;
    unsigned szC = tyC.bits & 0xfff;
    TupleType nty;

    if (szT <= szC || ((1u << tyC.BaseType()) & 0x1e) == 0
        || ((1u << tyT.BaseType()) & 0x1e) == 0 || szT > 8)
        return t;
    nty.bits = (tyC.bits & 0xf000) | szT;
    switch (c->opcode) {
    case OP_AND:
    case OP_OR:
    case OP_XOR:
        break;
    case OP_SHR:
        if ((tyC.bits & 0xf000) == 0x1000 && (tyT.bits & 0xf000) == 0x2000)
            return t;
        break;
    case OP_QUESTION:
        if (c->src->next->kind != 7)
            return t;
        if (c->src->next->next->kind != 7)
            return t;
        break;
    case OP_NEG:
    case OP_ADD:
    case OP_SUB:
    case OP_MUL:
        if (unused == 0 || tyC.BaseType() != 1 || tyT.BaseType() != tyC.BaseType()
            || szC != 4 || (c->field_38 & 1) || szT == 2)
            return t;
        break;
    default:
        return t;
    }
    if (szT != 2) {
        Tuple *lifted = OptLiftSrc(t, parent);
        lifted->type = nty;
        OptChangeDstType(lifted->dst, nty);
        t = lifted;
        if (!TupleType::EquivType(nty, tyT)) {
            t = OptInsertConvert(lifted, parent, tyT);
            if (((1 << t->kind) & 0xffe) == 0) {
                Tuple::DetachInstrMemRefRegs(t);
                t->field_24 = 2;
            }
        }
        for (Tuple *l = lifted->src; l != 0;) {
            Tuple *nx = l->next;
            if (lifted->opcode == OP_QUESTION && l == lifted->src)
                continue;
            Tuple *r = OptInsertConvert(l, lifted, nty);
            if (((1 << r->kind) & 0xffe) == 0) {
                Tuple::DetachInstrMemRefRegs(r);
                r->field_24 = 2;
            }
            l = nx;
        }
        tls_0.changed = 1;
    }
    return t;
}


