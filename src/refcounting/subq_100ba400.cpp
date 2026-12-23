// @ 0x100ba400 open 44%
// RefCounting::TryCreateRefInstrFromCall (refcounting.obj): turns the call's returned value into a
// reference-counting instruction when the symbol is a pointer-like temporary. Reconstructed from the
// 2012 listing only (no 2005/2008 source exists).
class Tuple;
struct tagSYMBOL {
    char field_0[0x18];
    Tuple *definition;          // 0x18
    char field_1c[0x34];
    unsigned long field_50;
};
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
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
    Tuple *prev;
    unsigned field_1c;
    union { int field_24; tagSYMBOL *sym; };
    char field_28[8];
    union { int field_2c; Tuple *parameters; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
};

unsigned char IsEnabled();
Tuple *CopySdsuLeaf(Tuple **);
Tuple *MakeTupList(TupleType);
Tuple *AppendSrc(Tuple *, Tuple *);
Tuple *AppendDst(Tuple *, Tuple *);
int HasVolatile(Tuple *);
Tuple *FindReturnUserVar(Tuple *, Tuple **);
Tuple *UseLeaf(Tuple *);
void ChangeToExtract(Tuple *);
Tuple *ExtractLeaf(Tuple *, TupleType);
Tuple *Volatilize(Tuple *, Tuple *);
extern __declspec(thread) char tls_8[];

class RefCounting {
public:
    static Tuple *__fastcall TryCreateRefInstrFromCall(Tuple *, tagSYMBOL *, Tuple **);
};

Tuple *__fastcall RefCounting::TryCreateRefInstrFromCall(Tuple *call, tagSYMBOL *sym, Tuple **out)
{
    Tuple *saved;
    Tuple *leaf;
    Tuple *def;
    Tuple *list;
    unsigned opcode;

    if (!IsEnabled())
        return 0;
    unsigned kind = sym->field_50 & 0x7f;
    if (kind != 4 && kind != 5 && kind != 6)
        return 0;
    saved = *out;
    if (kind == 4) {
        opcode = 0x520;
        def = FindReturnUserVar(call, &leaf);
        leaf = CopySdsuLeaf(&saved);
    } else {
        def = call->parameters->next->sym->definition;
        leaf = (Tuple *)def->field_2c;
        if (kind == 5) {
            opcode = 0x522;
        } else {
            opcode = 0x521;
            if (leaf->kind == 2) {
                tls_8[0x108e8] = 1;
                leaf = CopySdsuLeaf(&saved);
            }
        }
    }
    if (leaf->kind == 3) {
        leaf = UseLeaf(leaf);
        leaf->field_1c &= ~0x40;
        ChangeToExtract(leaf);
    }
    if (!def)
        def = leaf;
    list = MakeTupList(def->type);
    AppendSrc(list, leaf);
    if (opcode == 0x522 || HasVolatile(list))
        list = Volatilize(list, 0);
    *out = saved;
    return list;
}
