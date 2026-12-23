// @ 0x1017cd40 open 93% layout: the 2005 source of this function is in the 2005 tree; the 2012 rewrite is reproduced (block walk, do-while over t->src, inlined LoptCanonInductionVariableRef with SbvTestBit inline, MakeHshUnary 0x514, GoptRehashLexicalHelper) but the profiled original duplicates the loop body with two register/slot states and splits rare blocks to the cold area, so its blocks do not line up with one loop body
enum TyBaseType { TY_BASE_2 = 2 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class Tuple;
__forceinline unsigned char LoptCanonInductionVariableRef(Tuple *o, Tuple *instr);

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    friend unsigned char LoptCanonInductionVariableRef(Tuple *o, Tuple *instr);
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

class Tuple;
typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);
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
    void *block;                   // 0x1c
    unsigned short line;           // 0x20
    unsigned short field_22;       // 0x22
    union { void *field_24; struct tagSYM *sym; };   // 0x24
    union { int field_28; void *reg; };               // 0x28
    union { int field_2c; void *indirectSym; };       // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *MakeHshUnary(unsigned long opcode, TupleType type, Tuple *a, InsertFn fn, Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
};

struct tagSYM;
struct tagSBVNODE;
struct tagSBV { tagSBVNODE *head; };
struct tagSBVNODE {
    unsigned base;                 // 0x00
    unsigned lo;                   // 0x04
    unsigned hi;                   // 0x08
    tagSBVNODE *next;              // 0x0c
};

struct tagSYM {
    TupleType ty;                  // 0x00
    char field_4[8];
    tagSYM *base;                  // 0x0c
    tagSYM *equivNext;             // 0x10
    char field_14[0xc];
    unsigned key;                  // 0x20
    int size;                      // 0x24
    int offset;                    // 0x28
};
struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    char field_4[0x18];
    Tuple *first;                  // 0x1c
    Tuple *end;                    // 0x20
};
struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *head;                // 0x14
    tagBLOCK *tail;                // 0x18
};
struct LoptState { char field_0[0xdd84]; tagSBV *inductionVariable; };
struct ThreadBlock { int field_0[2]; LoptState state; };
extern __declspec(thread) ThreadBlock tls_0;

void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char, unsigned char, unsigned char, unsigned char);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long a);

static __forceinline LoptState *CurrentState()
{
    LoptState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// The bit test is inline in the original (bitvect's SbvTestBit).
static __forceinline unsigned char SbvTestBitInl(tagSBV *bv, unsigned bit)
{
    tagSBVNODE *node = bv->head;
    unsigned base = bit & ~0x3f;
    while (node && node->base < base)
        node = node->next;
    if (!node || node->base != base)
        return 0;
    unsigned __int64 bits = ((unsigned __int64)node->hi << 32) | node->lo;
    return (bits & ((unsigned __int64)1 << (bit & 0x3f))) != 0;
}

__forceinline unsigned char LoptCanonInductionVariableRef(Tuple *o, Tuple *instr)
{
    tagSYM *s = o->sym;
    for (tagSYM *m = s->base; m; m = m->equivNext) {
        if (m->offset <= s->offset && s->size + s->offset <= m->size + m->offset &&
            SbvTestBitInl(CurrentState()->inductionVariable, m->key) && s != m) {
            Tuple *c = Tuple::Copy(o, MEMPOOL_DEFAULT);
            TupleType mty = m->ty;
            Tuple::ChangeLeafType(c, mty);
            if (s->size != m->size) {
                if (mty.BaseType() == 6 || mty.BaseType() == 7) {
                    TupleType nty;
                    nty.Init(TY_BASE_2, (unsigned short)m->size, (TyFEAlign)m->size);
                    c->sym = SymMakeEquiv(c->sym, nty, m->size, 0);
                    Tuple::ChangeLeafType(c, nty);
                }
                Tuple *cv = Tuple::MakeHshUnary(0x514, o->type, c, Tuple::InsertBefore, instr);
                o->sym = cv->dst->sym;
                cv->line = instr->line;
            }
            return 1;
        }
    }
    return 0;
}

// Canonicalize every symbol operand in the loop body against the IVs; rehash changed instructions.
unsigned char __fastcall LoptCanonInductionVariables(tagLOOP *loop)
{
    unsigned char any = 0;
    for (tagBLOCK *blk = loop->head; blk != (tagBLOCK *)loop->tail->next; blk = blk->next) {
        for (Tuple *t = blk->first->next; t != blk->end; t = t->next) {
            unsigned char changed;
            if (!(t->flags & 1))
                continue;
            Tuple *o = t->src;
            changed = 0;
            if (!o)
                continue;
            do {
                if (o->kind == 2 && o->sym)
                    changed |= LoptCanonInductionVariableRef(o, t);
                o = o->next;
            } while (o);
            if (changed) {
                GoptRehashLexicalHelper(t, 0, 0, 0, 0);
                any = 1;
            }
        }
    }
    return any;
}
