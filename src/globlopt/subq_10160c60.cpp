// @ 0x10160c60 open 83% other: rebuilt from the 2005 source (globlopt.c) and the 17.00 listing; the pointer-class block sits in the cold area in the original (profile), the TLS base offset and register allocation still differ
// LoptCalcBinary: `a op b` built and simplified in the calc buffer
// (2005 source: globlopt.c, LoptCalcBinary), adapted to the 17.00 listing.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class Tuple;

enum TyBaseType { };
enum TyFEAlign { };

class TupleType {
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union {
        __int64 value;
        struct {
            union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
            union { int field_2c; tagSYM *indirect; };
        };
    };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *__fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *RemoveSrc(Tuple *t, Tuple *src);
};

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    char field_9[3];
    tagSYM *base;
    int field_10;
    int field_14;
    Tuple *def;
    int field_1c;
    int field_20;
    int field_24;
    int offset;
};

struct LoptTLS {
    char field_0[8];
    char field_8[0xdde0];
    Tuple *calcBufferTail;
};
extern __declspec(thread) LoptTLS tls_8;

void LoptCalcClear();
Tuple *Copy(Tuple *, int);
void LoptChangeLeafType(Tuple *t, TupleType type);
Tuple *MakeTmpBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                     Tuple *(__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
void SduReplicatePureTree(Tuple *t, Tuple **first, Tuple **last);
void OptInstrExpr(Tuple *t);
unsigned __fastcall MapOpcode(unsigned op);
void SymSetSyDef(tagSYM *sym, Tuple *t);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long off);

Tuple *__fastcall LoptCalcBinary(Tuple *a, Tuple *b, unsigned long op)
{
    LoptCalcClear();
    Tuple *where = tls_8.calcBufferTail;
    a = Copy(a, 0);
    b = Copy(b, 0);
    TupleType ty = a->type;
    unsigned base = (ty.bits >> 12) & 0x1f;
    if (base == 6 || base == 7) {
        TupleType ptr((TyBaseType)2, (unsigned short)ty.bits & 0xfff, (TyFEAlign)0xfff);
        LoptChangeLeafType(a, ptr);
        LoptChangeLeafType(b, ptr);
    } else {
        LoptChangeLeafType(b, a->type);
    }
    ty = a->type;
    Tuple *t = MakeTmpBinary(op, a->type, a, b, Tuple::InsertBefore, where);
    Tuple *first;
    Tuple *last;
    SduReplicatePureTree((Tuple *)t->dst->sym, &first, &last);
    LoptCalcClear();
    for (Tuple *p = first; p; p = p->next) {
        Tuple *next = p->next;
        Tuple::InsertBefore(where, p);
    }
    t = where->prev;
    for (Tuple *s = t->src; s; s = s->next)
        LoptChangeLeafType(s, ty);
    tagSYM *sym = t->dst->sym;
    tagSYM *e = sym->base;
    if (e->field_10 == 0)
        sym->def = 0;
    else
        SymSetSyDef(sym, 0);
    OptInstrExpr(t);
    t = where->prev;
    if (t->opcode != 0x52d)
        return t;
    Tuple *s = t->src;
    if (s->kind == 7 && s->next->kind == 3) {
        tagSYM *ssym = s->next->sym;
        if ((__int64)ssym->offset >= s->value) {
            __int64 delta = (__int64)ssym->offset - s->value;
            if ((int)delta == delta) {
                TupleType addr((TyBaseType)6, 0, (TyFEAlign)(int)(delta >> 32));
                tagSYM *eq = SymMakeEquiv(ssym->base, addr, 0, (long)delta);
                Tuple::RemoveSrc(t, t->src);
                t->opcode = MapOpcode(0x516);
                t->src->sym = eq;
            }
        }
    }
    return t;
}
