// The reader's tuple stack: take the destination of the top expression.
// build: /Oy
struct tagNODE;
struct tagSYM;

class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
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
    union { Tuple *prev; Tuple *ud_link; };
    union { void *block; unsigned operandFlags; };
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    union { int field_28; tagSYM *reg; };
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    union { int field_3c; Tuple *condSetterList; };

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static unsigned char QuerySideEffectHelper(Tuple *, unsigned char);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a,
                            Tuple *b, unsigned int n, unsigned char cc);
    static Tuple *ReplaceDst(Tuple *t, Tuple *a, Tuple *b);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static void ChangeSDSUtoSDMU(Tuple *t);
    static Tuple *Copy(Tuple *t, int pool);
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[15];
    Tuple *definition;
};

struct tagTUPSTACK {
    tagTUPSTACK *next;
    void *held;
    Tuple *top;
    unsigned short flags;
    unsigned short field_e;
    tagTUPSTACK *prelist;
    tagTUPSTACK *postlist;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *field_30;
    int field_34;
    void *field_38;
    int field_3c;
};

extern TupleType g_103ea4cc;
extern TupleType g_103ea4bc;
extern const unsigned short *g_1002a820;

void __fastcall InsertBefore(Tuple *where, Tuple *t);
Tuple *RdrBitAccess(tagTUPSTACK *, TupleType);
void RdrQuestionOp(tagTUPSTACK **, Tuple *, tagNODE *, int);
void RdrTupStackPush(tagTUPSTACK **, Tuple *);
Tuple *SduReplicateDeftree(Tuple *, Tuple *, Tuple **, Tuple **);
__declspec(noreturn) void assert(const unsigned short *, int);

static __forceinline Tuple *FixVolatileStore(Tuple *t, Tuple *store)
{
    if (t->kind == 6 && Tuple::QuerySideEffectHelper(t->src, 1)) {
        Tuple *var = Tuple::MakeTmpVar(t->src->type);
        Tuple::MakeUnary(0x510, var->type, var, t->src, InsertBefore, store);
        Tuple *ind = Tuple::MakeIndir(t->opcode, t->type, 0, t->field_28, 0, var, 0, t->field_3c);
        Tuple::ReplaceDst(store, t, ind);
        return ind;
    }
    return t;
}

static __forceinline int IsTmpLeaf(Tuple *t)
{
    return ((1 << t->kind) & 6) != 0 && t->sym->kind == 3 && t->sym->definition == 0;
}

// @ 0x1014a330 open 66% layout: profile block order (cold piece); the tail's inlined fix/hoist code is reconstructed from the listing and still differs
Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *s, int noQuestion, TupleType ty)
{
    Tuple *t;
    Tuple *a;
    Tuple *b;
    Tuple *v;
    Tuple *first, *last;
    tagTUPSTACK *sp = s;

    s->flags &= ~0xa0;
    if (s->flags & 4) {
        RdrBitAccess(s, s->top->type);
        return RdrTopStackDst(s, 0, g_103ea4cc);
    }
    t = s->top;
    if ((1 << t->kind) & 0xffe) {
        s->top = t->prev;
        t->prev = 0;
        s->top->next = 0;
        return t;
    }
    if ((s->flags & 1) || (noQuestion == 0 && t->opcode == 0x53d)) {
        TupleType qty;
        if (ty.bits == g_103ea4cc.bits)
            qty = g_103ea4bc;
        else if ((1 << ty.BaseType()) & 0x1e)
            qty = ty;
        else
            qty.bits = 0x1004;
        RdrTupStackPush(&sp, Tuple::MakeIntConst(qty, 1));
        RdrTupStackPush(&sp, Tuple::MakeIntConst(qty, 0));
        RdrQuestionOp(&sp, 0, 0, 0);
        if (sp != s)
            assert(g_1002a820, 0x2d45);
        return RdrTopStackDst(s, 0, g_103ea4cc);
    }
    a = t->dst;
    if (a->kind != 6)
        return a;
    b = a->src;
    if (b != 0 && IsTmpLeaf(b)) {
        b = a->dst;
        if (b != 0)
            return FixVolatileStore(a, t);
        if (t->opcode == 0x510) {
            Tuple *c = t->src;
            if (((1 << c->kind) & 0x180) == 0 && ((1 << c->kind) & 6) != 0
                && (c->operandFlags & 0x100) == 0) {
                if (c->sym->definition != 0) {
                    Tuple::ChangeSDSUtoSDMU(c->sym->definition);
                    return Tuple::Copy(c, 0);
                }
            }
        }
    } else if (b != 0) {
        return FixVolatileStore(a, t);
    }
    v = SduReplicateDeftree(a->dst, t, &first, &last);
    if (!(IsTmpLeaf(v)
          || (v->kind == 6 && v->dst->kind == 2 && v->dst->sym->kind == 3
              && v->dst->sym->definition == 0))) {
        Tuple::InsertListAfter(s->top, first, 0);
        s->top = last;
        return v;
    }
    Tuple::InsertListAfter(s->top->prev, first, 0);
    return v;
}
