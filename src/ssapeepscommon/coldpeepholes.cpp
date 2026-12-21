#include "ssa.h"

struct tagSYMBOL;
union tagYMMVALTYPE;

extern const unsigned long RegAttrib[];
extern unsigned long Opcode_dope[];
extern __declspec(thread) int tls_index;

int __fastcall PpCcLiveAtTuple(Tuple *);
Tuple *__fastcall PpSsaFindDef(Tuple *, Tuple **);
int __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall PrependSrc(Tuple *, Tuple *);
void __fastcall PpAddCcDst(Tuple *);
int __fastcall MapOpcode(int);
Tuple *__fastcall MscIsXmmConst(Tuple *, void *);
Tuple *__fastcall MscIsYmmConst(Tuple *, void *);
Tuple *__fastcall PpCanPropagateForward(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupRemoveSrc(Tuple *, Tuple *);
int __fastcall LoMoveOpcode(int);
int __fastcall PpSsaIsBroadcast(Tuple *, int);
Tuple *__fastcall UseLeaf(Tuple *);
void __fastcall SzoRetypeLeaf(Tuple *, unsigned);
void __fastcall Init(unsigned, int, void *, void *);
unsigned char __fastcall allshr(unsigned __int64, unsigned);

static __forceinline bool IsTrackedOperand(Tuple *p)
{
    unsigned char k = p->kind;
    if (!((1u << (k & 31)) & 6) && !((1u << (k & 31)) & 0x60))
        return false;
    if (k == 1 && p->reg && p->reg->kind == 1 && (RegAttrib[p->reg->number] & 4))
        return false;
    return true;
}

// @ 0x1007fc20 open 88% regalloc: operand masks merge, the recursive maximum is initialized early and costs an extra stack slot
int __fastcall PpSsaDependencyDepth(Tuple *t, int depth)
{
    if (depth <= 0 || !IsTrackedOperand(t) || !t->udLink)
        return 0;
    Tuple *ignored;
    Tuple *def = PpSsaFindDef(t, &ignored);
    if (!def)
        return 0;
    if (!(def->flags & 1))
        return 1;
    if (def->opcode == 0x529)
        return 10;
    int cost = def->opcode != 0x52a;
    depth -= cost;
    if (depth <= 0)
        return cost;
    int best = 0;
    for (Tuple *p = def->src; p; p = p->next) {
        if (p->kind == 1 || ((unsigned)p->block & 0x80)) {
            // The larger result is evaluated a second time in the original.
            if (PpSsaDependencyDepth(p, depth) > best)
                best = PpSsaDependencyDepth(p, depth);
            if (best >= depth)
                break;
        }
    }
    return best > depth ? best : best + cost;
}

// @ 0x100762b0 open other: the wide shift tests and the rewrite tail are profile-split; the build does not reproduce the cold block at 0x102cc904
int __fastcall PpSsaMovMinusOne(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    if (src->kind != 7)
        return 0;
    unsigned short type = t->type & 0xfff;
    if (type == 1)
        return 0;
    void *thread = (void *)(*(void **)(*(char **)tls_index));
    (void)thread;
    Tuple *dst = t->dst;
    if (dst->kind != 1 || !dst->reg || dst->reg->kind != 1)
        return 0;
    if (src->field_28 != -1 || src->field_2c == -1)
        return 0;
    if (type == 4) {
        if (src->field_28 != -1 || src->field_2c == 0)
            return 0;
        if (type != 2)
            return 0;
    }
    if (PpCcLiveAtTuple(t))
        return 0;
    if (dst->block && ((unsigned long)dst->block & 0x100))
        return 0;
    SsaRemoveAllUses(t);
    Tuple *d = t->dst;
    PrependSrc(t, d);
    t->src->prev = 0;
    PpAddCcDst(t);
    SsaAddAllUses(t);
    t->opcode = MapOpcode(0x16d);
    *out = t;
    return 1;
}

tagSYMBOL *__fastcall PpSsaIsVectorConstant(Tuple *t, tagYMMVALTYPE *valueType);

// @ 0x101b1cf0 open other: the profile-split definition walk and the exception rewrite are not reproduced byte for byte
int __fastcall PpSsaExtract(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    if (!src)
        return 0;
    Tuple *def = 0;
    Tuple *use = src->next;
    unsigned constWord = 0;
    unsigned char constKind = 0;
    if (use && use->kind == 7) {
        Tuple *reg = use->next;
        if (!reg)
            return 0;
        constWord = (unsigned)reg->field_28;
        constKind = (unsigned char)constWord;
        use = reg;
    } else {
        use = 0;
    }
    def = PpSsaFindDef(src, &use);
    if (!def || !def->src || !def->src->next)
        return 0;
    if (!use)
        use = def->src->next;
    unsigned op = t->opcode;
    if (op < 0x145 || op > 0x146) {
        if (op != 0x247 && op != 0x310 && op != 0x32d && op != 0x32f)
            return 0;
    }
    Tuple *d = t->dst;
    if (!d)
        return 0;
    if (d->kind == 2) {
        if (def->opcode != 0x28d && def->opcode != 0x3d6)
            return 0;
        Tuple *reg = use->next;
        unsigned low = (unsigned)reg->field_28 & 3;
        unsigned __int64 wide = ((unsigned __int64)reg->field_2c << 32) | (unsigned)reg->field_28;
        unsigned amount = (low + low) * 8;
        unsigned __int64 shifted = allshr(wide, (unsigned char)amount);
        if (shifted == 0 && !(Opcode_dope[op] & 0x4000000))
            op = 0x342;
        else
            op = 0x159;
        if (!PpCanPropagateForward(use, d, t))
            return 0;
        PpSsaTupReplaceSrc(t, use, d);
    } else if (d->kind == 6) {
        unsigned defOp = def->opcode - 0x28c;
        if (defOp != 0 && defOp != 2 && defOp != 0x1c && defOp != 0x12b)
            return 0;
        Tuple *reg = use->next;
        unsigned low = (unsigned)reg->field_28 & 3;
        if (constKind == 6 || !(Opcode_dope[op] & 0x4000000))
            op = 0x33e;
        else
            op = 0x154;
        if (!PpCanPropagateForward(use, d, t))
            return 0;
        PpSsaTupReplaceSrc(t, use, d);
    } else {
        return 0;
    }
    t->opcode = MapOpcode(op);
    *out = t->next;
    return 1;
}

// @ 0x101b0a50 open other: the broadcast/width tests and the vector rewrite are not reproduced byte for byte
int __fastcall PpSsaShuffleToBroadcast(Tuple *t, Tuple **out)
{
    Tuple *a = t->src;
    Tuple *b = a ? a->next : 0;
    Tuple *c = b ? b->next : 0;
    if (!c || c->kind != 7)
        return 0;
    unsigned short width = t->type & 0xfff;
    unsigned element = (t->field_14 >> 12) & 0x1f;
    if (element == 0xc && width <= 0x10) {
        if (PpSsaIsBroadcast(t, 16))
            return 0;
    } else if (element == 0xd || element == 0xe) {
        if (width > 0x10)
            return 0;
        if (PpSsaIsBroadcast(t, 16))
            return 0;
    }
    Tuple *def = 0;
    Tuple *source = PpSsaFindDef(a, &def);
    if (!source)
        return 0;
    Tuple *inner = source->src;
    if (PpSsaIsBroadcast(source, 16)) {
        if (source->type != t->type)
            return 0;
        PpSsaTupRemoveSrc(t, a);
        if (b)
            PpSsaTupRemoveSrc(t, b);
        t->opcode = MapOpcode(LoMoveOpcode(t->opcode));
        *out = t->next;
        return 1;
    }
    if (!inner || inner->kind != 2 || (inner->block && ((unsigned long)inner->block & 0x100)))
        return 0;
    unsigned short inWidth = inner->type & 0xfff;
    unsigned lanes = (unsigned)(t->kind & 3) + 1;
    if ((inWidth << 2) < (lanes << 2) || inner->field_2c != source->field_2c)
        return 0;
    if (!PpCanPropagateForward(inner, source, t))
        return 0;
    Tuple *leaf = UseLeaf(inner);
    leaf->block = (void *)((unsigned long)leaf->block & ~0x40u);
    void *args[3];
    args[0] = &lanes;
    args[1] = (void *)(unsigned long)((inner->type >> 12) & 0x1f);
    args[2] = 0;
    Init(lanes, (int)(lanes * 4), args, 0);
    SzoRetypeLeaf(leaf, lanes * 4);
    unsigned op = t->opcode;
    if (op == 0x28c || op == 0x20e || op == 0x2ad || op == 0x3d6)
        op = 0x329;
    else if (op == 0x342 || op == 0x33e || op == 0x154)
        op = 0x2ec;
    else if (op == 0x13f)
        op = 0x13f;
    else
        return 0;
    t->opcode = MapOpcode(op);
    *out = t->next;
    return 1;
}
