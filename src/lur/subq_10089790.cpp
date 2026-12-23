// @ 0x10089790 open 53% regalloc: reconstructed from the 2005 source (MSVC-2005-Decomp/c2/lur.c:1586) with 2012 names from the listing (LurStillInLoop, SsaCountRealUses, FindBlock, FPMOperationIsAllowed, LurReductionOnlyInStride; OPASSIGN 0x510, OPPAREN 0x517, OPADD 0x52c, OPSUB 0x52d, TK_ENTRY 1); the 2012 body is restructured versus 2005 (LurStillInLoop replaces the inline block walk) and several nested branches (NoCodeGenPass / kind 3/4/5/6 paths) are approximated, registers and profiled block order differ
// Reduction detection for loop unrolling: is the instruction a reduction step (acc = acc op x in the loop)?
// Returns the defining instruction (lur.obj).
struct tagLOOP;
class Tuple;

struct tagSYM {
    char pad_00[0x18];
    Tuple *def;                    // +0x18
};

class Tuple {
public:
    void *vtable;                  // +0
    Tuple *next;                   // +4
    int opcode;                    // +8
    unsigned char kind;            // +c
    unsigned char flags;           // +d
    unsigned char field_e;         // +e
    unsigned char condition;       // +f
    int f10, f14;                  // +10 +14
    Tuple *pair;                   // +18
    int f1c, f20, f24, f28, f2c;
    Tuple *src;                    // +30
    Tuple *dst;                    // +34
};

int __fastcall LurStillInLoop(Tuple *, tagLOOP *);
int __fastcall SsaCountRealUses(unsigned);
Tuple *__fastcall FindBlock(Tuple *);
int __fastcall FPMOperationIsAllowed(int);
int __fastcall LurReductionOnlyInStride(tagLOOP *, Tuple *, tagSYM *);
extern int NoCodeGenPass;

static __forceinline unsigned long TkBit(Tuple *t)
{
    return (1u << t->kind) & 6;
}

Tuple *__fastcall LurDeriveReduction(Tuple *instr, tagLOOP *loop, Tuple **outDef, Tuple **outInit)
{
    Tuple *dst0 = instr->dst;
    Tuple *s;
    Tuple *d;
    Tuple *d2;
    Tuple *cand = 0;
    Tuple *p;
    Tuple *s2;
    unsigned char k;
    int n = 0, idx = 0;
    int inLoop = 0, inc = 0, found = 0;
    unsigned long bit;

    if ((dst0->f10 & 0x1f000) == 0x5000 && !FPMOperationIsAllowed(0xb))
        return 0;

    *outDef = 0;
    for (s = instr->src; s; s = s->next)
        if (++n > 2)
            return 0;

    for (s = instr->src; s; s = s->next) {
        p = s->pair;
        if (p != 0) {
            d = p->pair;
            if (d != 0 && d->kind != 1 && LurStillInLoop(d, loop)) {
                cand = d;
                continue;
            }
            if (p->pair != 0) {
                *outInit = p->pair;
                inLoop = 1;
            }
        }
    }
    if (inLoop && cand != 0 && (cand->opcode == 0x510 || cand->opcode == 0x517)) {
        s = cand->src;
        k = s->kind;
        if (s->pair != 0 && k != 4) {
            d2 = s->pair->pair;
            *outDef = d2;
            if (d2 == 0 || (d2->opcode != 0x52c && d2->opcode != 0x52d))
                return 0;
            for (s2 = d2->src; s2; s2 = s2->next) {
                bit = TkBit(s2);
                if (s2->pair == dst0) {
                    if (d2->opcode == 0x52d && idx > 0)
                        return 0;
                    if (!found)
                        found = 1;
                    idx++;
                    continue;
                }
                if (bit && ((tagSYM *)s2->pair)->def != 0) {
                    inc = 1;
                    idx++;
                    continue;
                }
                if (s2->kind == 5) {
                    if (!bit)
                        return 0;
                    if (((tagSYM *)s2->pair)->def == 0)
                        return 0;
                } else if (bit) {
                    return 0;
                }
                idx++;
            }
            if (!found || !inc)
                return 0;
            return LurReductionOnlyInStride(loop, cand->dst, (tagSYM *)cand->dst->f24) ? cand : 0;
        }
    }
    return 0;
}
