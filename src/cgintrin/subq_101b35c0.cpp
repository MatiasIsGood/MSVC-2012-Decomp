// @ 0x101b35c0 open 82% other: reconstructed from the listing; the retype loop shape, the Init dead argument and the TLS base offset still differ
// Reconstructed from the listing: normalizes a scalar intrinsic tuple's type and
// retypes the leaves of the operands that the intrinsic reads.
#include "tuple.h"

struct tagMOD {
    char field_0[0x364];
    bool field_364;
    bool get_field_364() { return field_364; }
};
struct TLSSTATE { char field_0[0x848]; tagMOD *module; };
extern __declspec(thread) TLSSTATE tls_8;

enum TyBaseType { TyInteger = 1 };
enum TyFEAlign { DefaultAlign = 0 };
class MyTupleType {
public:
    unsigned bits;
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

extern TupleType g_103fa5b4;
extern TupleType g_103fa5b8;
int __fastcall MscUpdateOpcodeForIntrinsic(Tuple *);
Tuple *__fastcall SzoRetypeLeaf(Tuple *, TupleType, int);

static TupleType Bits(unsigned b)
{
    TupleType t;
    t.bits = b;
    return t;
}

void __fastcall CgiUpdateScalarTuple(Tuple *t, int x)
{
    MyTupleType tt;
    unsigned old = t->type.bits;
    tt.Init((TyBaseType)((old >> 12) & 0x1f), 16, (TyFEAlign)(unsigned)t);
    unsigned type = old;
    for (;;) {
        if (tls_8.module->get_field_364())
            type = tt.bits;
        t->type.bits = type;
        if (x != 0) {
            SzoRetypeLeaf(t->dst, Bits(type), 0);
            SzoRetypeLeaf(t->src, Bits(type), 0);
            SzoRetypeLeaf(t->src->next, Bits(old), 0);
            type = tt.bits;
            continue;
        }
        switch (t->opcode) {
        case 0x32d:
        case 0x32f:
        case 0x145:
        case 0x146:
            SzoRetypeLeaf(t->dst, Bits(type), 8);
            SzoRetypeLeaf(t->src, Bits(old), 0);
            break;
        case 0x65:
        case 0x68:
        case 0x414:
            Tuple::PrependSrc(t, t->dst);
            SzoRetypeLeaf(t->src, Bits(type), 0);
            return;
        case 0x66:
        case 0x67:
        case 0x415:
        case 0x416:
            old = t->src->type.bits;
            break;
        case 0x417: {
            TupleType *p = (old == g_103fa5b8.bits) ? &g_103fa5b4 : &g_103fa5b8;
            old = p->bits;
            break;
        }
        default:
            break;
        }
        break;
    }
    if (MscUpdateOpcodeForIntrinsic(t))
        SzoRetypeLeaf(t->src, Bits(type), 0);
}
