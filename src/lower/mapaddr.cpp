// Lowering: replacing addressing operations by their final form.
#include "globopt.h"
#include "accessors.h"

CHECKED_READ(field_18)

extern int g_103fa7b8;
extern unsigned g_103fa6fc;

Tuple *__fastcall Copy(Tuple *t, int pool);
Tuple *__fastcall MakeDataAddr(tagSYM *sym, unsigned opcode);
Tuple *__fastcall MakeIntConst(__int64 value, TupleType type);
Tuple *__fastcall MakeEa(void *args);
Tuple *__fastcall MakeUnary(unsigned opcode, TupleType type, Tuple *src, void *fn, Tuple *where);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *t);
int __fastcall LoTrulySmallMB(Tuple *t);

// @ 0x100463c0 open layout: the original sends the kind-1 and opcode-0x504 paths to a cold area; this build keeps both inline, so the blocks and the branch directions differ
Tuple *__fastcall LoMapAddr(Tuple *t)
{
    Tuple *result;
    switch (t->kind) {
    case 1: {
        unsigned opcode = 0x4fc;
        if (t->sym && *(unsigned char *)((char *)t->sym + 8) == 7)
            opcode = 0x4fd;
        TupleType type = t->type;
        result = MakeUnary(opcode, type, t->src, 0, t);
        return result;
    }
    case 2:
        return MakeDataAddr(t->sym, t->opcode);
    default:
        break;
    }
    if (t->opcode == 0x4fe && t->field_38 == 0 && t->field_2c == 0)
        return Copy(t->src, 0);
    if (t->opcode == 0x504) {
        __int64 value = t->field_38;
        return MakeIntConst(value, t->type);
    }
    Tuple *src = t->src;
    if (!src)
        return Copy(t->dst, 0);
    src = Copy(src, 0);
    if (!t->dst) {
        struct {
            int word0;
            Tuple *src;
            int word1;
            Tuple *dst;
        } args;
        args.word0 = g_103fa7b8;
        args.src = t->src;
        args.word1 = t->field_38;
        args.dst = src;
        result = MakeEa(&args);
        unsigned char shift = (unsigned char)(t->field_24 & 0xf);
        *(unsigned char *)((char *)result + 0x1c) ^= shift;
    } else {
        result = Copy(t->dst, 0);
    }
    return result;
}

// @ 0x10152db0 open 92% regalloc: with layout 0,1,2,17,18,19,3,4,5,6,8,9,10,11,14,16,12,13,15/7 only the save of edi differs: the original pushes it with ebx, ahead of the first early return, here it is delayed to the block that loads sym (shrinkwrap off saves all three at the entry, frame align pad too)
void __fastcall LoRemoveSDSU(Tuple *t)
{
    Tuple *s = t->src;
    if (!s)
        return;
    unsigned char kind = s->kind;
    int mask = (1 << kind) & 6;
    if (!mask) {
        s = s->next;
        if (!s)
            return;
    }
    tagSYM *sym = s->sym;
    if (!Read_field_18(sym))
        return;
    if (s->type.bits == g_103fa6fc)
        return;
    unsigned base = s->type.BaseType();
    if ((base == 6 || base == 7) && !LoTrulySmallMB(s))
        return;
    Tuple *def = (Tuple *)Read_field_18(sym);
    if (def->opcode == 0x50d || def->opcode == 0x524)
        return;
    if (kind == 1) {
        tagSYM *reg = (tagSYM *)s->field_28;
        if (reg && *(unsigned char *)&reg->field_8 != 1) {
            Tuple::FindDstSym(def, sym)->field_28 = 0;
            s->field_28 = 0;
        }
    }
    if (((tagSYM *)sym->field_c)->field_10)
        SymSetSyDef(sym, 0);
    else
        sym->field_18 = 0;
}
