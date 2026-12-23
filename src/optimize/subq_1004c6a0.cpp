// Push a short convert into its user (optimize.obj).
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};
struct tagSYM;
class Tuple {
public:
    void *vtable;
    Tuple *next;                // +0x04
    unsigned long opcode;       // +0x08
    unsigned char kind;         // +0x0c
    unsigned char flags;        // +0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;             // +0x10
    int field_14;
    int field_18;
    unsigned operandFlags;      // +0x1c
    unsigned short line;
    unsigned short field_22;
    union {
        tagSYM *sym;            // +0x24
        unsigned char field_24;
    };
    union {
        struct {
            int field_28;
            int field_2c;
        };
        tagSYM *reg;            // +0x28
        __int64 ival;           // +0x28 of an integer constant
    };
    Tuple *src;                 // +0x30
    Tuple *dst;                 // +0x34
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;         // +0x08
    char field_9[0xf];
    Tuple *def;                 // +0x18
};

enum {
    OPNOT = 0x515,
    OPNEG = 0x516,
    OPADD = 0x52c,
    OPSUB = 0x52d,
    OPMUL = 0x52e,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPOR = 0x532,
    OPXOR = 0x533,
};

Tuple *OptLiftSrc(Tuple *t, Tuple *parent);
Tuple *OptConstFold(Tuple *t, Tuple *parent);
Tuple *OptInsertConvert(Tuple *src, Tuple *parent, TupleType type);
void OptChangeDstType(Tuple *dst, TupleType type);
void OptChangeSrcType(Tuple *src, TupleType type);
void __fastcall DetachInstrMemRefRegs(Tuple *t);
int __fastcall MdmPutShorteningConverts();
extern TupleType g_103e81f4, g_103e81f8;
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_f6ec;

#define IS_LEAF(t) ((1 << (t)->kind) & 0xffe)

// @ 0x1004c6a0 open 73% regalloc: the 2005 OptPushShortConvert logic is rebuilt with the 2012 dispatch (leaf kinds 1-4, indir 6, const 7/8, instr 12, question 16), the c->reg tmp check, the shift-count bound and the g_103e81f4/f8 type choice, but the profiled build's register roles (tyT in esi, tyC in edi), stack slots, 16-bit size compare and cold block order differ
Tuple *__fastcall OptPushShortConvert(Tuple *t, Tuple *parent)
{
    Tuple *c = t->src;
    TupleType tyT = t->type;
    TupleType tyC = c->type;
    unsigned szT = tyT.bits & 0xfff;
    unsigned szC = tyC.bits & 0xfff;
    Tuple *l;
    Tuple *nx;
    Tuple *r;
    Tuple *sh;
    TupleType cty;

    if ((unsigned short)szC < (unsigned short)szT)
        return t;
    if (!((1u << tyC.BaseType()) & 0x1e))
        return t;
    if (!((1u << tyT.BaseType()) & 0x1e))
        return t;
    switch (c->kind) {
    case 1:
    case 2:
    case 3:
    case 4:
        if (MdmPutShorteningConverts() != 0 && szT < szC)
            return t;
        if (tls_123f4 != 0 && szT == szC && szT < 4
            && ((tyT.bits & 0xf000) == 0x1000) != ((tyC.bits & 0xf000) == 0x1000))
            return t;
        if (c->kind == 1 && c->reg != 0 && c->reg->kind == 3 && c->reg->def != 0
            && (c->type.bits & 0xfff) > 8)
            return t;
        t = OptLiftSrc(t, parent);
        OptChangeSrcType(t, tyT);
        break;
    case 6:
        if (MdmPutShorteningConverts() != 0 && szT < szC)
            return t;
        if (tls_123f4 != 0 && szT == szC && szT < 4
            && ((tyT.bits & 0xf000) == 0x1000) != ((tyC.bits & 0xf000) == 0x1000))
            return t;
        t = OptLiftSrc(t, parent);
        t->type = tyT;
        break;
    case 7:
    case 8:
        return OptConstFold(t, parent);
    case 12:
        switch (c->opcode) {
        default:
            return t;
        case OPADD:
        case OPSUB:
        case OPMUL:
            if (tls_123f4 != 0 && szT < szC)
                return t;
            // fall through
        case OPNOT:
        case OPNEG:
        case OPAND:
        case OPOR:
        case OPXOR:
            t = OptLiftSrc(t, parent);
            t->type = tyT;
            OptChangeDstType(t->dst, tyT);
            for (l = t->src; l != 0; l = nx) {
                nx = l->next;
                r = OptInsertConvert(l, t, tyT);
                if (!IS_LEAF(r)) {
                    DetachInstrMemRefRegs(r);
                    r->field_24 = 2;
                }
            }
            break;
        case OPSHL:
            if (tls_123f4 != 0 && szT < szC)
                return t;
            if (szC > 4 && szT < 5) {
                sh = c->src->next;
                if (sh->kind != 7)
                    return t;
                if (sh->ival >= (__int64)(szT * 8))
                    return t;
            }
            t = OptLiftSrc(t, parent);
            t->type = tyT;
            OptChangeDstType(t->dst, tyT);
            r = OptInsertConvert(t->src, t, tyT);
            if (!IS_LEAF(r)) {
                DetachInstrMemRefRegs(r);
                r->field_24 = 2;
            }
            if (szC > 4 && szT < 5) {
                cty = *((tyT.BaseType() == 1) ? &g_103e81f4 : &g_103e81f8);
                r = OptInsertConvert(t->src->next, t, cty);
                if (!IS_LEAF(r)) {
                    DetachInstrMemRefRegs(r);
                    r->field_24 = 2;
                }
            }
            break;
        }
        break;
    case 16:
        t = OptLiftSrc(t, parent);
        t->type = tyT;
        OptChangeDstType(t->dst, tyT);
        r = OptInsertConvert(t->src->next, t, tyT);
        if (!IS_LEAF(r)) {
            DetachInstrMemRefRegs(r);
            r->field_24 = 2;
        }
        r = OptInsertConvert(t->src->next->next, t, tyT);
        if (!IS_LEAF(r)) {
            DetachInstrMemRefRegs(r);
            r->field_24 = 2;
        }
        break;
    default:
        return t;
    }
    tls_f6ec = 1;
    return t;
}
