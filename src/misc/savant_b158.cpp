// misc.obj: MscCxxGenChkHelper and MscFixGotoLinenumber; getflags.obj: substr.

struct tagFUNC;
struct tagSYMBOL;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                               // 0x00
    Tuple *next;                                // 0x04
    unsigned long opcode;                       // 0x08
    unsigned char kind;                         // 0x0c
    unsigned char flags;                        // 0x0d
    unsigned char field_e;                      // 0x0e
    unsigned char condition;                    // 0x0f
    TupleType type;                             // 0x10
    int field_14;                               // 0x14
    Tuple *prev;                                // 0x18
    void *field_1c;                             // 0x1c
    unsigned short line;                        // 0x20
    unsigned short field_22;                    // 0x22
    tagSYM *sym;                                // 0x24
    int field_28;                               // 0x28
    int field_2c;                               // 0x2c
    Tuple *src;                                 // 0x30
    Tuple *dst;                                 // 0x34
    int field_38;                               // 0x38
    int field_3c;                               // 0x3c

    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpCompare(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                 void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *fn)(Tuple *, Tuple *), Tuple *c);
    static Tuple *FindNextInstr(Tuple *t);
    static unsigned long FindPrevLineOffset(Tuple *t);
};

// A reference to a label: one per branch that targets it, listed from the label tuple's src (+0x30).
struct BranchRef {
    void *field_0;
    BranchRef *next;                            // 0x04
    char pad_8[8];
    Tuple *branch;                              // 0x10
    int field_14;
    unsigned mark;                              // 0x18
};

// The symbol of a branch's target operand (src +0x24).
#pragma pack(push, 1)
struct BranchTargetSym {
    char pad_0[0x37];
    Tuple *label;                               // 0x37
};
#pragma pack(pop)

struct tagARC;
struct tagBLOCK {
    tagBLOCK *next;                             // 0x00
    tagBLOCK *prev;                             // 0x04
    tagARC *incoming;                           // 0x08
    tagARC *outgoing;                           // 0x0c
    char field_10[12];                          // 0x10
    Tuple *marker;                              // 0x1c
    Tuple *last;                                // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                            // 0x00
    tagBLOCK *last;                             // 0x04
};

// The thread-local compiler state, at offset 0 of the thread block.
struct tagMOD {
    char field_0[0x394];
    union {
        unsigned flags;                         // 0x394
        unsigned char flagByte;                 // its low byte, read on its own
    };
};
struct ThreadState {
    char field_0[0x850];
    tagMOD *mod;                                // 0x850
};
extern __declspec(thread) ThreadState tls_0;

struct tagFUNC {
    tagSYMBOL *symbol;                          // 0x00
    int field_4;                                // 0x04
    tagFLOWGRAPH *graph;                        // 0x08
};

// Tuple kinds and the branch opcodes (as fgopt's tail merging reads them).
enum {
    KIND_RETURN = 0x0f,
    KIND_BRANCH = 0x11,
    KIND_SWITCH = 0x13,
    KIND_BLOCK = 0x19,
    KIND_LABEL = 0x1a,
};
enum { OPCBRANCH = 0x54d };

#define IS_CBRANCH_OP(op)                                                                       \
    ((op) == OPCBRANCH || ((op) > 0x5bb && (op) < 0x71d && (op) != 0x627 && (op) != 0x63f &&   \
                           (op) != 0x6ae && (op) != 0x6af))
#define IS_CBRANCH(t) ((t)->field_3c || IS_CBRANCH_OP((unsigned long)(t)->opcode))
#define IS_GOTO(t) ((t)->kind == KIND_BRANCH && !IS_CBRANCH(t))

tagSYMBOL *funcnewlabel(tagFUNC *);

