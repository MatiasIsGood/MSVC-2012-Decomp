// @ 0x101892a0 open 84%
// FgEliminateTailRecursionInBlock (fgopt.obj): a block ending in `call self; [ret]; [goto exit]`
// becomes a jump to the top of the function. Shape from the 2005 source (c2/fgopt.c:146).
#include "fgopt_internal.h"

unsigned char __fastcall FgBlockHasOnlyFlow(tagBLOCK *b);
unsigned char __fastcall FgEliminateTailRecursionsInPredecessors(tagFUNC *f, tagBLOCK *b);
unsigned char __fastcall FgConvertTailRecursionToLoop(tagFUNC *f, tagBLOCK *b, Tuple *call);

// (1 << kind) & TK_SYMREF_MASK: the tuple kinds that carry a symbol reference.
#define TK_SYMREF_MASK 6u

static __forceinline int IsBranchOp(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline int IsCBranch(Tuple *t)
{
    return t->field_3c != 0 || t->opcode == 0x54d || IsBranchOp(t->opcode);
}

static __forceinline int Skippable(Tuple *t)
{
    if (t->kind == 0x14)
        return t->opcode == 0x58f;
    if (t->kind == 0x16)
        return t->opcode != 0x598 && t->opcode != 0x599;
    return 0;
}

unsigned char __fastcall FgEliminateTailRecursionInBlock(tagFUNC *f, tagBLOCK *b)
{
    Tuple *jmp = 0;
    Tuple *retTup = 0;
    Tuple *t;
    Tuple *call;

    if (FgBlockHasOnlyFlow(b))
        return FgEliminateTailRecursionsInPredecessors(f, b);
    for (t = b->last->prev; t && Skippable(t); t = t->prev)
        ;
    call = t;
    if (call->kind == 0x11 && !IsCBranch(call)) {
        jmp = call;
        for (call = call->prev; call && Skippable(call); call = call->prev)
            ;
    }
    if (call->kind != 0xe) {
        Tuple *d;
        Tuple *s;

        if (call->kind != 0xf)
            return 0;
        for (t = call->prev; t && Skippable(t); t = t->prev)
            ;
        if (t->kind != 0xe)
            return 0;
        d = t->dst;
        if (!d)
            return 0;
        s = call->src;
        if (!s)
            return 0;
        if (!((1u << d->kind) & TK_SYMREF_MASK) || !((1u << s->kind) & TK_SYMREF_MASK))
            return 0;
        if (d->field_24 != s->field_24)
            return 0;
        if (*(unsigned char *)(*(char **)&d->field_24 + 8) != 3)
            return 0;
        retTup = call;
        call = t;
    }
    if (call->src->kind == 4 && call->src->field_24 == f->sym &&
        FgConvertTailRecursionToLoop(f, b, call) == 1) {
        if (retTup)
            Tuple::Remove(retTup);
        if (jmp)
            Tuple::RemoveBranch(jmp);
        return 1;
    }
    return 0;
}
