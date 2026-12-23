// Loading a formal argument into a register: gives the argument a physical
// register home and converts the tuple when it is a symbol or memory operand.

class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short size() const { return (unsigned short)(bits & 0xfff); }
};

struct tagSYM {
    TupleType type;         // +0
    char field_4[8];
    tagSYM *field_c;        // +c
    char field_10[0x14];
    int field_24;           // +24
    int field_28;           // +28
};

class Tuple {
public:
    void *vtable;           // +0
    Tuple *next;            // +4
    unsigned long opcode;   // +8
    unsigned char kind;     // +c
    unsigned char flags;    // +d
    unsigned char field_e;  // +e
    unsigned char condition;// +f
    TupleType type;         // +10
    char field_14[0x10];    // +14
    tagSYM *sym;            // +24
    tagSYM *reg;            // +28
    char field_2c[4];       // +2c
    Tuple *src, *dst;       // +30, +34
    char field_38[8];       // +38
    int field_40;           // +40
};

struct tagMOD {
    char field_0[0x364];
    unsigned char vex;      // +364
};

typedef void (__fastcall *Insert)(Tuple *, Tuple *);

extern const TupleType g_103e7370, g_103e736c, g_103e7368, g_103ea52c, g_103fa7c0;
extern const int g_100068d8[], g_100068e8[], g_100068f8[];
extern const int Vex_Opcodes[];
extern __declspec(thread) char tls_113ec[];
extern __declspec(thread) tagSYM tls_113f4[];
extern __declspec(thread) tagMOD *tls_850;

unsigned long __fastcall LoMOVorLEA(Tuple *t);
Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int lo8, int zero);
void __fastcall SetKind(Tuple *t, unsigned char kind);
void __fastcall Init(void *p, long size, int align);
Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Insert insert, Tuple *where);
Tuple *__fastcall AppendSrc(Tuple *a, Tuple *b);
void __fastcall ChangeMbOpToOp(Tuple *t, unsigned long op);
tagSYM *__fastcall SymMakeTmpVar(TupleType type);
unsigned long __fastcall MapOpcode(unsigned long op);
Tuple *__fastcall LoConvert(Tuple *t);
void __fastcall InsertAfter(Tuple *where, Tuple *t);

// @ 0x10147ae0 open 35% partial: no 2005 reference for this one; the main path is transcribed from the listing, the class-5/0xd/0xe branches and the Vex/reg-home cold blocks are not reconstructed
void __fastcall LoLoadArgIntoReg(Tuple *a, Tuple *b, Tuple *c, int d)
{
    if ((a->field_40 & 0x40) || (unsigned char)a->field_40 == 0x1c) {
        tagSYM *tmp = SymMakeTmpVar(g_103fa7c0);
        b->sym = tmp;
        b->type = g_103fa7c0;
        Tuple *dst = c->dst;
        dst->sym = tmp;
        dst->type = g_103fa7c0;
        c->type = g_103fa7c0;
        c->opcode = MapOpcode(0x514);
        LoConvert(c);
        return;
    }

    int copied = 0;
    unsigned ty = b->type.bits;
    unsigned cls = (ty >> 12) & 0x1f;
    unsigned limit = 0x10;
    if (cls != 5 && ty != g_103e7370.bits && ty != g_103e736c.bits && ty != g_103e7368.bits) {
        if ((cls == 0xc || cls == 0xd || cls == 0xe) && b->type.size() > limit)
            return;
    }

    int regIndex = g_100068d8[d];
    a->field_40 |= 0x2000;
    if (c->opcode == 0x524) {
        ChangeMbOpToOp(c, 0x50d);
    } else {
        unsigned op = LoMOVorLEA(c->src);
        if (tls_850->vex && op - 1 <= 0x4f3)
            op = Vex_Opcodes[op];
        c->opcode = op;
        tagSYM *r = tls_113f4[regIndex].field_c;
        if (r->type.bits != g_103ea52c.bits && (r->type.bits & 0x1f000) != 0xd000
            && b->type.size() * 8 == r->field_24 && r->field_28 == 0
            && ((b->type.bits ^ r->type.bits) & 0x1f000) == 0) {
            Tuple *dst = c->dst;
            SetKind(dst, 1);
            dst->opcode = 0x4fb;
            dst->reg = r;
            tagSYM *r2 = tls_113f4[regIndex].field_c;
            SetKind(b, 1);
            b->opcode = 0x4fb;
            b->reg = r2;
        }
    }
    if (copied) {
        Tuple *tmp = LoMakeTmpVarReg(g_103fa7c0);
        tmp->reg = RegGetSubReg((tagSYM *)(tls_113ec + regIndex * 0x64), b->type.size() * 8, 0);
        MakeUnary(0x13e, g_103fa7c0, tmp, b, InsertAfter, c);
        AppendSrc(a, tmp);
    }
}