// @ 0x10096bd0 open 90% schedule: the thread-state load starts with tls_index where the original starts with fs:[0x2c], and 0x5bb is kept in ebx instead of staying an immediate; the profile's cold blocks are inline
void __fastcall MscFixGotoLinenumber(tagFUNC *func)
{
    if (!(tls_0.mod->flags & 0x1000) && !(tls_0.mod->flagByte & 1))
        return;
    for (Tuple *t = func->graph->last->last; t; t = t->prev) {
        if (!IS_GOTO(t))
            continue;
        Tuple *nextInstr = Tuple::FindNextInstr(t);
        if (!nextInstr || nextInstr->line != t->line || !t->line)
            continue;
        if (IS_GOTO(nextInstr))
            continue;
        Tuple *label = t->next;
        if (label && label->kind == KIND_LABEL) {
            Tuple *after = ((BranchTargetSym *)t->src->sym)->label->next;
            if (after) {
                unsigned short targetLine = after->line;
                unsigned short labelLine = label->next->line;
                if (targetLine == labelLine && targetLine && labelLine) {
                    BranchRef *ref;
                    for (ref = (BranchRef *)label->src; ref; ref = ref->next) {
                        Tuple *branch = ref->branch;
                        if (branch->kind == KIND_BRANCH) {
                            unsigned short line = branch->line;
                            if (line > labelLine && line && labelLine)
                                break;
                        }
                    }
                    if (ref)
                        continue;
                }
            }
        }
        t->line = (unsigned short)Tuple::FindPrevLineOffset(t);
    }
}

// ---- getflags.obj ----

typedef unsigned short WChar;

struct cmdtab {
    WChar *name;                    // 0x00
    int *value;                     // 0x04: what the option writes, read as the type's own table
    unsigned char code;             // 0x08
    unsigned char flags;            // 0x09
    char field_a[2];                // 0x0a
};

// The 12-byte entries the letter options of one command table point at.
struct CmdLetter {
    int letter;                     // 0x00: a character, 0 ends the table
    int kind;                       // 0x04
    int *target;                    // 0x08
};

// The 16-byte entries of a string option's table.
struct CmdString {
    WChar *name;                    // 0x00
    int kind;                       // 0x04
    int *target;                    // 0x08
    int value;                      // 0x0c
};

extern WChar *g_103f9894;
extern const WChar g_1003a688[];

int __fastcall getnumber(const WChar *text);
int __fastcall tailsubstr(const WChar *a, const WChar *b, int);
WChar *__fastcall p2wcsdup(const WChar *s);
void __fastcall assert(const WChar *file, int line);
__declspec(noreturn) void __cdecl fatal(int, ...);

// @ 0x100f97e0 open 89% regalloc: the 0x23 letter scan keeps the wide character on the stack where the original keeps it in ax, and the switch dispatch orders the cases differently; the profile moves several case bodies to the cold piece
void __fastcall substr(const cmdtab *cmd, const WChar *str, int len)
{
    switch (cmd->flags) {
    case 1:
        *cmd->value = 1;
        return;
    case 5:
        *cmd->value = 0;
        return;
    case 8: {
        CmdString *e = (CmdString *)cmd->value;
        while (e->name) {
            if (tailsubstr(e->name, str, (int)cmd)) {
                if (e->kind != 8)
                    assert(g_1003a688, 0x109);
                *e->target = e->value;
                return;
            }
            ++e;
        }
        fatal(0x30, *str, g_103f9894);
    }
    case 0x22:
        *cmd->value = (int)str;
        return;
    case 0x23: {
        WChar c = *str;
        while (c) {
            CmdLetter *p = (CmdLetter *)cmd->value;
            while (p->letter && (char)p->letter != c)
                ++p;
            if (!p->letter)
                fatal(0x30, c, g_103f9894);
            switch (p->kind) {
            case 1:
                *p->target = 1;
                break;
            case 5:
                *p->target = 0;
                break;
            case 0x24:
                *p->target = getnumber(str);
                while (*str >= '0' && *str <= '9')
                    ++str;
                --str;
                break;
            default:
                assert(g_1003a688, 0xf8);
                break;
            }
            c = *++str;
        }
        return;
    }
    case 0x24:
        *cmd->value = getnumber(str);
        return;
    case 0x26: {
        int count = *cmd->value;
        if (count >= 0xc8)
            fatal(0x5e, cmd->name, str);
        cmd->value[count + 1] = (int)str;
        ++*cmd->value;
        return;
    }
    case 0x27:
        if (*cmd->value) {
            WChar *dup = p2wcsdup(cmd->name);
            WChar *q = dup + 1;
            while (*q)
                ++q;
            q[-1] = 0;
            fatal(0x5d, dup, *cmd->value, str);
        }
        *cmd->value = (int)str;
        return;
    default:
        assert(g_1003a688, 0x111);
        return;
    }
}
