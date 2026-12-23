// @ 0x1008c6d0 open 77% regalloc: block order and registers around the 2012-refactored peel/replicate paths (structure rebuilt from the 2005 source)
// The value of the top expression as a fresh operand, hoisting side effects out of it (reader.obj).
struct tagSYM;
struct tagBLOCK;
struct tagTUPSTACK;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f
    TupleType type;                // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    union { tagBLOCK *block; unsigned operandFlags; };
    unsigned short line;           // 0x20
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    union { int field_28; tagSYM *reg; };
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    static unsigned char QuerySideEffectHelper(Tuple *, unsigned char);
    static Tuple *Copy(Tuple *, int);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void Unlink(Tuple *);
    static void Free(Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *,
                              void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                            void (__fastcall *)(Tuple *, Tuple *), Tuple *);
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;            // 0x08
    char field_9[2];
    unsigned char fl7;             // 0x0b
    char field_c[0xc];
    Tuple *def;                    // 0x18
};

struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head;                   // 0x04
    Tuple *tail;                   // 0x08
};

extern TupleType g_103ea4bc;
Tuple *SduReplicateDeftree(Tuple *, Tuple *, Tuple **, Tuple **);

enum { TK_LEAF_MASK = 0xffe, TK_SYMREF_MASK = 6, TK_SYM = 2, TK_INDIR = 6, SK_TMP = 3 };

Tuple *RdrRegenTupVal(tagTUPSTACK *s)
{
    Tuple *ins = 0;
    Tuple *top = s->tail;
    Tuple *v = top;

    if (!((1 << top->kind) & TK_LEAF_MASK)) {
        v = top->dst;
        ins = top;
    }
    Tuple *chk = v;
    if (v->kind == TK_INDIR)
        chk = (Tuple *)v->src;
    if (((1 << chk->kind) & TK_SYMREF_MASK) && chk->sym->def != 0) {
        Tuple *first;
        Tuple *last;
        Tuple *r = SduReplicateDeftree(v, ins, &first, &last);
        Tuple::InsertListAfter(last, r, 0);
        Tuple *sy = r->kind == TK_INDIR ? (Tuple *)r->src : r;
        if (sy->sym->kind == SK_TMP && sy->sym->def == 0) {
            if ((1 << s->tail->kind) & TK_LEAF_MASK) {
                Tuple *p = s->tail;
                s->tail = p->prev;
                Tuple::Unlink(p);
            }
            Tuple *nx = s->tail->next;
            s->tail->next = first;
            first->prev = s->tail;
            if (nx) {
                Tuple *l = first;
                while (l->next)
                    l = l->next;
                l->next = nx;
                nx->prev = l;
            }
            s->tail = r;
            return Tuple::Copy(r, 0);
        }
        return first;
    }
    if (chk->kind == TK_SYM && (chk->sym->fl7 & 2))
        return Tuple::Copy(v, 0);
    if (Tuple::QuerySideEffectHelper(v, 1)) {
        Tuple *saved = s->tail;
        if (!((1 << saved->kind) & TK_LEAF_MASK))
            saved = 0;
        else {
            s->tail = saved->prev;
            Tuple::Unlink(saved);
        }
        Tuple *tv = Tuple::MakeTmpVar(v->type);
        Tuple *a;
        unsigned cls = (v->type.bits >> 12) & 0x1f;
        if (cls == 6 || cls == 7)
            a = Tuple::MakeMbUnary(0x525, v->type, tv, v, Tuple::InsertListAfter, s->tail);
        else
            a = Tuple::MakeUnary(0x510, v->type, tv, v, Tuple::InsertListAfter, s->tail);
        s->tail = a;
        if (saved != 0 && (saved->operandFlags & 0x40) == 0)
            Tuple::Free(saved);
        v = tv;
    }
    return Tuple::Copy(v, 0);
}
