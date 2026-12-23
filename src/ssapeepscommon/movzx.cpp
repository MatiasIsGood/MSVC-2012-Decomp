#include "peepdecls.h"
#include "accessors.h"

CHECKED_READ(type)
CHECKED_READ(reg)

// @ 0x1019af00 open 71% other: the opcode forms, 64-bit constant comparison and rewrite sequence are not reproduced
int __fastcall PpSsaMOVZX(Tuple *t, Tuple **out)
{
    if (tls_state.mode == 1)
        return 0;

    Tuple *dst = t->dst;
    if (dst->kind != 1 || !Read_reg(dst) || Read_reg(dst)->kind != 1)
        return 0;
    Tuple *src = t->src;
    if (src->kind != 1 || !Read_reg(src) || Read_reg(src)->kind != 1)
        return 0;

    Tuple *prev = 0;
    if (!IsOperandWithDef(src, &prev))
        return 0;

    Tuple *def = 0;
    if (!PpSsaFindDef(src, &def))
        return 0;

    unsigned opcode = t->opcode;
    __int64 offset = 0;
    if (opcode == 0x160) {
        offset = 0x162;
    } else if (opcode == 0x161) {
        offset = 0x8000;
    } else {
        return 0;
    }

    if (((unsigned short)Read_type(def) & 0xfff) < ((unsigned short)Read_type(t) & 0xfff))
        return 0;

    if (def->opcode == 0) {
        return 0;
    } else if (def->opcode == 0xa) {
        if (Read_reg(def) && Read_reg(def)->kind == 7) {
            __int64 addr = (__int64)((unsigned)Read_type(src) & 0xfff) * 8;
            TupleType ty; ty.type = (unsigned short)opcode;
            Tuple *sub = RegGetSubReg(0, (tagSYM *)((RegExtra *)Read_reg(def))->field_c, (int)addr, (int)(addr >> 32));
            def->reg = (SsaRegister *)sub;
            src->reg = (SsaRegister *)sub;
        }
    } else if (def->opcode == 0x28a) {
        Tuple *s = (Tuple *)def->src->reg;
        if (s && ((RegExtra *)s)->field_c) {
            Tuple *inner = (Tuple *)((RegExtra *)s)->field_c;
            if (inner->kind != 7)
                return 0;
            __int64 base = (__int64)((unsigned)Read_type(src) & 0xfff) * 8;
            if ((unsigned)inner->field_28 == (unsigned)base &&
                (unsigned)inner->field_2c == (unsigned)(base >> 32))
                return 0;
        }
    } else {
        return 0;
    }

    if (src->kind != 1 || !Read_reg(src) || !((RegExtra *)Read_reg(src))->field_c)
        return 0;
    Tuple *leaf = (Tuple *)((RegExtra *)Read_reg(src))->field_c;
    if (leaf->kind != 7)
        return 0;
    __int64 disp = (__int64)((unsigned)Read_type(src) & 0xfff) * 8;
    if ((unsigned)leaf->field_2c > 0 || (unsigned)leaf->field_28 >= (unsigned)disp)
        return 0;

    if (src->kind == 1 && Read_reg(src)) {
        Tuple *r = (Tuple *)Read_reg(src);
        if (r && Read_reg(r) && (((FlagByte *)Read_reg(r))->flags & 0x20))
            return 0;
    }

    t->opcode = MapOpcode(0x13b);
    TupleType ty; ty.type = (unsigned short)Read_type(t);
    ChangeLeafType(t, ty);
    t->src = (Tuple *)RegGetSubReg(0, (tagSYM *)t->src->reg, (int)offset, 0);
    *out = t;
    return 1;
}
