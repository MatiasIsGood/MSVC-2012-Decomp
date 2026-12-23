// @ 0x10113870 open 85%
// reader.obj: is a ?: arm an empty or unreachable statement.

struct tagSYM;

class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
};

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    int field_1c;                   // 0x1c
    int field_20;                   // 0x20
    tagSYM *sym;                    // 0x24
    union {
        struct { int field_28; int field_2c; };
        __int64 iconValue;          // 0x28
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c
    unsigned char field_40;         // 0x40
    static void Free(Tuple *t);
};

struct SymInfo {
    char field_0[0x50];
    BottomUpInformation info;       // 0x50
};

#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x20];
    unsigned field_20;              // 0x20
    char field_24[0x10];
    unsigned char field_34;         // 0x34
    char field_35[6];
    unsigned field_3b;              // 0x3b
    char field_3f[0x19];
    SymInfo *field_58;              // 0x58
};
#pragma pack(pop)

struct tagTUPSTACK {
    tagTUPSTACK *next;                 // 0x00
    char field_4[4];
    Tuple *tail;                    // 0x08
    char field_c[8];
    tagTUPSTACK *pre;                  // 0x14
};

extern TupleType g_103ea4b8;

static __forceinline bool SymIsNoReturn(tagSYM *sym)
{
    if (sym->field_20 & 0x80)
        return true;
    if (sym->field_34 != 4)
        return false;
    if (!(sym->field_3b & 0x8000))
        return false;
    return sym->field_58->info.get_ipIsNoReturn();
}

int __fastcall RdrQOpArmShouldBeNull(tagTUPSTACK *s)
{
    Tuple *t = s->tail;
    Tuple *call;
    int fromPre = 0;

    int sameType = TupleType::EquivType(t->type, g_103ea4b8);
    if ((t->flags & 1) && (sameType || t->opcode == 0x58d))
        return 1;
    if (t->kind == 7 && t->iconValue == 0) {
        call = t->prev;
        if (call == 0 || call->kind != 0xe) {
            if (s->pre == 0 || s->pre->next == 0 || (call = s->pre->next->tail) == 0 ||
                call->kind != 0xe)
                return 0;
            fromPre = 1;
        } else {
            fromPre = 0;
        }
        if (call->src->kind == 4 &&
            (SymIsNoReturn(call->src->sym) || (signed char)call->field_40 < 0)) {
            if (fromPre)
                call = t->prev;
            Tuple::Free(t);
            s->tail = call;
            call->next = 0;
            return 1;
        }
    }
    return 0;
}








