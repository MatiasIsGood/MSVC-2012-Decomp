// build: ltcg /Ob1
enum TyBaseType { TyFloat = 5 };
enum TyFEAlign { DefaultAlign = 0 };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType(int size) { Init(TyFloat, (unsigned short)size, DefaultAlign); }
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align);
};
// As in misc/special_sse.cpp, keep a general caller for the unused alignment argument.
TupleType::TupleType(TyBaseType base, unsigned short size, TyFEAlign align)
{
    Init(base, size, align);
}
void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = ((base & 31) << 12) | (size & 0xfff);
}
struct TypeEntry {
    TupleType type;
    char field_4[12];
    TypeEntry *next;
};
struct tagSYM {
    char field_0[12];
    TypeEntry *types;
};
class Tuple {
public:
    char field_0[12];
    unsigned char kind;
    char field_d[23];
    tagSYM *sym;
};

// @ 0x101518b0 forced 0,2,3,8,10,15,16,4,7,5,6,11,14,12,13,9,1~; reg t190 edx
int CgiFloatCopyCandidate(int size, unsigned __int64 length, Tuple **const args)
{
    if (size != 8 && size != 4)
        return 0;
    if (length % size == 0) {
        TupleType type(size);
        if (args[0]->kind == 3)
            for (TypeEntry *p = args[0]->sym->types; p; p = p->next)
                if (p->type.bits == type.bits)
                    return 1;
        if (args[1]->kind == 3)
            for (TypeEntry *p = args[1]->sym->types; p; p = p->next)
                if (p->type.bits == type.bits)
                    return 1;
    }
    return 0;
}
