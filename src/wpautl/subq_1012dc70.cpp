// @ 0x1012dc70 open 95% regalloc: c2 hoists the 0x180 constant into edi and merges the return/insert tails, so block order and registers differ from the profiled original
// WpaGenRangeFromAssume from wpautl.obj (also in the 2005 compiler, wpautl.c 10c031f0):
// the range of an assume/compare pair.
#include <utility>

class Tuple {
public:
    void *vtable;                            // 0x00
    Tuple *next;                             // 0x04
    union {
        int opcode;                          // 0x08
        unsigned char opcodeBytes[4];
    };
    unsigned char kind;                      // 0x0c
    char field_d[7];
    int field_14;                            // 0x14
    Tuple *field_18;                         // 0x18
    char field_1c[4];
    unsigned field_20;                       // 0x20
    char field_24[4];
    Tuple *field_28;                         // 0x28
    char field_2c[4];
    Tuple *src;                              // 0x30
    char field_34[8];
    unsigned char field_3c;                  // 0x3c
};

struct tagWPACONSTINFO {
    unsigned char kind;
    char field_1[7];
    union {
        __int64 integer;
        void *symbol;
    };
};

struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;
    int field_4;
    tagWPACONSTINFO low, high;
    unsigned char flags;
    unsigned char field_29;
    char field_2a[6];
};

unsigned char WpaSetRangeHelper(Tuple *, Tuple *, Tuple **, Tuple **, unsigned char *, unsigned char *);
tagWPARANGEDESC *WpaSetRangeDesc(tagWPARANGEDESC *, Tuple *, Tuple *, unsigned char, Tuple *, int);

extern unsigned char TupCCReverse[];
extern int RegAttrib[];

unsigned char __fastcall WpaGenRangeFromAssume(Tuple *t, tagWPACONSTINFO *constTab, tagWPARANGEDESC **rangeTab)
{
    Tuple *q = t->next;
    if (q != 0 && q->opcode == 0x552 && q->next != 0 && q->next->opcode == 0x58d) {
        unsigned char cc = q->field_3c;
        Tuple *first = t->src;
        unsigned char swapped = 0;
        Tuple *lo = 0;
        Tuple *hi = 0;
        Tuple *c;
        Tuple *var;

        if (1 << first->kind & 0x180) {          // first is a constant
            var = first->next;
            c = first;
            if (cc != 1 && cc != 2)
                cc = TupCCReverse[cc];
        } else {
            if (!(1 << first->next->kind & 0x180))
                return 1;
            var = first;
            c = first->next;
        }
        if (WpaSetRangeHelper(c, var, &lo, &hi, &cc, &swapped)) {
            tagWPARANGEDESC *d = WpaSetRangeDesc(0, lo, hi, cc, var, 0);
            d->field_29 = ((swapped == 0) & 1) | ((swapped & 1) * 2) | (d->field_29 & 0xfc);
            if ((1 << var->kind) & 0x66) {       // register or symbol kinds
                if (var->kind == 1) {
                    Tuple *x = var->field_28;
                    if (x != 0 && x->opcodeBytes[0] == 1 && (RegAttrib[x->field_20] & 4) != 0)
                        return 1;
                } else {
                    Tuple *def = var->field_18;
                    if (def != 0 && (unsigned)def->field_14 >> 2 != 0) {
                        unsigned n = (unsigned)def->field_14 >> 2;
                        d->next = rangeTab[n];
                        rangeTab[n] = d;
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}

