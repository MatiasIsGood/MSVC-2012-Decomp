// Disassembly helpers of the loop unroller (lur.obj).
#include "lur.h"
#include "accessors.h"

CHECKED_READ(kind)

int __fastcall DisamParseMultTerms(Tuple *a, Tuple *b);

struct Field24 { char pad_0[0x18]; int value; };
struct Field24Inner { char pad_0[0xc]; void *inner; };
struct Inner3a { char pad_0[0x3a]; unsigned char flags; };

static __forceinline bool isMultiplyOperand(Tuple *t)
{
    return (((unsigned)1 << t->kind) & 6) != 0;
}

static __forceinline bool hasMulValue(Tuple *t)
{
    return ((Field24 *)t->sym)->value != 0;
}

static __forceinline bool isWideOperand(Tuple *t)
{
    return (((unsigned)1 << t->kind) & 0x180) != 0;
}

static __forceinline bool isConstOperand(Tuple *t)
{
    if (t->kind != 2)
        return false;
    Field24 *f = (Field24 *)t->sym;
    void *inner = ((Field24Inner *)f)->inner;
    return (((Inner3a *)inner)->flags & 1) != 0;
}

// @ 0x101b1930 open 88% regalloc: original keeps the constant one in ebx across the calls; this build keeps it in edx and rematerialises it, with a frame and different instruction scheduling
int __fastcall DisamParseMultiply(Tuple *t)
{
    int i = 1;
    Tuple *a = t->src;
    if (((i << Read_kind(a)) & 6) && hasMulValue(a))
        return 0;
    Tuple *b = a->next;
    if (((i << Read_kind(b)) & 6)) {
        if (hasMulValue(b))
            return 0;
        if (((i << Read_kind(a)) & 0x180) && isConstOperand(b) && DisamParseMultTerms(a, b))
            return i;
        return 0;
    }
    if (((i << Read_kind(b)) & 0x180) && isConstOperand(a) && DisamParseMultTerms(b, a))
        return i;
    return 0;
}
