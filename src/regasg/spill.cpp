// Spilling a value from a register into memory.
#include "regasg.h"

unsigned long __fastcall LoMoveOpcode(TupleType type);
tagSYM *__fastcall RegGetSubReg(tagSYM *sym, int size, int offset);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);

static __forceinline int IsSkipKind(Tuple *t)
{
    int m = (1 << t->kind) & 0xa0000;
    if (!m)
        return 0;
    return m;
}

// @ 0x101e3e40 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,17,18,19,13,14,15,16,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35; frame align pad; reg _reg$1#1 ebx; reg t627#1 ebx; reg t629#1 ecx; reg _phys$1#1 ecx; reg _phys$1#2 ecx; reg t614 eax
void __fastcall RegSpill(unsigned long reg, Tuple *t, Tuple *block)
{
    tagSYM *phys = (tagSYM *)&tls_0.temp[reg];
    Tuple *def = 0;
    for (Tuple *p = t->prev; p; p = p->prev) {
        if (p->kind == KIND_BLOCK)
            break;
        if (p->flags & TUPLE_IS_INSTR) {
            def = Tuple::FindDstRegInterf(p, phys);
            if (def)
                break;
        }
    }

    Tuple *use;
    TupleType type;
    Tuple *tmp;
    do {
        if (def && def->sym->field_8 == 3 && def->sym->field_18) {
            if (block->kind != KIND_BLOCK)
                use = Tuple::FindSrcSym(block, def->sym);
            else
                use = 0;
            if (use) {
                type = use->type;
                if (((unsigned short)def->type.bits & 0xfff) > (unsigned short)(type.bits & 0xfff))
                    type = def->type;
                else
                    def = use;
                tmp = Tuple::MakeTmpVar(type);
                break;
            }
            def = 0;
        }
        type = *(TupleType *)phys;
        tmp = Tuple::MakeTmpVar(type);
        def = use = Tuple::MakeReg(0x4fb, type, def ? def->sym : tmp->sym, phys);
    } while (0);

    Tuple *spill = Tuple::MakeUnary(LoMoveOpcode(type), type, tmp, def, Tuple::InsertBefore, t);
    if (use->reg->field_8 != 1) {
        Tuple *src = spill->src;
        src->reg = RegGetSubReg((tagSYM *)&tls_0.temp[reg], ((unsigned short)src->type.bits & 0xfff) * 8, 0);
    }

    Tuple *reload;
    if (use->sym->field_8 == 3 && use->sym->field_18) {
        reload = Tuple::MakeTmpUnary(LoMoveOpcode(type), type, tmp, Tuple::InsertBefore, block);
        reload->dst->reg = tls_0.regmap[reg];
        if (use->sym != def->sym) {
            unsigned short size = (unsigned short)use->type.bits & 0xfff;
            use->sym = SymMakeEquiv(reload->dst->sym, use->type, size,
                                    use->sym->field_28 - def->sym->field_28);
        } else {
            use->sym = reload->dst->sym;
        }
    } else {
        if (block->kind == KIND_BLOCK) {
            while (!(block->flags & TUPLE_IS_INSTR) || IsSkipKind(block))
                block = block->prev;
        } else {
            block = block->prev;
        }
        reload = Tuple::MakeUnary(LoMoveOpcode(type), type, use, tmp, Tuple::InsertAfter, block);
    }
    reload->line = block->line;
}
