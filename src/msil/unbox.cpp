// build: ltcg /Ob1
// MSIL operators that work on the reader's stack of operands: unbox, castclass and the shifts.
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
enum TyBaseType { TYBT_INT = 1, TYBT_UINT = 2 };
enum TyFEAlign { TYFEA_DEFAULT = 0 };
class Tuple;
typedef void (*InsertFn)(Tuple *, Tuple *);

class TupleType {
public:
    unsigned bits;                                    // bits 0..11: the size, bits 12..16: the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};
struct tagSYM {
    char field_0[0xa];
    unsigned char gcFlags;
    char field_b[0xd];
    Tuple *definer;                                   // the instruction that sets a temporary
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    int field_14;
    Tuple *link;                                      // on the reader's stack, the entry below
    int field_1c;
    int field_20;
    tagSYM *sym;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                unsigned short, InsertFn, Tuple *);
    void set_isGcPtrRef(unsigned char);
};

// What the functions here read in the thread's block.
__declspec(thread) unsigned char tls_0[0xdcc0];
#define OBJECT_TYPE (*(TupleType *)(tls_0 + 0xdca0))  // the type of an object reference
extern TupleType g_103fa1a4;
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);

__declspec(noinline) void Tuple::set_isGcPtrRef(unsigned char value)
{
    flags = (unsigned char)((flags & 0x7f) | (value << 7));
}
// MSILLoweredUnary (0x101ff4a0, helpers.cpp) passes a flag it was given, so the link keeps the argument.
void MarkResult(Tuple *t, int gc)
{
    t->set_isGcPtrRef((unsigned char)gc);
}

// @ 0x102012b0 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; reg _object$1 esi; reg _type$1 edi; reg _second$1 esi; reg _below$1 ebx; reg t282 ecx; reg s29 ecx; reg s352 edx; reg t286 ecx
Tuple *MSILUnbox(Tuple *object, Tuple *type, Tuple *where)
{
    Tuple *result = Tuple::MakeTmpReg(OBJECT_TYPE);
    result->set_isGcPtrRef(1);
    result->sym->gcFlags |= 0x40;
    Tuple *below = object->link;
    Tuple *second = Tuple::MakeTmpUnary(0x50d, object->type, object, Tuple::InsertBefore, where);
    Tuple *first = Tuple::MakeTmpUnary(0x50d, type->type, type, Tuple::InsertBefore, second);
    result->sym->definer = Tuple::MakeIntrinsic(0x50d, OBJECT_TYPE, result, second->dst, first->dst, 0, 0, 0x21e,
                                                Tuple::InsertBefore, where);
    Tuple *copy = Tuple::Copy(result, MEMPOOL_DEFAULT);
    copy->link = below;
    return copy;
}

// @ 0x101fc0d0 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; reg _object$1 esi; reg _type$1 edi; reg _second$1 esi; reg _below$1 ebx; reg t282 ecx; reg s29 ecx; reg s352 edx; reg t286 ecx
Tuple *MSILCast(Tuple *object, Tuple *type, Tuple *where)
{
    Tuple *result = Tuple::MakeTmpReg(OBJECT_TYPE);
    result->set_isGcPtrRef(1);
    result->sym->gcFlags |= 0x40;
    Tuple *below = object->link;
    Tuple *second = Tuple::MakeTmpUnary(0x50d, object->type, object, Tuple::InsertBefore, where);
    Tuple *first = Tuple::MakeTmpUnary(0x50d, type->type, type, Tuple::InsertBefore, second);
    result->sym->definer = Tuple::MakeIntrinsic(0x50d, OBJECT_TYPE, result, second->dst, first->dst, 0, 0, 0x17b,
                                                Tuple::InsertBefore, where);
    Tuple *copy = Tuple::Copy(result, MEMPOOL_DEFAULT);
    copy->link = below;
    return copy;
}

// @ 0x10200a00 open 91%
Tuple *MSILShift(Tuple *count, unsigned long opcode, Tuple *where, int isUnsigned)
{
    Tuple *last;
    Tuple *value = count->link;
    if (count->type.bits != g_103fa1a4.bits) {
        last = where->link;
        RdrAddCvts(&count, g_103fa1a4, &last);
    }
    Tuple *operand = value;
    Tuple *below = operand->link;
    TupleType type = value->type;
    if (isUnsigned && (type.bits & 0x1f000) != TYBT_UINT << 12) {
        type = TupleType(TYBT_UINT, type.bits & 0xfff, TYFEA_DEFAULT);
        last = where->link;
        RdrAddCvts(&operand, type, &last);
    }
    Tuple *shift = Tuple::MakeTmpBinary(opcode, type, operand, count, Tuple::InsertBefore, where);
    Tuple *copy = Tuple::Copy(shift->dst, MEMPOOL_DEFAULT);
    copy->link = below;
    return copy;
}
