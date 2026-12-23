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
tagSYM *__fastcall FindDstSym(tagSYM *sym, Tuple *t);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *t);
unsigned char __fastcall LoTrulySmallMB(Tuple *t);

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

// @ 0x10152db0 open 82% layout: the two base-type-6/7 cases sit in the original's cold area and share their tail; this build leaves them inline and emits a different order of the symbol tests
void __fastcall LoRemoveSDSU(Tuple *t)
{
    Tuple *s = t->src;
    if (!s)
        return;
    unsigned kind = 1u << s->kind;
    if ((kind & 6) != 0) {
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
    if (base == 6 || base == 7) {
        if (!LoTrulySmallMB(s))
            return;
    }
    Tuple *def = (Tuple *)Read_field_18(sym);
    if (def->opcode == 0x50d || def->opcode == 0x524)
        return;
    tagSYM *other = (tagSYM *)s->field_28;
    if (!other) {
        tagSYM *owner = (tagSYM *)sym->field_c;
        if (owner && owner->field_10)
            SymSetSyDef(sym, 0);
        else
            sym->field_18 = 0;
    } else if (other->field_8 != 1) {
        tagSYM *found = FindDstSym(sym, 0);
        found->field_28 = 0;
        s->field_28 = 0;
    }
}
