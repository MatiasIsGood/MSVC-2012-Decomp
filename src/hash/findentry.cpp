// build: ltcg /O2 /Oy-
// hash.obj: looks up an expression in the value hash table.
#include "valuehash.h"

// three types that may be shared with each other and with short vector types
extern TupleType g_103f3884;
extern TupleType g_103f3888;
extern TupleType g_103f388c;

// The callees as the whole program's build knows them: which registers they leave alone and that they only read the
// types they are given. The first two stand in for the originals (tupleType/canenreg.cpp has them too).
extern int g_10002820[];
unsigned char TyMdCanEnReg(TupleType type);
__declspec(noinline) int TupleType::GetIndex() const
{
    return bits;
}
__declspec(noinline) unsigned char TyMdCanEnReg(TupleType type)
{
    TupleType *p = &type;
    return (unsigned char)(p->bits & 1);
}
__declspec(noinline) int TupleType::CanEnreg() const
{
    int index = GetIndex();
    if (TyMdCanEnReg(*this) == 1)
        return 1;
    return g_10002820[index];
}
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    unsigned x = a.bits, y = b.bits, i;
    for (i = 0; i < 32; i++)
        if (((x >> i) ^ (y >> i)) & 1)
            return false;
    return true;
}
__declspec(noinline) unsigned char Tuple::IsOpcodeCommutative(unsigned long op)
{
    if (op != 0x52c && op != 0x52e) {
        if (op <= 0x530)
            return 0;
        if (op <= 0x533)
            return 1;
        if (op > 0x540)
            return 0;
        if (op <= 0x53e)
            return 0;
    }
    return 1;
}

// Not 0 when the two operands are different values; only the low byte of the answer counts.
static __forceinline unsigned char LeafsDiffer(Tuple *a, Tuple *b)
{
    return (unsigned char)Tuple::CmpLeafs(a, b);
}
// The promised pointer keeps this read apart from the ones around it.
static __forceinline Tuple *NextOf(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}
static __forceinline unsigned IsInteger(const TupleType &type)
{
    return (1 << type.BaseType()) & 0x1e;
}
// One test per kind, not one chain of ||: the original reads the size anew for each.
static __forceinline bool IsShortVector(const TupleType &type)
{
    if (type.BaseType() == 0xc && type.Size() <= 16)
        return true;
    if (type.BaseType() == 0xd && type.Size() <= 16)
        return true;
    return type.BaseType() == 0xe && type.Size() <= 16;
}

// Whether a value of type `have` can stand for one of type `want`.
static __forceinline bool HshTypesMatch(tagHASHENTRY *entry, TupleType want)
{
    if (entry->type.bits == want.bits)
        return true;
    if (IsInteger(entry->type)) {
        if (!IsInteger(want)) {
            unsigned base = want.BaseType();
            if (tls_0.state.strictTypes || (base != 6 && base != 7) || !want.CanEnreg())
                return false;
        }
        return entry->type.Size() == want.Size();
    }
    if (entry->type.BaseType() == 6 || entry->type.BaseType() == 7) {
        if (!(IsInteger(want) && !tls_0.state.strictTypes && entry->type.CanEnreg())
            && want.BaseType() != 6 && want.BaseType() != 7)
            return false;
        return entry->type.Size() == want.Size();
    }
    if (entry->type.bits == g_103f3884.bits || entry->type.bits == g_103f3888.bits || entry->type.bits == g_103f388c.bits ||
        IsShortVector(entry->type)) {
        return TupleType::EquivType(want, g_103f3884) || TupleType::EquivType(want, g_103f3888) ||
               TupleType::EquivType(want, g_103f388c) || IsShortVector(want);
    }
    return false;
}

// @ 0x100a1f20 open 86%
tagHASHENTRY *HshFindEntry(unsigned hash, unsigned long opcode, TupleType type)
{
    tagHASHENTRY *entry;
    int i;
    Tuple *src, *key;
    switch (opcode) {
    default:
        for (entry = tls_0.state.buckets[hash]; entry; entry = entry->next) {
            if (entry->opcode == opcode && HshTypesMatch(entry, type)) {
                for (src = entry->src, i = 0; src; src = src->next, ++i) {
                    if (!tls_0.state.sources[i])
                        break;
                    if (LeafsDiffer(src, tls_0.state.sources[i]))
                        break;
                }
                if (!src && !tls_0.state.sources[i])
                    break;
                // the operands of a commutative operator the other way round
                if (Tuple::IsOpcodeCommutative(opcode) && !LeafsDiffer(entry->src, tls_0.state.sources[1]) &&
                    !LeafsDiffer(NextOf(entry->src), tls_0.state.sources[0]))
                    break;
            }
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
            // the same search as above but for the comparison of the types
            for (entry = tls_0.state.buckets[hash]; entry; entry = entry->next) {
                if (entry->opcode == opcode && entry->type.bits == type.bits) {
                    for (src = entry->src, i = 0; src; src = src->next, ++i) {
                        if (!tls_0.state.sources[i])
                            break;
                        if (LeafsDiffer(src, tls_0.state.sources[i]))
                            break;
                    }
                    if (!src && !tls_0.state.sources[i])
                        break;
                    if (Tuple::IsOpcodeCommutative(opcode) && !LeafsDiffer(entry->src, tls_0.state.sources[1]) &&
                        !LeafsDiffer(NextOf(entry->src), tls_0.state.sources[0]))
                        break;
                }
            }
            break;
        }
        for (entry = State()->buckets[hash]; entry; entry = entry->next) {
            if (entry->opcode == 0x514 && entry->type.IsCompatibleWith(type) &&
                !LeafsDiffer(entry->src, tls_0.state.sources[0]) &&
                TupleType::EquivType(entry->src->type, (key = tls_0.state.sources[0])->type)) {
                if (!(key->type.BaseType() == 5 && IsInteger(type)) && !tls_0.state.strictTypes)
                    break;
                if ((entry->type.BaseType() == 1) == (type.BaseType() == 1))
                    break;
            }
        }
        break;
    }
    return entry;
}
