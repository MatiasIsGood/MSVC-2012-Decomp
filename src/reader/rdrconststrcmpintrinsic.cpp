// build: ltcg
// Folds a strcmp call when both arguments are string literals. RdrArgIsStringLiteral has its real body so that the compiler sees that it keeps edx.
struct tagFUNC;
class Tuple;
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
#pragma pack(push, 1)
struct tagSTRDATA {
    char field_0[0xe];
    char *text;
};
struct initil {
    int field_0;
    tagSTRDATA *next;
};
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind, storage;
    char field_36[1];
    initil *init;
    char field_3b[0x2d];
    int elementSize;
};
#pragma pack(pop)
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    char field_8[3];
    unsigned char flags_b;
    char field_c[0xc];
    Tuple *def;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[0x10];
    tagSYM *sym;
    char field_28[8];
    Tuple *src;
    Tuple *dst;
    static void InsertListAfter(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
int RdrStrcmpValue(char *, char *, unsigned);
void SduRemoveTree(Tuple *);
__declspec(noinline) int RdrArgIsStringLiteral(Tuple *arg, unsigned width)
{
    if (arg->kind != 3 || !(arg->sym->flags_b & 0x80))
        return 0;
    tagSYMBOL *sym = arg->sym->symbol;
    if (!sym || sym->kind != 1)
        return 0;
    if (sym->storage != 0x25 && (sym->storage || (sym->flags & 0x480) != 0x480))
        return 0;
    if (!width)
        return 1;
    return sym->elementSize != 2 ? width == 1 : width == 2;
}
static __forceinline char *Text(Tuple *arg)
{
    return arg->sym->symbol->init->next->text;
}
// @ 0x101a9b50 forced 0,6,7,1/2,3,4,5; frame align pad
Tuple *RdrConstStrcmpIntrinsic(tagFUNC *, Tuple *call, unsigned width)
{
    TupleType type = call->type;
    Tuple *next = call->src->next;
    Tuple *left = call->src->sym->def->src;
    Tuple *right = next->sym->def->src;
    if (!RdrArgIsStringLiteral(left, width) || !RdrArgIsStringLiteral(right, width))
        return call;
    char *first = Text(left);
    char *second = Text(right);
    Tuple *value = Tuple::MakeIntConst(type, RdrStrcmpValue(first, second, width));
    Tuple *move = Tuple::MakeUnary(0x510, type, call->dst, value, Tuple::InsertListAfter, call);
    if (1 << call->dst->kind & 6 && call->dst->sym->def)
        move->dst->sym->def = move;
    SduRemoveTree(call);
    return move;
}
