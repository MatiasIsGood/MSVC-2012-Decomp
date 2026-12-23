// refcounting.obj: finds the user variable a returned value is kept in.

struct Tuple;
struct tagSYM;

struct TupleType {
    unsigned bits;
};

struct BottomUpInformation { };
int __fastcall get_ipIsNoReturn(BottomUpInformation *bui);

struct CallGraphNode {
    char field_0[0x50];
    BottomUpInformation bui;                            // 0x50
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned char flags;                                // 0x20
    char field_21[0x13];
    unsigned char storage;                              // 0x34
    char field_35[6];
    union {
        unsigned field_3b;                              // 0x3b
        struct {
            unsigned bits_0 : 15;
            unsigned bit_15 : 1;
            unsigned bits_16 : 16;
        };
    };
    char field_3f[0x11];
    unsigned field_50;                                  // 0x50
    char field_54[4];
    CallGraphNode *node;                                // 0x58
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagSYM {
    char field_0[4];
    int field_4;                                        // 0x04
    unsigned char kind, flags, flags_a, field_b;        // 0x08
    tagSYM *root;                                       // 0x0c
    int field_10;
    int lifetime;
    Tuple *definition;
    int field_1c;
    unsigned reg;
    char field_24[0xd];
    unsigned char flags_31;                             // 0x31
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind, flags, field_e, condition;       // 0x0c
    TupleType type;                                     // 0x10
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };              // 0x18
    union { void *block; unsigned operandFlags; void *region; };  // 0x1c
    unsigned short line, field_22;                       // 0x20
    union { int field_24; tagSYM *sym; };                // 0x24
    union { int field_28; tagSYM *reg; };                // 0x28
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };  // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static void __fastcall UnlinkSrc(Tuple *t, Tuple *src);
    static void __fastcall AppendSrc(Tuple *t, Tuple *a);
    static Tuple *__fastcall MakeTmpVar(TupleType type);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
};

bool __fastcall get_isRefPtr(Tuple *t);
void __fastcall SymPromoteTmpvar(tagSYM *sym, int flag);

static __forceinline int KeepMask(int value, int mask)
{
    int masked = value & mask;
    if (!masked)
        return 0;
    return masked;
}

class RefCounting {
private:
    static Tuple *__fastcall FindReturnUserVar(Tuple *t, Tuple **out, bool n);
};

// @ 0x1008d130 open 83% regalloc: frame 0x14 vs 0x10 (use keeps a slot), different register picks, profile block order; bit-15 extract is shr/and in the original
Tuple *__fastcall RefCounting::FindReturnUserVar(Tuple *t, Tuple **out, bool n)
{
    tagSYMBOL *fe = Tuple::GetCallFeSym(t);
    *out = 0;
    Tuple *dst = t->dst;
    if (!dst)
        return 0;
    if (dst->kind == 0xb)
        return 0;
    if (fe) {
        if (fe->flags & 0x80)
            return 0;
        unsigned noReturn = (fe->field_3b >> 15) & 1;
        if (fe->storage == 4 && noReturn && get_ipIsNoReturn(&fe->node->bui))
            return 0;
    }
    Tuple *result = 0;
    bool found = false;
    if (get_isRefPtr(dst)) {
        found = true;
        result = dst;
        *out = t;
    }
    Tuple *use = 0;
    if (KeepMask(1 << dst->kind, 6)) {
        if (dst->kind == 1 || dst->kind == 2) {
            if (dst->sym->root->field_4 == 0) {
                use = Tuple::FindUse(t, 0);
                if (!use)
                    return 0;
                if (use->opcode == 0x510 || use->opcode == 0x511) {
                    if (get_isRefPtr(use->dst) || found) {
                        result = use->dst;
                        *out = use;
                        found = true;
                    }
                }
            }
        }
    }
    if (found)
        return result;
    if (fe && (fe->field_50 & 0x7f) == 4) {
        Tuple *src = use->src;
        Tuple::UnlinkSrc(use, src);
        Tuple *tmp = Tuple::MakeTmpVar(t->type);
        result = tmp;
        SymPromoteTmpvar(tmp->sym, 0);
        *out = Tuple::MakeUnary(0x510, t->type, src, tmp, Tuple::InsertBefore, use);
        Tuple::AppendSrc(use, tmp);
        tmp->sym->flags_31 |= 1;
    }
    return result;
}
