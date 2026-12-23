// @ 0x10195df0 open 89%
// *pp is a temp that is used again: make a second copy *out of it and re-point
// *pp at a fresh copy so both stay live.

class Tuple;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(unsigned b) : bits(b) {}
    static bool __fastcall EquivType(const TupleType &, const TupleType &);
};

class Tuple {
public:
    char field_0[8];
    int opcode;                    // +8
    unsigned char kind;            // +0xc
    char field_d[3];
    TupleType type;                // +0x10
    char field_14[0x10];
    tagSYM *sym;                   // +0x24
    char field_28[8];
    Tuple *src;                    // +0x30
    Tuple *dst;                    // +0x34
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;            // +8
    char field_9[0xf];
    Tuple *def;                    // +0x18
};

Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeReg(unsigned long, TupleType, tagSYM *);
Tuple *__fastcall MakeTmpVar(TupleType);
tagSYM *__fastcall SymMakeTmpVar(TupleType, tagSYM *);
int __fastcall CanEnreg(TupleType *);
void __fastcall InsertAfter(Tuple *, Tuple *);

void __fastcall MsCreateRealCopy(Tuple **pp, Tuple **out, int)
{
    Tuple *src = *pp;
    Tuple *def = src->sym->def;
    Tuple *a, *b, *c, *leaf;
    if (def->opcode == 0x510) {
        Tuple *dsrc = def->src;
        if (((1 << dsrc->kind) & 6) != 0 && dsrc->sym->kind == 3 && dsrc->sym->def == 0 &&
            TupleType::EquivType(src->type, dsrc->type)) {
            *out = MakeTmpUnary(0x510, src->type, dsrc, InsertAfter, def)->dst;
            return;
        }
    }
    if (CanEnreg(&src->type))
        leaf = MakeReg(0x4fb, src->type, SymMakeTmpVar(src->type, 0));
    else
        leaf = MakeTmpVar(src->type);
    a = MakeUnary(0x510, src->type, leaf, *pp, InsertAfter, def);
    b = MakeTmpUnary(0x510, src->type, leaf, InsertAfter, a);
    *pp = b->dst;
    c = MakeTmpUnary(0x510, leaf->type, leaf, InsertAfter, b);
    *out = c->dst;
}
