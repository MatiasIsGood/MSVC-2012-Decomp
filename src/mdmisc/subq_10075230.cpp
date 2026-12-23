// @ 0x10075230 open 64% partial: opcode decision tree transcribed; the two jump tables are original data
// tables (g_1007551c/g_1007559c) are data in the original and were not recovered
#include "tuple.h"

struct tagSYM;
struct OpcodeInfo {
    unsigned long flags;
    unsigned long field_4;
};
extern const OpcodeInfo Opcode_dope[];
extern __declspec(thread) char *tls_113f4;
int __fastcall LoMdCanReplaceRegWithReg(Tuple *, Tuple *, tagSYM *);

// The shared tail: a source or destination that is already a register operand is
// replaceable when its opcode is 0x504, otherwise the general check decides.
static __forceinline int MdmCanReplaceTail(Tuple *a, Tuple *b, tagSYM *sym)
{
    Tuple *leaf = a->dst;
    if (leaf->kind == 6)
        return leaf->opcode == 0x504;
    leaf = a->src;
    if (leaf->kind == 6)
        return leaf->opcode == 0x504;
    return LoMdCanReplaceRegWithReg(a, b, sym);
}

// tables (g_1007551c/g_1007559c) are data in the original and were not recovered
int __fastcall MdmCanReplaceOperandWithReg(Tuple *a, Tuple *b, tagSYM *sym)
{
    unsigned long opc = a->opcode;
    unsigned char kind = a->kind;

    if (opc >= 0x529 && (opc <= 0x52a || opc == 0x577))
        return MdmCanReplaceTail(a, b, sym);
    if (kind == 0xe)
        return MdmCanReplaceTail(a, b, sym);
    if (kind == 0xc && (Opcode_dope[opc].flags & 0x40))
        return MdmCanReplaceTail(a, b, sym);

    if (opc > 0x16d) {
        if (opc <= 0x225)
            return 0;
        if (opc > 0x2b3) {
            if (opc >= 0x2af)
                return 1;
            if (opc <= 0x29c)
                return 0;
            if (opc == 0x29e)
                return 0;
            if (opc != 0x2a4)
                return 0;
            return MdmCanReplaceTail(a, b, sym);
        }
        if (opc >= 0x2af)
            return 1;
        if (opc <= 0x29c)
            return 0;
        if (opc == 0x29e)
            return 0;
        if (opc != 0x2a4)
            return 0;
        return MdmCanReplaceTail(a, b, sym);
    }
    if (opc == 0x16d)
        return MdmCanReplaceTail(a, b, sym);
    if (opc <= 0xf4) {
        if (opc >= 0xf3)
            return 1;
        if (opc > 0x4f) {
            if (opc >= 0x19)
                return 1;
            if (opc < 2)
                return 0;
            if (opc <= 3)
                return 0;
            if (opc == 0xa)
                return 0;
            if (opc <= 0x15)
                return 0;
            if (opc <= 0x17)
                return 1;
            return 0;
        }
        if (opc == 0x4f)
            return 1;
        if (opc <= 0x1b) {
            if (opc == 0x19 || opc == 0x17 || opc == 0x10)
                return 1;
            return 0;
        }
        if (opc < 0x1d)
            return 0;
        if (opc <= 0x1f)
            return 1;
        if (opc == 0x32)
            return 1;
        if (opc <= 0x76) {
            if (opc == 0x56 || opc == 0x59)
                return 1;
            if (opc > 0x6f && opc <= 0x71)
                return 1;
            return 0;
        }
        if (opc == 0x7e)
            return 1;
        if (opc <= 0x7f)
            return 0;
        if (opc <= 0x81)
            return 1;
        return 0;
    }
    if (opc >= 0x243) {
        if (opc <= 0x244)
            return 1;
        if (opc == 0x24c)
            return 1;
        if (opc - 0x288 <= 3)
            return ((Tuple *)a->field_28)->kind != (int)(tls_113f4 + 0xc8);
    }
    if (opc >= 0x223)
        return 1;
    if (opc > 0x20f)
        return 0;
    if (opc >= 0x208)
        return 1;
    if (opc > 0x200)
        return 0;
    if (opc == 0x200)
        return 0;
    if (opc < 0x170)
        return 0;
    if (opc <= 0x171)
        return 1;
    if (opc <= 0x1d3)
        return 0;
    if (opc <= 0x1d5)
        return 1;
    if (opc == 0x1fe)
        return 1;
    if (opc == 0x203)
        return 0;
    if (opc <= 0x207)
        return 1;
    if (opc <= 0x2c3)
        return 0;
    if (opc <= 0x2cc)
        return 1;
    if (opc <= 0x46e)
        return 0;
    if (opc <= 0x470)
        return 1;
    if (opc == 0x4e1)
        return 1;
    if (opc - 0x4e9 <= 5)
        return 1;
    if (opc >= 0x472) {
        if (opc <= 0x473)
            return 1;
    }
    if (opc == 0x2b5)
        return 0;
    return 0;
}
