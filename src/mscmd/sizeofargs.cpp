// Adds up the stack space that the arguments of a call need.
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) { bits = other.bits; }
};
class Tuple;
struct tagSYMBOL;
struct tagSYM {
    char field_0[8];
    unsigned char storage;
    unsigned char field_9;
    char field_a[2];
    Tuple *uses;
    char field_10[8];
    Tuple *volatile def;
    char field_1c[0x1c];
    unsigned flags;
    int field_3c;
    unsigned defs;
    unsigned refs;
};
class Tuple {
public:
    int field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char marks;
    char field_e[2];
    TupleType type;
    char field_14[4];
    Tuple *prev;
    unsigned flags;
    int field_20;
    tagSYM *sym;
    union {
        __int64 value;
        struct {
            tagSYM *reg;
            int field_2c;
        };
    };
    Tuple *src;
    Tuple *dst;
    int field_38;
    Tuple *loop;
    char field_40[8];
    unsigned short id;
};
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
static __forceinline int IsKind(unsigned char kind, int wanted) { return kind == wanted; }
static __forceinline unsigned GetSize(Tuple *t) { return *(unsigned short *)&t->type & 0xfff; }
// @ 0x101c8e80 forced reg t284 ebx
unsigned SizeOfArgs(Tuple *t)
{
    unsigned size = 0;
    for (Tuple *arg = t->src; arg; arg = arg->next) {
        if (!In(arg->kind, 6))
            continue;
        tagSYM *result = arg->sym;
        if (!result->def)
            continue;
        Tuple *def = result->def;
        if (def->opcode == 0x524) {
            size += GetSize(def);
        } else if (def->opcode == 0x50d) {
            Tuple *src = def->src;
            tagSYM *sym;
            Tuple *call;
            if (In(src->kind, 6) && (sym = src->sym)->def && IsKind(sym->def->kind, 0x12) && (call = sym->def)->id == 0xba0)
                size += (int)call->src->next->sym->def->src->reg;
            else
                size += GetSize(def);
        }
    }
    return size;
}
