// Bounds checking, leaf-type repair and type consistency checking from the
// loop optimiser. The offsets, opcodes and callees are read off the
// disassembly of 17.00.61030.
#include "loptint.h"
#include "accessors.h"

CHECKED_READ(kind)

static unsigned char BoundOkTest(Tuple *a, Tuple *b, TupleType bound)
{
    if (!IsCompatibleWith(&bound, (Tuple *)&a->type))
        return 0;
    if (!IsCompatibleWith(&bound, (Tuple *)&b->type))
        return 0;

    unsigned long op = bound.bits;
    if (op == 0x52c) {
        if (a->kind != 7 && a->kind != 3) return 0;
        if (b->kind != 7 && b->kind != 3) return 0;
        if (a->kind != b->kind) return 0;
        if (OvSubtractOverflowed(&bound, (__int64)a->field_28 | ((__int64)a->field_2c << 32),
                                 (__int64)b->field_28 | ((__int64)b->field_2c << 32)))
            return 0;
        return 1;
    }
    if (op == 0x52d) {
        if (a->kind != 7 && a->kind != 3) return 0;
        if (b->kind != 7 && b->kind != 3) return 0;
        if (a->kind != b->kind) return 0;
        if (OvAddOverflowed(&bound, (__int64)a->field_28 | ((__int64)a->field_2c << 32),
                            (__int64)b->field_28 | ((__int64)b->field_2c << 32)))
            return 0;
        return 1;
    }
    if (op == 0x52e) {
        if (a->kind != 7 || b->kind != 7) return 0;
        __int64 x = (__int64)a->field_28 | ((__int64)a->field_2c << 32);
        if (OvAddOverflowed(&bound, x, 1)) return 0;
        x += 1;
        if (OvMultiplyOverflowed(&bound, x,
                                 (__int64)b->field_28 | ((__int64)b->field_2c << 32)))
            return 0;
        return 1;
    }
    return 0;
}

unsigned char LoptBoundOk(TupleType bound, unsigned long flags, Tuple *lhs, Tuple *rhs, tagLOOP *loop);

// @ 0x10160e20 open 75% layout: the original moves the seven SbvTestBit/SbvSetBit cases into a cold piece; the build keeps them in line with a different loop rotation
void LoptChangeLeafType(Tuple *t, TupleType type)
{
    int wasRC = 0, wasIV = 0;
    tagSYM *sym = 0;
    if ((1 << Read_kind(t)) & 6) {
        sym = (tagSYM *)t->sym;
        unsigned short bits = sym->field_3a;
        wasRC = bits & 1;
        wasIV = (bits >> 1) & 1;
    }
    ChangeLeafType(t, type);
    if (!wasIV && !wasRC)
        return;
    if ((1 << Read_kind(t)) & 6)
        t->sym = (tagSYM *)sym;
    if (wasRC && ((1 << Read_kind(t)) & 6)) {
        tagSYM *now = (tagSYM *)t->sym;
        now->field_3a |= 2;
    }
    if (wasIV && sym) {
        unsigned long key = sym->field_20;
        if (SbvTestBit(tls_dd94, key)) SbvSetBit(tls_dd94, (unsigned long)t->sym);
        if (SbvTestBit(tls_de14, key)) SbvSetBit(tls_de14, (unsigned long)t->sym);
        if (SbvTestBit(tls_de28, key)) SbvSetBit(tls_de28, (unsigned long)t->sym);
        if (SbvTestBit(tls_de1c, key)) SbvSetBit(tls_de1c, (unsigned long)t->sym);
        if (SbvTestBit(tls_de20, key)) SbvSetBit(tls_de20, (unsigned long)t->sym);
        if (SbvTestBit(tls_de18, key)) SbvSetBit(tls_de18, (unsigned long)t->sym);
        if (tls_de2c && SbvTestBit((tagBV *)tls_de2c, key))
            SbvSetBit((tagBV *)tls_de2c, (unsigned long)t->sym);
    }
}

// @ 0x1019ca10 open schedule: the build rotates the work-list loop and merges the two ConsistencyType tests; the original keeps a separate delayed-add path
int LoptConsistentTypes(Tuple *t)
{
    tagSYM *sym = t->sym;
    Tuple *pending[0x14];
    int count = 1;
    int added = 0;
    pending[0] = (Tuple *)sym;
    if (!sym->field_60)
        return 1;
    for (Tuple *use = ((Tuple *)sym->field_60)->next; use; use = use->next) {
        Tuple *def = (Tuple *)use->dst;
        unsigned long op = (unsigned long)def->opcode;
        if (op != 0x510 && op != 0x514 && op != 0x516
            && !(op >= 0x52c && op <= 0x52e))
            continue;
        if (op >= 0x52c && op <= 0x52e) {
            if (((Tuple *)def->dst)->kind != 2)
                continue;
            Tuple *src = def->src;
            if (src) {
                int baseA = (src->type.bits >> 12) & 0x1f;
                int baseB = (((Tuple *)def->dst)->type.bits >> 12) & 0x1f;
                if ((baseA == 1) == (baseB == 1)) {
                    if (src->kind != 2) continue;
                    if (((Tuple *)src->sym)->type.bits == src->type.bits)
                        continue;
                }
            }
        }
        if (op == 0x52e) {
            if (((Tuple *)def->src)->kind == 2
                && (Tuple *)((Tuple *)def->src)->sym == def->dst)
                continue;
        }
        Tuple *key = (Tuple *)((Tuple *)def->dst)->sym;
        if (key && LoptAddToArrayIfNotThere(key, (unsigned *)&count, added, (Tuple *)pending))
            continue;
        if (def->dst != (Tuple *)sym) {
            Tuple *k2 = (Tuple *)((Tuple *)def->dst)->sym;
            if (k2 && LoptAddToArrayIfNotThere(k2, (unsigned *)&count, added, (Tuple *)pending))
                continue;
        }
        return 0;
    }
    return 1;
}
