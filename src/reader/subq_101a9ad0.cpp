// @ 0x101a9ad0 open 91% regalloc: the original keeps arg1/arg2/arg3 in stack slots (frame 0x1c, ours 0xc) and orders the cold blocks differently
// Folds a memcmp intrinsic call when the arguments are constants/string literals.
struct tagFUNC;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &o) : bits(o.bits) {}
};

#pragma pack(push, 1)
struct tagSTRDATA {
    char pad_00[0x0e];
    char *text;            // 0x0e
};
struct tagSTRINFO {
    int field_00;          // 0x00
    tagSTRDATA *data;      // 0x04
};
struct tagSYMBOL {
    char pad_00[0x37];
    tagSTRINFO *str;       // 0x37
};
#pragma pack(pop)

struct tagSYM {
    char pad_00[0x04];
    tagSYMBOL *symbol;     // 0x04
    char pad_08[0x04];
    tagSYM *real;          // 0x0c
    int field_10;          // 0x10
    char pad_14[0x04];
    class Tuple *value;    // 0x18
};

class Tuple {
public:
    char pad_00[0x04];
    Tuple *next;           // 0x04
    char pad_08[0x04];
    unsigned char kind;    // 0x0c
    char pad_0d[0x03];
    TupleType type;        // 0x10
    char pad_14[0x04];
    Tuple *prev;           // 0x18
    char pad_1c[0x08];
    tagSYM *sym;           // 0x24
    int field_28;          // 0x28
    int field_2c;          // 0x2c
    Tuple *src;            // 0x30
    Tuple *dst;            // 0x34
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 val);
    static Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *src, Tuple *aux,
                                       void (__fastcall *fn)(Tuple *, Tuple *), Tuple *pos);
    static void __fastcall InsertListAfter(Tuple *a, Tuple *b);
    static void __fastcall InsertBefore(Tuple *a, Tuple *b);
};

int __fastcall RdrArgIsStringLiteral(Tuple *arg, unsigned int flags);
unsigned int __fastcall RdrArgStringLength(Tuple *arg);
int __fastcall RdrMemcmpValue(char *a, char *b, unsigned int n);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);
void __fastcall SduRemoveTree(Tuple *t);

Tuple *__fastcall RdrConstMemcmpIntrinsic(tagFUNC *func, Tuple *call)
{
    TupleType type = call->type;
    Tuple *arg1 = call->src->sym->value->src;
    Tuple *arg2 = call->src->next->sym->value->src;
    Tuple *arg3 = call->src->next->next->sym->value->src;
    (void)func;
    if (arg3->kind != 7)
        return call;
    unsigned int n = arg3->field_28;
    if (n == 0) {
        Tuple *val = Tuple::MakeIntConst(type, 0);
        Tuple *res = Tuple::MakeUnary(0x510, type, call->dst, val,
                                     Tuple::InsertListAfter, call);
        Tuple *dst = call->dst;
        if (((1 << dst->kind) & 6) && dst->sym->value) {
            res->dst->sym->value = res;
            if (((1 << arg1->kind) & 6) && arg1->sym->value) {
                if (arg1->sym->real->field_10 == 0)
                    arg1->sym->value = 0;
                else
                    SymSetSyDef(arg1->sym, 0);
            }
            if (((1 << arg2->kind) & 6) && arg2->sym->value) {
                if (arg2->sym->real->field_10 == 0)
                    arg2->sym->value = 0;
                else
                    SymSetSyDef(arg2->sym, 0);
            }
            SduRemoveTree(call);
        }
        return res;
    }
    if (!RdrArgIsStringLiteral(arg1, 0) || !RdrArgIsStringLiteral(arg2, 0))
        return call;
    unsigned int len1 = RdrArgStringLength(arg1);
    unsigned int len2 = RdrArgStringLength(arg2);
    if (len1 < n || len2 < n)
        return call;
    char *s1 = arg1->sym->symbol->str->data->text;
    char *s2 = arg2->sym->symbol->str->data->text;
    Tuple *val = Tuple::MakeIntConst(type, RdrMemcmpValue(s1, s2, n));
    Tuple *res = Tuple::MakeUnary(0x510, type, call->dst, val, Tuple::InsertBefore, call);
    Tuple *dst = call->dst;
    if (((1 << dst->kind) & 6) && dst->sym->value) {
        res->dst->sym->value = res;
        SduRemoveTree(call);
    }
    return res;
}


