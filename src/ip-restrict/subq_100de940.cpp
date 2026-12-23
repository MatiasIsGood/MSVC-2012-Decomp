// Turning an "address of symbol" source operand into a plain symbol source.
#include "tuple.h"

struct tagSYMBOL;

// The symbol fields this walk reads (offsets from the listing).
struct tagSYM {
    TupleType type;            // 0x0
    void *field_4;             // 0x4: points at a record with a byte at 0x40
    unsigned char field_8;     // 0x8
    char field_9[3];
    tagSYM *field_c;           // 0xc: base symbol
    tagSYM *field_10;          // 0x10: chain
    char field_14[8];
    int field_1c;              // 0x1c
    char field_20[0x18];       // 0x20
    tagSYM *field_38;          // 0x38
    char field_3c[3];          // 0x3c: the flag word at 0x3b overlaps 0x3b..0x3e
    unsigned char field_3f;    // 0x3f
    tagSYM *field_40;          // 0x40
};

// Enumerator values not yet named; the call passes 1 and 0 (from the listing).
enum tagSSR_TYPE { SSR_UNNAMED };
enum tagMEMPOOL { POOL_UNNAMED };

tagSYMBOL *newsym(tagSSR_TYPE, tagMEMPOOL);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
tagSYM *SymMakeUserVar(tagSYMBOL *);
Tuple *__fastcall Init(int *p, int a, int b, int c);
void __fastcall ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);

namespace InterProceduralRestrictAnalysis {
void __fastcall ChangeAddrSrcToSymSrc(Tuple *t);
}

// @ 0x100de940 open 95% regalloc: the original keeps next and the chain walk in stack slots (0x14-byte frame vs 0xc) and places the chain-flag loop before the newsym block
void __fastcall InterProceduralRestrictAnalysis::ChangeAddrSrcToSymSrc(Tuple *t)
{
    Tuple *src = t->src;
    while (src) {
        Tuple *next = src->next;
        if (src->kind == 3) {
            tagSYM *sym = (tagSYM *)src->sym;
            if (sym && sym->field_c == sym && sym->field_c->field_4 != 0 && sym->field_8 == 4 &&
                (((unsigned char *)sym->field_4)[0x40] & 1) == 0) {
                tagSYM *s = sym->field_38;
                if (!s) {
                    s = (tagSYM *)newsym((tagSSR_TYPE)1, (tagMEMPOOL)0);                    sym->field_38 = s;
                    SSSetKey((tagSYMBOL *)s, newkey());
                    s->field_1c = 8;
                    *(unsigned int *)((char *)s + 0x3b) =
                        (*(unsigned int *)((char *)s + 0x3b) & ~0x1cu) | 3;
                    s->field_3f = (s->field_3f & ~0xcu) | 2;
                }
                for (tagSYM *q = s; q; q = q->field_10)
                    *(unsigned char *)((char *)q + 0xa) |= 0x80;

                tagSYM *uv = SymMakeUserVar((tagSYMBOL *)s);
                int tmp;
                Init(&tmp, 2, *(unsigned short *)((char *)uv + 0x24),
                     *(unsigned short *)((char *)uv + 0x24));
                uv->field_40 = sym;
                int mask = *(int *)uv ^ tmp;
                *(int *)uv ^= mask & 0x1ffff;
                *((unsigned char *)uv + 0xb) |= 0x20;
                ReplaceSrc(t, src,
                           Tuple::MakeSym(0x4fc, *(TupleType *)uv, uv));
            }
        }
        src = next;
    }
}
