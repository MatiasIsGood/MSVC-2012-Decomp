// build: ltcg /O2 /Oy-
// hash.obj: looks up an expression in the value hash table.

class TupleType {
public:
    unsigned bits;                  // bits 0..11: size, bits 12..16: base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
    int IsCompatibleWith(TupleType other) const;
    int CanEnreg() const;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // +4
    int opcode;
    unsigned kind;
    TupleType type;                 // +0x10
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static unsigned char __fastcall IsOpcodeCommutative(unsigned long opcode);
};

struct tagHASHENTRY {
    tagHASHENTRY *next;             // +0
    unsigned long opcode;           // +4
    TupleType type;                 // +8
    Tuple *src;                     // +0xc: the source operands, linked by next
};

extern __declspec(thread) tagHASHENTRY *tls_e0f0[];   // the buckets
extern __declspec(thread) Tuple *tls_e2b4[];          // the source operands of the key being looked up
extern __declspec(thread) int tls_123f4;              // a flag that limits which types may share a value

// three types that may be shared with each other and with short vector types
extern TupleType g_103f3884;
extern TupleType g_103f3888;
extern TupleType g_103f388c;

// base types 1 to 4
static __forceinline bool IsClass1To4(TupleType type)
{
    return ((1 << type.BaseType()) & 0x1e) != 0;
}

static __forceinline bool IsClass6Or7(unsigned base)
{
    return base == 6 || base == 7;
}

static __forceinline bool IsShortVector(const TupleType &type)
{
    unsigned base = type.BaseType();
    return (base == 0xc && type.Size() <= 16) || (base == 0xd && type.Size() <= 16) ||
           (base == 0xe && type.Size() <= 16);
}

// Whether a value of type `have` can stand for one of type `want`.
static __forceinline bool HshTypesMatch(const TupleType &have, TupleType want)
{
    if (have.bits == want.bits)
        return true;
    if (IsClass1To4(have)) {
        if (!IsClass1To4(want)) {
            if (tls_123f4 || !IsClass6Or7(want.BaseType()) || !want.CanEnreg())
                return false;
        }
        return ((have.bits ^ want.bits) & 0xfff) == 0;
    }
    if (IsClass6Or7(have.BaseType())) {
        if (!(IsClass1To4(want) && !tls_123f4 && have.CanEnreg()) && !IsClass6Or7(want.BaseType()))
            return false;
        return ((have.bits ^ want.bits) & 0xfff) == 0;
    }
    if (have.bits == g_103f3884.bits || have.bits == g_103f3888.bits || have.bits == g_103f388c.bits ||
        IsShortVector(have)) {
        return TupleType::EquivType(want, g_103f3884) || TupleType::EquivType(want, g_103f3888) ||
               TupleType::EquivType(want, g_103f388c) || IsShortVector(want);
    }
    return false;
}

// Whether the entry's operands are those of the key, in either order for a commutative operator.
static __forceinline bool HshSameSources(tagHASHENTRY *entry, unsigned long opcode)
{
    Tuple *src = entry->src;
    int i = 0;
    while (src) {
        if (!tls_e2b4[i] || (unsigned char)Tuple::CmpLeafs(src, tls_e2b4[i]))
            break;
        src = src->next;
        ++i;
    }
    if (!src && !tls_e2b4[i])
        return true;
    if (Tuple::IsOpcodeCommutative(opcode)) {
        if (!(unsigned char)Tuple::CmpLeafs(entry->src, tls_e2b4[1]) &&
            !(unsigned char)Tuple::CmpLeafs(entry->src->next, tls_e2b4[0]))
            return true;
    }
    return false;
}

// @ 0x100a1f20 open 82% layout: whole body; the original keeps the hash/entry in ebx and the opcode in edi (ours edi and edx), takes one more stack slot, keeps the two copies of the source comparison apart (ours share a tail) and has the profile-driven block order with the swapped-operand compare of the strict loop in the cold area; /O2 stands for the profile (speed), /O1 gives a compare chain for the switch
tagHASHENTRY *__fastcall HshFindEntry(unsigned int hash, unsigned long opcode, TupleType type)
{
    tagHASHENTRY *entry;
    switch (opcode) {
    default:
        for (entry = tls_e0f0[hash]; entry; entry = entry->next) {
            if (entry->opcode == opcode && HshTypesMatch(entry->type, type) && HshSameSources(entry, opcode))
                break;
        }
        break;

    // the types must be the same for these (compatible, for 0x514)
    case 0x514:
    case 0x534:
    case 0x535:
    case 0x536:
    case 0x537:
    case 0x53d:
    case 0x541:
    case 0x542:
    case 0x543:
    case 0x544:
        if (opcode != 0x514) {
            for (entry = tls_e0f0[hash]; entry; entry = entry->next) {
                if (entry->opcode == opcode && entry->type.bits == type.bits && HshSameSources(entry, opcode))
                    break;
            }
        } else {
            for (entry = tls_e0f0[hash]; entry; entry = entry->next) {
                if (entry->opcode == 0x514 && entry->type.IsCompatibleWith(type) &&
                    !(unsigned char)Tuple::CmpLeafs(entry->src, tls_e2b4[0]) &&
                    TupleType::EquivType(entry->src->type, tls_e2b4[0]->type)) {
                    if (!(tls_e2b4[0]->type.BaseType() == 5 && IsClass1To4(type)) && !tls_123f4)
                        break;
                    if ((entry->type.BaseType() == 1) == (type.BaseType() == 1))
                        break;
                }
            }
        }
        break;
    }
    return entry;
}
