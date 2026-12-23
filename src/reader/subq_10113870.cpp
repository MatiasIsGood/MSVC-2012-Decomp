// RdrQOpArmShouldBeNull: whether a ?: arm is an empty / unreachable statement (reader.obj).
#include "tuple.h"

struct tagLISTHOLDER;
struct tagTUPSTACK {
    tagTUPSTACK *next;                              // 0x00
    tagLISTHOLDER *held;                            // 0x04
    Tuple *top;                                     // 0x08
    int field_c;
    int field_10;
    tagTUPSTACK *prelist;                           // 0x14
    tagTUPSTACK *postlist;                          // 0x18
};

#pragma pack(push, 1)
struct BottomUpInformation {
    bool __thiscall get_ipIsNoReturn();
};
struct CallGraphNodeData {
    unsigned char pad[0x50];
    BottomUpInformation bui;
};
struct tagSYMBOL {
    unsigned char pad[0x20];
    unsigned char field_20;
    unsigned char pad2[0x34 - 0x21];
    unsigned char field_34;
    unsigned char pad3[0x3b - 0x35];
    int field_3b;
    unsigned char field_3f;
    unsigned char pad4[0x58 - 0x40];
    CallGraphNodeData *field_58;
};
#pragma pack(pop)

void Free(Tuple *);
extern TupleType *g_103ea4b8;

// @ 0x10113870 open 79% regalloc: s lands in ebx (original edi) so fromPre spills to a stack slot; block order profile-shuffled
int __fastcall RdrQOpArmShouldBeNull(tagTUPSTACK *s)
{
    Tuple *t = s->top;
    Tuple *call;
    int fromPre;

    if ((t->flags & TUPLE_IS_INSTR)
        && (TupleType::EquivType(t->type, *g_103ea4b8) || t->opcode == 0x58d))
        return 1;
    if (t->kind == 7 && (t->field_28 | t->field_2c) == 0) {
        call = t->prev;
        if (call == 0 || call->kind != 0xe) {
            if (s->prelist == 0)
                return 0;
            call = s->prelist->next->top;
            if (call == 0 || call->kind != 0xe)
                return 0;
            fromPre = 1;
        } else
            fromPre = 0;
        Tuple *src = call->src;
        tagSYMBOL *sym = (tagSYMBOL *)src->field_24;
        if (src->kind == 4
            && (sym->field_20 & 0x80
                || (sym->field_34 == 4 && ((sym->field_3b >> 15) & 1)
                    && sym->field_58->bui.get_ipIsNoReturn())
                || (call->field_40 & 0x80))) {
            if (fromPre)
                call = t->prev;
            Free(t);
            s->top = call;
            call->next = 0;
            return 1;
        }
    }
    return 0;
}
