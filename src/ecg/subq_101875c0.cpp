// ECGExamineFunc: walk a function's instruction list, count what the extended call graph
// records, and note whether a call/address pattern was seen.
struct tagSYMBOL;
struct tagFUNCDATA;
struct tagCALLGRAPHNODE;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    unsigned long opcode;       // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    char pad_0e[2];
    TupleType type;             // 0x10
    char pad_14[0x10];          // 0x14..0x23
    tagSYM *sym;                // 0x24
    char pad_28[8];             // 0x28..0x2f
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    union {
        struct {
            char pad_38[3];
            unsigned long field_3b;   // 0x3b
        };
        struct {
            char pad_38b[4];
            unsigned long field_3c;   // 0x3c
        };
    };

    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
    static int __fastcall HasBranchLabel(Tuple *t);
    static Tuple *__fastcall FindNextLabelOrInstr(Tuple *t);
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0xcf];
    int field_cf;               // 0xcf
    int field_d3;               // 0xd3
    char field_d7[0x25];        // 0xd7..0xfb
    unsigned field_fc_0 : 10;
    unsigned field_fc_10 : 1;    // 0xfc bit 10
    unsigned field_fc_11 : 21;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;         // 0x34
    char field_35[6];           // 0x35..0x3a
    union {
        unsigned long flags_3b; // 0x3b
        struct {
            unsigned field_3b_0 : 10;
            unsigned field_3b_10 : 1;   // 0x400
            unsigned field_3b_11 : 1;
            unsigned field_3b_12 : 3;
            unsigned field_3b_15 : 1;   // 0x8000
            unsigned field_3b_16 : 1;
            unsigned field_3b_17 : 1;   // 0x20000
            unsigned field_3b_18 : 3;
            unsigned field_3b_1b : 11;
        };
    };
    char field_3f[0x19];        // 0x3f..0x57
    tagCALLGRAPHNODE *node;     // 0x58
    unsigned field_5c;          // 0x5c
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x37];
    Tuple *field_37;            // 0x37
};
#pragma pack(pop)

struct InstrNode {
    int field_0;
    Tuple *tuple;               // 0x04
};
struct InstrList {
    char field_0[0x1c];
    InstrNode *first;           // 0x1c
    Tuple *last;                // 0x20
};
struct tagFUNCDATA {
    InstrList *field_0;         // 0x00
    InstrList *field_4;         // 0x04
};
struct tagFUNC {
    tagSYMBOL *symbol;          // 0x00
    char field_4[4];
    tagFUNCDATA *field_8;       // 0x08
};

int __fastcall MscNumFormalParameters(tagSYMBOL *);

// @ 0x101875c0 open 84% layout: the profile's block order (the call block inlined instead of out-of-line), then regalloc (count in esi, t in ebx where the original has the reverse) and a 4-byte frame pad (0x14 vs 0x18)
void __fastcall ECGExamineFunc(tagFUNC *func, tagCALLGRAPHNODE *node)
{
    node->field_d3 = MscNumFormalParameters(func->symbol) + 1;
    tagFUNCDATA *data = func->field_8;
    int count = 0;
    Tuple *last = data->field_4->last;
    int seen = 0;
    for (Tuple *t = data->field_0->first->tuple; t != last; t = t->next) {
        if (!(t->flags & 1))
            continue;
        unsigned char kind = t->kind;
        unsigned long op = t->opcode;
        if (kind != 0x14) {
            if (op == 0x547) {
                if (!Tuple::HasBranchLabel(t))
                    count++;
                else {
                    Tuple *lab = Tuple::FindNextLabelOrInstr(t);
                    while (lab && lab->kind == 0x14)
                        lab = Tuple::FindNextLabelOrInstr(lab);
                    if (!(lab && lab->kind == 0x1a && ((tagSYM *)t->src->sym)->field_37 == lab))
                        count++;
                }
            } else if (op == 0x514) {
            } else if (op == 0x528) {
                Tuple *lab = Tuple::FindNextLabelOrInstr(t);
                if (!lab || lab->kind != 0x11)
                    count++;
            } else if (op > 0x54c) {
                if (op > 0x54e && op != 0x58d)
                    count++;
            } else
                count++;
        }
        if (kind == 0xe) {
            tagSYMBOL *call = Tuple::GetCallFeSym(t);
            if (call && call->kind == 4 && call->field_3b_15 && (call->field_5c & 0x2000)) {
                int extra = call->node->field_cf - 1;
                if (extra < 0)
                    extra = 0;
                extra -= MscNumFormalParameters(call) + 1;
                count += extra;
                if (count < 0)
                    count = 0;
            }
        }
        if (seen == 0) {
            if (kind == 0x11 && (t->field_3c != 0 || op == 0x54d ||
                                 (op > 0x5bb && !(op >= 0x71d || op == 0x627 || op == 0x63f ||
                                                  op == 0x6ae || op == 0x6af))))
                seen = 1;
            if (kind == 0x14 || kind == 0x12 || kind == 0x13)
                seen = 1;
        }
    }
    node->field_cf = count;
    node->field_fc_10 = seen == 0;
}
