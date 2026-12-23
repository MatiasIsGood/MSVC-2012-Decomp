// Replaces the uses of each formal by the address/constant recorded on it,
// walking the inlinee body.
struct tagSYM;
struct tagBV;

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    int field_0;
    Tuple *next;             // 0x04
    unsigned long opcode;    // 0x08
    unsigned char kind;      // 0x0c
    unsigned char flags;     // 0x0d
    char field_e[2];
    TupleType type;          // 0x10
    int field_14;            // 0x14
    Tuple *prev;             // 0x18
    unsigned field_1c;       // 0x1c
    int line;                // 0x20
    tagSYM *sym;             // 0x24
    tagSYM *field_28;        // 0x28
    Tuple *field_2c;         // 0x2c
    Tuple *src;              // 0x30
    Tuple *dst;              // 0x34
    void *field_3c;          // 0x3c
};

struct tagSYM {
    char field_0[8];
    unsigned char storage;   // 0x08
    char field_9[3];
    tagSYM *base;            // 0x0c
    char field_10[0x24];
    long field_34;           // 0x34
    char field_38[0xc];
    unsigned field_44;       // 0x44
};

typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);
typedef Tuple *(__fastcall *ReplaceFn)(Tuple *, Tuple *, Tuple *);

extern __declspec(thread) int tls_10734;   // PogoFlag

void __fastcall SubstituteActualAddresses(Tuple *t, int weight);
Tuple *__fastcall MakeTmpUnary(unsigned op, TupleType type, Tuple *operand, InsertFn fn, Tuple *where);
Tuple *__fastcall MakeSym(unsigned op, TupleType type, tagSYM *sym);
Tuple *__fastcall FindMemRef(Tuple *t, Tuple *leaf, Tuple **out);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned size, int);
int __fastcall HasVolatile(Tuple *t);
void __fastcall SetManagedInfoFromTuple(Tuple *dst, Tuple *src);
Tuple *__fastcall ReplaceAndUnlinkSrc(Tuple *t, Tuple *src, Tuple *with);
void __fastcall Free(Tuple *t);
void __fastcall InsertBefore(Tuple *where, Tuple *t);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *src, Tuple *with);
Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *dst, Tuple *with);

// @ 0x1008ba80 open 53%
void __fastcall SubstituteActualAddresses(Tuple *t, int weight)
{
    for (t = t->next; t; t = t->next) {
        Tuple *l, *nx;
        if (!(t->flags & 1))
            continue;
        if (t->opcode == 0x579) {
            SubstituteActualAddresses(t->field_2c, weight);
            continue;
        }
        if (t->opcode == 0x58d) {
            SubstituteActualAddresses(t->src, weight);
            continue;
        }
        for (l = t->src; l; l = nx) {
            Tuple *v;
            nx = l->next;
            if (!(l->kind == 2 && l->sym->storage == 5 && (v = (Tuple *)l->sym->base->field_34) != 0))
                continue;
            if (v->kind == 3) {
                tagSYM *b = v->sym->base;
                if (b->field_44 == 0 || b->field_44 > (unsigned)weight)
                    b->field_44 = weight;
            }
            if (l->field_1c & 0x80) {
                if (((1 << v->kind) & 0x18) == 0) {
                    Tuple *tmp = MakeTmpUnary(0x510, v->type, v, InsertBefore, t);
                    ReplaceAndUnlinkSrc(t, l, tmp->dst);
                    Free(l);
                } else {
                    Tuple *mr = 0;
                    Tuple *ref = FindMemRef(t, l, &mr);
                    unsigned op = l->sym->storage == 6 ? 0x4fc : 0x4fd;
                    Tuple *nl = MakeSym(op, ref->type, SymMakeEquiv(v->sym, ref->type, ref->type.bits & 0xfff, 0));
                    nl->field_1c = (nl->field_1c & ~0x100) | (HasVolatile(ref) << 8);
                    SetManagedInfoFromTuple(nl, ref);
                    if (mr != t->dst)
                        ReplaceSrc(t, ref, nl);
                    else
                        ReplaceDst(t, ref, nl);
                }
            } else {
                ReplaceSrc(t, l, v);
            }
        }
    }
}
