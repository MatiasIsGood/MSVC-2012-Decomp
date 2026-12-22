// FgPretendToRemoveExitGoto (fgopt.obj).
class Tuple {
public:
    void *vtable;                 // 0
    Tuple *next;                  // 4
    int opcode;                   // 8
    unsigned char kind;           // 0xc
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int type;                     // 0x10
    int field_14;                 // 0x14
    Tuple *prev;                  // 0x18
    void *block;                  // 0x1c
    unsigned short line;          // 0x20
    unsigned short field_22;
    int field_24;                 // 0x24
    void *reg;                    // 0x28
    int field_2c;                 // 0x2c
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
    int field_38;                 // 0x38
    int field_3c;                 // 0x3c
    int field_40;
    int field_44;
    unsigned short field_48;
    unsigned short field_4a;
    int field_4c;
    int field_50;                 // 0x50

    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static void RemoveCaseList(Tuple *t);
};

struct tagSYM_FG { int field_0; int field_4; };
struct tagBLOCK_FG { int field_0; int field_4; int field_8; };
struct CaseListNode {
    int field_0;
    CaseListNode *next;
    int field_8;
    int field_c;
    Tuple *tuple;                 // 0x10
};

unsigned char __fastcall FgCanRemoveLabel(Tuple *t);

// @ 0x10049500 forced 0,1,2,5,24,25,6/3,4,7,8,9,10,11,12,13,14,15,16,17,18,20,21,19,22,23; frame align pad
// Every use reads kind and opcode from the tuple again; a local for either changes the registers.
int __fastcall FgPretendToRemoveExitGoto(Tuple *t)
{
    do {
        t = Tuple::FindPrevLabelOrInstr(t);
        if (!t)
            return 0;
    } while (t->kind == 0x14 && t->opcode == 0x58f && ((tagSYM_FG *)t->reg)->field_4 == 5);
    if (t->kind != 0x1a)
        return 0;

    CaseListNode *next;
    for (CaseListNode *p = (CaseListNode *)t->src; p; p = next) {
        Tuple *c = p->tuple;
        next = p->next;           // read before the body, as in the original
        if (c->kind != 0x11 || c->field_3c != 0 || c->opcode == 0x54d ||
            ((unsigned)c->opcode > 0x5bb && (unsigned)c->opcode < 0x71d && c->opcode != 0x627 &&
             c->opcode != 0x63f && c->opcode != 0x6ae && c->opcode != 0x6af)) {
            // The original tests for 0x13 a second time after 0x1d has matched.
            if (c->kind == 0x13 || c->kind == 0x1d) {
                if (c->kind == 0x13)
                    *(unsigned char *)&c->field_50 |= 2;
                else if (((tagBLOCK_FG *)c->block)->field_8 != 0x551)
                    Tuple::RemoveCaseList(c);
            }
        }
    }
    return FgCanRemoveLabel(t);
}
