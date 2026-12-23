// Remembers the indirections through pointers that hold the same common expression, so that accesses to the same
// storage get the same alias set (interf.obj).
#include "accessors.h"

struct tagSYM {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08: 3 a common expression
    unsigned char field_9[0x38 - 9];
    unsigned cse;                   // 0x38: the common expression the symbol holds
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c: 6 an indirection
    unsigned char flags;            // 0x0d: 1 an instruction
    unsigned char field_e[2];
    unsigned type;                  // 0x10
    unsigned char field_14[0x24 - 0x14];
    tagSYM *sym;                    // 0x24
    unsigned pas;                   // 0x28: an indirection's alias set
    unsigned char field_2c[4];
    Tuple *src;                     // 0x30: an instruction's sources, an indirection's base
    Tuple *dst;                     // 0x34
};

struct CseRef {
    Tuple *instr;                   // 0x00
    Tuple *tuple;                   // 0x04: the indirection
    long delta;                     // 0x08: how far it is from the first one
    CseRef *next;                   // 0x0c: the same address
    CseRef *offsets;                // 0x10: the same pointer at other offsets
};

char *getmem(unsigned pool, unsigned size);
int ItfCSEConstDiff(unsigned a, unsigned b, long *diff);

extern __declspec(thread) unsigned tls_ec60;    // the first alias set that is not a fixed one
extern __declspec(thread) CseRef **tls_ecc8;
extern __declspec(thread) unsigned tls_eccc;    // how many entries it has, at most 0x400

static __forceinline int IsSymOrReg(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x100a4850 forced 0,1,2,3,4,5,6,27,28,29,31,30,7,8,9,10,11,26,12,13,14,15,18,19,20,21,22,16,17,23,24,25; order 17 1 < 2
void ItfCSERememberEqIndir(Tuple *first, Tuple *last)
{
    for (Tuple *t = first;; t = t->next) {
        if (t->flags & 1) {
            int inSrc = 0;
            for (Tuple *op = t->dst;; op = op->next) {
                if (!op) {
                    if (inSrc++)
                        break;
                    op = t->src;
                    if (!op)
                        break;
                }
                if (op->kind != 6)
                    continue;
                Tuple *base = op->src;
                if (!base || !IsSymOrReg(base) || base->sym->kind != 3)
                    continue;
                unsigned cse = base->sym->cse;
                unsigned pas = op->pas;
                if (pas == 1 || pas >= tls_ec60 || !cse)
                    continue;
                CseRef *ref = (CseRef *)getmem(8, sizeof(CseRef));
                ref->delta = 0;
                ref->instr = t;
                ref->tuple = op;
                long delta;
                unsigned i = 0;
                if (i < tls_eccc) {
                    // The original reads the table before the first pass and again at the end of each.
                    CseRef **refs = tls_ecc8;
                    do {
                        Tuple *other = refs[i]->tuple;
                        if (ItfCSEConstDiff(cse, other->src->sym->cse, &delta) && op->type == other->type && pas == other->pas)
                            break;
                        refs = tls_ecc8;
                        i++;
                    } while (i < tls_eccc);
                }
                if (i == tls_eccc) {
                    if (tls_eccc == 0x400)
                        return;
                    tls_ecc8[tls_eccc] = ref;
                    tls_eccc++;
                } else if (delta == 0) {
                    ref->next = tls_ecc8[i];
                    tls_ecc8[i] = ref;
                } else {
                    ref->delta = delta;
                    ref->next = tls_ecc8[i]->offsets;
                    tls_ecc8[i]->offsets = ref;
                }
            }
        }
        if (t == last)
            return;
    }
}
