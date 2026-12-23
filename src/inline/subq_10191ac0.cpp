// build: ltcg
// inline.obj: SubstituteReturnExpr - put the callee's return value where the call used
// its result.

struct tagSYM;
class Tuple;
#pragma pack(push, 1)
class Tuple {
public:
    void *vtable;            // 0x00
    Tuple *next;             // 0x04
    int opcode;              // 0x08
    unsigned char kind;      // 0x0c
    unsigned char flags;     // 0x0d
    char field_e[2];         // 0x0e
    unsigned type;           // 0x10
    char field_14[8];        // 0x14
    unsigned short field_1c; // 0x1c
    char field_1e[6];        // 0x1e
    tagSYM *sym;             // 0x24
    int field_28;            // 0x28
    int field_2c;            // 0x2c
    Tuple *src;              // 0x30
    Tuple *dst;              // 0x34
};
#pragma pack(pop)
struct tagSYM {
    char field_0[0x18];
    Tuple *def;              // 0x18
};

enum {
    TK_REG = 1,
    TK_SYM = 2,
    TK_DATAADDR = 3,
    TK_CODEADDR = 4,
    TK_ICONST = 7,
    TK_FCONST = 8
};

Tuple *__fastcall FindUseSym(Tuple *instr, tagSYM *sym, Tuple **use);
Tuple *__fastcall ReplaceAndUnlinkSrc(Tuple *owner, Tuple *use, Tuple *v);
Tuple *__fastcall ReplaceSrc(Tuple *owner, Tuple *use, Tuple *v);
Tuple *__fastcall ReplaceDst(Tuple *owner, Tuple *use, Tuple *v);
void __fastcall Free(Tuple *t);
void __fastcall Unlink(Tuple *t);
void __fastcall InsertBefore(Tuple *where, Tuple *t);
void __fastcall MoveExpr(Tuple *t, unsigned offset);
bool __fastcall EquivType(unsigned *a, unsigned *b);
Tuple *__fastcall FindMemRef(Tuple *owner, Tuple *use, Tuple **mr);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, unsigned type, unsigned width, int value);
Tuple *__fastcall MakeSym(unsigned opcode, unsigned type, tagSYM *sym);
Tuple *__fastcall MakeReg(unsigned opcode, unsigned type, tagSYM *sym, tagSYM *base);
int __fastcall HasVolatile(Tuple *t);
Tuple *__fastcall MakeIntConst(unsigned type, int lo, int hi);
Tuple *__fastcall MakeFloatConst(unsigned type, unsigned bits);
void __fastcall set_isGcPtrRef(Tuple *t, int v);
void assert(const unsigned short *expr, int line);
extern const unsigned short g_10028228[];

// @ 0x10191ac0 open 65% regalloc: case bodies follow the 2005 source adapted to the 2012 helpers, so register roles, EquivType/SymMakeEquiv call shapes and the frame (0x10 here vs 0xc) differ; block order follows the profile
Tuple *__fastcall SubstituteReturnExpr(Tuple *instr, Tuple *&v)
{
    Tuple *use;
    Tuple *owner = FindUseSym(instr, instr->dst->sym, &use);
    switch (v->kind) {
    case TK_REG:
    case TK_SYM: {
        Tuple *r;
        if (v->type == use->type)
            r = ReplaceAndUnlinkSrc(owner, use, v);
        else {
            tagSYM *eq = SymMakeEquiv(v->sym, use->type, use->type & 0xfff, 0);
            Tuple *nl = v->kind == TK_SYM ? MakeSym(v->opcode, use->type, eq)
                                         : MakeReg(0x279, use->type, eq, 0);
            r = ReplaceSrc(owner, use, nl);
            Free(v);
        }
        Free(use);
        if (((1 << r->kind) & 6) != 0 && r->sym->def) {
            Tuple *d = r->sym->def;
            Unlink(d);
            d->field_1c += owner->field_1c;
            InsertBefore(owner, d);
            MoveExpr(d, owner->field_1c);
        }
        return owner;
    }
    case TK_DATAADDR:
        if (use->field_1c & 0x80) {
            Tuple *mr;
            Tuple *ref = FindMemRef(owner, use, &mr);
            unsigned op = 0x27b;
            Tuple *nl = MakeSym(op, ref->type, SymMakeEquiv(v->sym, ref->type, ref->type & 0xfff, 0));
            (mr != owner->dst ? ReplaceSrc : ReplaceDst)(owner, ref, nl);
            Free(v);
            return owner;
        }
        break;
    case TK_CODEADDR:
        ReplaceSrc(owner, use, v);
        return owner;
    case TK_ICONST:
        if (!EquivType(&v->type, &use->type)) {
            ReplaceSrc(owner, use, MakeIntConst(use->type, v->field_28, v->field_2c));
            Free(v);
            return owner;
        }
        ReplaceSrc(owner, use, v);
        return owner;
    case TK_FCONST:
        if (!EquivType(&v->type, &use->type)) {
            ReplaceSrc(owner, use, MakeFloatConst(use->type, v->field_28));
            Free(v);
            return owner;
        }
        break;
    default:
        assert(g_10028228, 0x1f1b);
    }
    ReplaceSrc(owner, use, v);
    return owner;
}

