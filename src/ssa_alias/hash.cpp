// Symbol-address and indirect-base hash functions.
#include "ssa.h"
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(prev)

// @ 0x1017bb50 open layout: the insertion path is placed after the early-exit blocks; the build keeps it in line
int SsaOptHshSymAddr(Tuple *t)
{
    unsigned key;
    if (t->kind == 4) {
        key = (unsigned)((SymOperand *)t->field_24)->value;
    } else {
        SymOperand *operand = (SymOperand *)t->field_24;
        key = ((tagSYM *)operand->sym)->field_20 + operand->value;
    }
    unsigned bucket = key % 0xd3;
    HshEntry *e = tls_11494[bucket];
    while (e) {
        Tuple *cand = e->tuple;
        if (((1u << cand->kind) & 0x18) && SsaCmpTupleTrees(t, cand))
            return e->value;
        e = e->next;
    }
    HshEntry *fresh = (HshEntry *)getmem(MEMPOOL_17, sizeof(HshEntry));
    ++tls_114a4;
    fresh->value = tls_114a4;
    fresh->tuple = t;
    fresh->next = tls_11494[bucket];
    tls_11494[bucket] = fresh;
    return tls_114a4;
}

// @ 0x1017c2b0 open 75% layout: rare blocks are moved into the cold area, this build keeps them in line
int SsaOptBucketIndirBase(Tuple *t)
{
    Tuple *p = t;
    if (((1u << Read_kind(t)) & 6) && t->field_24) {
        Tuple *base = (Tuple *)t->field_24;
        if (Read_prev(base) && Read_prev(base)->src) {
            Tuple *src = Read_prev(base)->src;
            if (Read_kind(src) != 0xa && Read_kind(src) != 0xb)
                p = src;
        }
    }
    for (;;) {
        if (Read_kind(p) == 6)
            return SsaDetermineIndirBucket(p);
        if (((1u << Read_kind(p)) & 6) == 0)
            return SsaOptHshLeaf(p);
        if (Read_kind(p) == 1) {
            Tuple *operand = (Tuple *)p->field_28;
            if (operand && Read_kind(operand) == 1 && ((tagSYM *)operand->field_28)->kind == 1)
                return SsaDetermineIndirBucket(p);
            return SsaOptHshLeaf(p);
        }
        Tuple *prev = Read_prev(p);
        if (!prev)
            return SsaOptHshLeaf(p);
        if (prev->flags & 1) {
            if (((unsigned)prev->field_14 & 3) == 2) {
                Tuple *def = SsaDeriveLvalDef(prev, 0);
                return (int)tls_11488[def->field_14 >> 2];
            }
            return (int)tls_11488[prev->field_14 >> 2];
        }
        if ((1u << Read_kind(p)) & 0x60)
            return SsaOptHshLeaf(p);
        return SsaDetermineIndirBucket(p);
    }
}
