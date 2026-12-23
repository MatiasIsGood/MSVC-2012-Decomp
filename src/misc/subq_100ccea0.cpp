// build: ltcg
// Fixes up a tuple whose memory operand's alignment and size disagree with its symbol.
#include "tuple.h"

#pragma pack(push, 1)
struct tagSYM {
    char pad_00[0x18];
    Tuple *field_18;             // 0x18
    char pad_1c[0x08];
    Tuple *field_24;             // 0x24
    char pad_28[0x08];
    unsigned char field_30;      // 0x30
};
#pragma pack(pop)

struct OpcodeInfo {
    unsigned dope;               // 0x00
    unsigned field_4;            // 0x04
};
extern OpcodeInfo Opcode_dope[];
extern signed char Opcode_oprnum[];

int __fastcall MscCheckSymAlignmentConstraint(unsigned, tagSYM *, unsigned char);
int __fastcall MscCheckSymSizeConstraint(Tuple *, Tuple *);
Tuple *__fastcall MakeTmpReg(TupleType);
unsigned __fastcall LoUnalignedMoveOpcode(TupleType, TupleType);
void __fastcall InsertAfter(Tuple *, Tuple *);
void __fastcall InsertBefore(Tuple *, Tuple *);

// @ 0x100ccea0 open 86% regalloc: hot loop keeps cur/nxt/op on the stack; the original keeps them in edi/ebx/edx because its check blocks were profiled cold
Tuple *__fastcall MscFixUpAlignmentAndSizeMismatch(Tuple *t)
{
    int i = 0;
    Tuple *cur = t->dst;
    Tuple *nxt = t->src;
    unsigned op = t->opcode;
    if (op && op < 0x4f5) {
        if (!(Opcode_dope[op].dope & 0x800)) {
            cur = t->src;
            nxt = cur ? cur->next : 0;
        }
        for (; i < Opcode_oprnum[op]; i++) {
            if (cur->kind == 2) {
                tagSYM *sym = cur->sym;
                if (!MscCheckSymAlignmentConstraint(op, sym, sym->field_30)
                    || !MscCheckSymSizeConstraint(t, cur)) {
                    Tuple *tmp = Tuple::MakeTmpReg(cur->type);
                    if (t->dst == cur) {
                        Tuple *u = Tuple::MakeUnary(LoUnalignedMoveOpcode(t->type, t->type), t->type,
                                                     tmp, 0, InsertAfter, t);
                        Tuple::ReplaceDst(t, cur, u);
                        u->sym->field_18 = t;
                    } else {
                        Tuple *u = Tuple::MakeUnary(LoUnalignedMoveOpcode(t->type, t->type), t->type,
                                                     tmp, 0, InsertBefore, t);
                        Tuple::ReplaceSrc(t, cur, u);
                        u->sym->field_18 = u;
                        return u;
                    }
                }
            }
            cur = nxt;
            if (!nxt)
                break;
            nxt = nxt->next;
        }
    }
    return t;
}
