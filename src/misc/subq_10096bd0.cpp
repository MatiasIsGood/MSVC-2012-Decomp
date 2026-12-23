// build: ltcg /Ob1
// A goto whose line equals the line of its successor instruction gets the previous line (misc.obj).
struct tagSYM;
struct tagSYMLINK;

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    unsigned type;
    unsigned field_14;
    Tuple *prev;
    unsigned operandFlags;
    unsigned short line;
    unsigned short symbolTag;
    union { int field_24; tagSYM *sym; };
    union { int field_28; void *reg; };
    union { int field_2c; Tuple *parameters; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    static Tuple *FindNextInstr(Tuple *t);
    static unsigned long FindPrevLineOffset(Tuple *t);
};

struct tagSYMLINK {
    char field_0[4];
    Tuple *instr;
};
#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x37];
    tagSYMLINK *link;
};
#pragma pack(pop)
struct tagBLOCK {
    char field_0[0x20];
    Tuple *end;
};
struct tagFLOWGRAPH {
    char field_0[4];
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *fg;
};
struct GlobalState {
    char pad[0x394];
    unsigned flags_394;
};
extern __declspec(thread) char tls_0[];

// What one step of the label chain looks like: a next pointer at +4 and an instruction at +0x10.
struct tagChain {
    char field_0[4];
    tagChain *next;
    char field_8[8];
    Tuple *instr;
};

// A goto: 0x54d is not one, and 0x5bc..0x71c only with the listed exceptions.
static __forceinline int NotGotoOpcode(unsigned op)
{
    return op == 0x54d ||
        (op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af);
}

static __forceinline int IsGotoOpcode(unsigned op)
{
    return op != 0x54d &&
        (op < 0x5bc || op > 0x71c || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af);
}

// @ 0x10096bd0 open 80%
void __fastcall MscFixGotoLinenumber(tagFUNC *f)
{
    GlobalState *gs = *(GlobalState **)(tls_0 + 0x850);
    if (!(gs->flags_394 & 0x1000) && !(gs->flags_394 & 1))
        return;
    for (Tuple *t = ((tagBLOCK *)f->fg->last)->end; t; t = t->prev) {
        if (t->kind != 0x11 || t->field_3c != 0)
            continue;
        if (!IsGotoOpcode(t->opcode))
            continue;
        Tuple *nx = Tuple::FindNextInstr(t);
        if (!nx)
            continue;
        if (t->line != nx->line || t->line == 0)
            continue;
        if (nx->kind == 0x11 && (nx->field_3c != 0 || !IsGotoOpcode(nx->opcode)))
            continue;
        int skip = 0;
        if (t->next && t->next->kind == 0x1a) {
            Tuple *first = t->src->sym->link->instr;
            if (first) {
                unsigned short a = first->line;
                unsigned short b = t->next->next->line;
                if (a == b && a != 0 && b != 0) {
                    tagChain *p = (tagChain *)t->next->src;
                    if (p) {
                        for (;;) {
                            Tuple *q = p->instr;
                            if (q->kind != 0x11)
                                break;
                            if (q->line > b) {
                                if (q->line != 0 && b != 0)
                                    skip = 1;
                                break;
                            }
                            p = p->next;
                        }
                    }
                }
            }
        }
        if (!skip)
            t->line = (unsigned short)Tuple::FindPrevLineOffset(t);
    }
}
