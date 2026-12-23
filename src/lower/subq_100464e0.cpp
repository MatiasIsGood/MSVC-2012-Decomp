// Is this tuple an XMM move between memory and a register? (lower.obj)
#include "tuple.h"

// @ 0x100464e0 open 26% partial: only the first type/register checks and the alignment-marking path are reproduced; the inlined type-size walk in the cold area is not
struct tagSSR {
    char field_0[8];
    unsigned char opcode;       // +8
    char field_9[3];
    unsigned char field_b;      // +0xb
    char field_c[4];
    tagSSR *field_10;           // +0x10
    char field_14[0xc];
    unsigned field_20;          // +0x20
    char field_24[0xc];
    unsigned char field_30;     // +0x30
};
extern __declspec(thread) int tls_dcf4;
extern int FWvmSafe;

struct tagSYM {
    char field_0[8];
    unsigned char opcode;       // +8
    char field_9[2];
    unsigned char field_b;      // +0xb
    tagSYM *field_c;            // +0xc
    tagSYM *field_10;           // +0x10
    char field_14[0x1c];
    unsigned char field_30;     // +0x30
};
Tuple *__fastcall FindUse(int, Tuple *);
void __fastcall SsrChangeAlignment(tagSSR *, int);
__int64 __cdecl allshl(__int64, int);

int __fastcall LoIsXmmMbMove(Tuple *t)
{
    int result = 0;      // a symbol was marked
    int flagHigh = 0;
    int regIsXmm = 0;
    int aligned = 0;
    unsigned mask = 0xfff;
    unsigned size = 0x10;
    unsigned srcBits;
    unsigned dstBits;

    unsigned bt = (t->type.bits >> 12) & 0x1f;
    if (bt != 6 && bt != 7)
        return 0;
    if ((t->type.bits & mask) != size)
        return 0;
    Tuple *dst = t->dst;
    unsigned k = dst->kind;
    if (((1u << k) & 6) == 0)
        return 0;
    if (dst->reg == 0 || dst->reg->opcode != 1)
        return 0;
    srcBits = 1u << k;
    Tuple *src = t->src;
    k = src->kind;
    dstBits = 1u << k;
    if ((dstBits & 0x60) != 0) {
        if ((dstBits & 0xc) == 0)
            return 0;
        if ((dst->reg->field_b & 0x10) == 0)
            return 0;
        if ((allshl(1, 3) & 0x10) != 0) {
            regIsXmm = 1;
        } else if (dst->reg->field_30 != 2) {
            return 0;
        }
        if (regIsXmm && dst->reg->field_b != 1)
            return 0;
    } else {
        if ((srcBits & 6) == 0)
            return 0;
        if (src->reg->opcode != 3)
            return 0;
        unsigned base = (src->type.bits >> 12) & 0x1f;
        if (base == 0xc || base == 0xd || base == 0xe) {
            if ((src->type.bits & mask) <= size)
                flagHigh = 1;
        }
    }
    if ((t->type.bits & 0xfff) != 0x10)
        return 0;
    Tuple *use = FindUse(0, t);
    if (use->opcode == 0x577)
        return 0;

    if (tls_dcf4 == 0 && FWvmSafe != 0) {
        if (regIsXmm != 0 && (srcBits & 0xc) != 0 && (dstBits & 0xc) == 0) {
            Tuple *r = t->src;
            tagSSR *sym = (tagSSR *)r->reg;
            if (sym->opcode == 4 && sym->field_10->opcode == 4 &&
                sym->field_10->field_10 == sym->field_10 && sym->field_c == 0) {
                SsrChangeAlignment(sym, 1);
                aligned = 1;
            }
        }
    }
    result = aligned;
    return result;
}
