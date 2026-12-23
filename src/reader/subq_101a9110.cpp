// build: ltcg
// @ 0x101a9110 open 86% regalloc: c2 keeps 0x511 in ecx and compares 0x527 as an immediate where the original keeps 0x527 in ecx and derives 0x511 in ebx; the MakeIntConst/MakeTmpMbUnary argument materialisation picks other registers; the profile moves the whole slow half to the cold area
// RdrAddVolatileAssignment: wraps a volatile source or destination leaf in a volatile
// assignment tuple.
#include "tuple.h"

#pragma warning(disable : 4483)

struct tagSYM {
    char field_0[0x18];
    Tuple *field_18;
};

unsigned long MapOpcode(unsigned long);

// The two multi-byte makers are Tuple members but are not declared in tuple.h yet.
extern "C" Tuple *__fastcall __identifier(
    "?MakeTmpMbUnary@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z")(
    unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
extern "C" Tuple *__fastcall __identifier(
    "?MakeMbUnary@Tuple@@SIPAV1@KVTupleType@@PAV1@11P6IX11@Z1@Z")(
    unsigned long, TupleType, Tuple *, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);

extern TupleType g_103ea4b4;

Tuple *__fastcall RdrAddVolatileAssignment(Tuple *instr, Tuple *leaf, int isSrc)
{
    unsigned op = instr->opcode;

    if (op == 0x527 || op == 0x511)
        return leaf;
    if (op == 0x525 || op == 0x510) {
        instr->opcode = (int)MapOpcode(0x511);
        return leaf;
    }
    unsigned cls = (leaf->type.bits >> 12) & 0x1f;
    if (isSrc) {
        Tuple *t;
        if (cls != 6 && cls != 7) {
            t = Tuple::MakeTmpUnary(0x511, leaf->type, leaf, Tuple::InsertBefore, instr);
        } else {
            Tuple *sz = Tuple::MakeIntConst(g_103ea4b4, (unsigned short)(leaf->type.bits & 0xfff));
            t = __identifier("?MakeTmpMbUnary@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z")(
                0x527, leaf->type, leaf, sz, Tuple::InsertBefore, instr);
        }
        return Tuple::ReplaceSrc(instr, leaf, t->dst);
    }
    Tuple *reg = Tuple::MakeTmpReg(leaf->type);
    if (cls == 6 || cls == 7) {
        Tuple *sz = Tuple::MakeIntConst(g_103ea4b4, (unsigned short)(leaf->type.bits & 0xfff));
        __identifier("?MakeMbUnary@Tuple@@SIPAV1@KVTupleType@@PAV1@11P6IX11@Z1@Z")(
            0x527, leaf->type, leaf, reg, sz, Tuple::InsertAfter, instr);
    } else {
        Tuple::MakeUnary(0x511, leaf->type, leaf, reg, Tuple::InsertAfter, instr);
    }
    ((tagSYM *)reg->field_24)->field_18 = instr;
    return Tuple::ReplaceDst(instr, leaf, reg);
}
