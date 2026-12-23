// @ 0x10146a90 open 75% regalloc: the kind dispatch, float/size guards, TLS line update (tls_dcbc/tls_dcb0 from tls_dccc->firstLine), opcode switch and the widen sequence (Init, MakeTmpReg, SzoRetypeLeaf twice, MakeUnary 0x510, SymSetSyDef, Copy, ReplaceSrc) are all reconstructed; the original keeps the loop list in a saved-next local ([ebp-0x18], frame 0x1c vs our 0x14) and orders the kind tests as a jump chain around the shared return, which this spelling does not reproduce

enum TyBaseType { TY_BASE_1 = 1 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class Tuple;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short size() const { return (unsigned short)(bits & 0xfff); }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
    friend Tuple *__fastcall SmdWidenImmediate(Tuple *t);
};

struct tagSYM;
struct tagSYMLINK { char field_0[0x10]; int field_10; };
struct tagSYM {
    char field_0[0xc];
    tagSYMLINK *owner;             // 0x0c
    int field_10;                 // 0x10
    int lifetime;                 // 0x14
    Tuple *def;                   // 0x18
};

class Tuple {
public:
    void *vtable;                 // 0x00
    Tuple *next;                  // 0x04
    int opcode;                   // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;        // 0x0e
    unsigned char condition;      // 0x0f
    TupleType type;               // 0x10
    int field_14;                 // 0x14
    Tuple *prev;                  // 0x18
    void *block;                  // 0x1c
    unsigned short line;          // 0x20
    unsigned short field_22;      // 0x22
    union { int field_24; tagSYM *sym; };   // 0x24
    union { int field_28; void *reg; };      // 0x28
    union { int field_2c; void *indirectSym; };  // 0x2c
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void InsertBefore(Tuple *where, Tuple *t);
};

struct tagFUNC {
    char field_0[0x48];
    unsigned firstLine;           // 0x48
};
extern __declspec(thread) unsigned tls_dcb0;   // the line in the source file
extern __declspec(thread) unsigned tls_dcbc;   // the line in the function
extern __declspec(thread) tagFUNC *tls_dccc;

Tuple *__fastcall SzoRetypeLeaf(Tuple *t, TupleType type, int);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);

static __forceinline bool IsFloat(const Tuple &t) { return (t.type.bits & 0x1f000) == 0x5000; }

// Widens a 2-byte immediate to the 4-byte type its instruction needs.
Tuple *__fastcall SmdWidenImmediate(Tuple *t)
{
    Tuple *result = 0;
    unsigned char kind = t->kind;
    if (kind == 0x11)
        return 0;
    if (kind < 0xd || (kind >= 0x10 && kind <= 0x1b)) {
        if (IsFloat(*t) || t->type.size() > 8)
            return result;
        Tuple *src = t->src;
        if (src && (src->type.size() > 8 || IsFloat(*src)))
            return result;
        tls_dcbc = t->line;
        if (t->line)
            tls_dcb0 = t->line + tls_dccc->firstLine;
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            if (leaf->kind == 7) {
                leaf = leaf->next;
                if (!leaf)
                    break;
            }
            if (leaf->type.size() != 2)
                continue;
            switch (t->opcode) {
            case 0x52d:
                if (t->src != leaf->next)
                    continue;
                if ((int)(signed char)leaf->field_28 != leaf->field_28)
                    continue;
                break;
            case 0x52c:
                if ((int)(signed char)leaf->field_28 != leaf->field_28)
                    continue;
                break;
            case 0x52e:
                if (t->src != leaf->next)
                    continue;
                break;
            default:
                continue;
            }
            TupleType old = leaf->type;
            TupleType type;
            type.Init((TyBaseType)old.BaseType(), 4, TY_ALIGN_DEFAULT);
            Tuple *r = Tuple::MakeTmpReg(type);
            SzoRetypeLeaf(leaf, type, 0);
            Tuple *w = Tuple::MakeUnary(0x510, type, r, leaf, Tuple::InsertBefore, t);
            tagSYM *sym = r->sym;
            if (sym->owner->field_10 != 0)
                SymSetSyDef(sym, w);
            else
                sym->def = w;
            Tuple *c = Tuple::Copy(r, MEMPOOL_DEFAULT);
            SzoRetypeLeaf(c, old, 0);
            Tuple::ReplaceSrc(t, leaf, c);
            if (result == 0)
                result = w;
        }
    }
    return result;
}
