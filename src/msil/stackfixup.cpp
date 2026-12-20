// Stack merging at MSIL branch targets.
class Tuple;
enum tagMEMPOOL { MP_DEFAULT };
typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);
class TupleType {
public:
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 31; }
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM {
    char pad[0xa];
    unsigned char gcFlags;               // 0xa
};
class Tuple {
public:
    char pad[0xc];
    unsigned char kind, flags;
    char pad_e[2];
    TupleType type;
    int field_14;                        // 0x14
    Tuple *prev;
    char pad_1c[8];
    tagSYM *sym;                         // 0x24

    static Tuple *MakeTmpVar(TupleType);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, InsertFn, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    void set_isGcPtrRef(unsigned char);
};
struct tag_TARGETFIXUPLIST {
    tag_TARGETFIXUPLIST *next;
    Tuple *stack;
    unsigned offset;
};
extern TupleType g_103fa184;
char *getmem(unsigned, unsigned);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);

// @ 0x101fdaf0 open 97% frame: padding and duplicated insertion link load
Tuple *__fastcall MSILHandleNonEmptyStack(Tuple *stack, unsigned offset,
                                         tag_TARGETFIXUPLIST **fixups, Tuple *where)
{
    Tuple *expected = 0;
    tag_TARGETFIXUPLIST *p = *fixups;
    for (; p; p = p->next) {
        if (p->offset == offset)
            break;
        if (p->offset > offset) {
            p = 0;
            break;
        }
    }
    if (p) {
        expected = p->stack;
    } else {
        Tuple *last;
        Tuple *value = stack;
        do {
            Tuple *tmp = Tuple::MakeTmpVar(value->type);
            if (!expected)
                expected = tmp;
            else
                last->prev = tmp;
            last = tmp;
            value = value->prev;
        } while (value);

        p = (tag_TARGETFIXUPLIST *)getmem(8, sizeof(*p));
        p->offset = offset;
        p->stack = expected;
        for (;;) {
            tag_TARGETFIXUPLIST *q = *fixups;
            if (!q)
                break;
            if (q->offset > offset)
                break;
            fixups = &q->next;
        }
        p->next = *fixups;
        *fixups = p;
    }

    Tuple *result = expected;
    Tuple *after = where->prev;
    do {
        if (stack->kind != 2 || stack->sym != expected->sym) {
            unsigned base = stack->type.BaseType();
            if (base == 6 || base == 7) {
                unsigned short size = (unsigned short)stack->type.bits & 0xfff;
                Tuple::MakeMbUnary(0x525, stack->type, Tuple::Copy(expected, MP_DEFAULT), stack,
                                   Tuple::MakeIntConst(g_103fa184, size),
                                   Tuple::InsertAfter, after);
            } else {
                if (expected->type.bits != stack->type.bits) {
                    Tuple *pos = where->prev;
                    Tuple *converted = Tuple::Copy(stack, MP_DEFAULT);
                    RdrAddCvts(&converted, expected->type, &pos);
                    converted->prev = stack->prev;
                    stack = converted;
                }
                if (stack->flags & 0x80) {
                    expected->set_isGcPtrRef(1);
                    expected->sym->gcFlags |= 0x40;
                }
                Tuple::MakeUnary(0x510, expected->type, Tuple::Copy(expected, MP_DEFAULT),
                                 stack, Tuple::InsertAfter, after);
            }
        }
        stack = stack->prev;
        expected = expected->prev;
    } while (stack);
    return result;
}
