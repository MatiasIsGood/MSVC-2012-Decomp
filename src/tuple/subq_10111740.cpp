// @ 0x10111740 open 67% regalloc: the free-list allocations and vtable/kind stores match but the frame is one slot instead of two (opcode and the condition byte are kept in registers), the Vex opcode remap cold path and the AppendSrcMemRefRegs walk are approximated, and the block order is profile-driven
#pragma warning(disable:4483)
#include <string.h>
#include <new>
#pragma intrinsic(memset)
enum tagMEMPOOL { MP_HEAP = 0 };
class Tuple;
struct tagMOD {
    char field_0[0x364];
    unsigned char vex;         // 0x364
    char field_365[0x4ec];
    unsigned short lineOffset; // 0xdcbc
};
class Tuple {
public:
    void *vtable;              // 0x00
    Tuple *next;               // 0x04
    unsigned opcode;           // 0x08
    unsigned char kind;        // 0x0c
    unsigned char flags;       // 0x0d
    unsigned char field_e;     // 0x0e
    unsigned char condition;   // 0x0f
    unsigned type;             // 0x10
    int field_14;              // 0x14
    Tuple *prev;               // 0x18
    void *block;               // 0x1c
    unsigned short line;       // 0x20
    unsigned short field_22;   // 0x22
    int field_24;              // 0x24
    int field_28;              // 0x28
    int field_2c;              // 0x2c
    Tuple *src;                // 0x30
    Tuple *dst;                // 0x34
    int field_38;              // 0x38
    int field_3c;              // 0x3c
    int field_40;              // 0x40
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *UseLeaf(Tuple *t);
    static void AppendSrcMemRefRegs(Tuple *t, Tuple *s);
};
class BranchTuple : public Tuple {
public:
    char field_10[0x2c];
    Tuple *setters;            // 0x3c
};
class BranchListTuple : public Tuple {
public:
    Tuple *branch;             // 0x30
    BranchListTuple *tail;     // 0x34
};
class CondSetterListTuple : public Tuple {
public:
    Tuple *setter;             // 0x30
};
class CodeAddrTuple : public Tuple {};
extern __declspec(thread) BranchTuple *tls_81c;
extern __declspec(thread) BranchListTuple *tls_76c;
extern __declspec(thread) CodeAddrTuple *tls_7ac;
extern __declspec(thread) CondSetterListTuple *tls_74c;
extern __declspec(thread) tagMOD *tls_850;
extern const unsigned long Vex_Opcodes[];
extern "C" char __identifier("??_7BranchTuple@@6B@")[];
extern "C" char __identifier("??_7BranchListTuple@@6B@")[];
extern "C" char __identifier("??_7CodeAddrTuple@@6B@")[];
extern "C" char __identifier("??_7CondSetterListTuple@@6B@")[];
char *getmem(unsigned, unsigned);

// Makes a branch tuple of the given opcode and condition, builds its source and
// destination leaves, a branch-list node when the first operand is a label and a
// condition-setter node, and finally runs the caller's insertion function.
Tuple *__fastcall Tuple::MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                                    void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra)
{
    unsigned long op = opcode;
    unsigned char cc = cond;
    BranchTuple *branch;
    if (tls_81c) {
        branch = tls_81c;
        tls_81c = (BranchTuple *)tls_81c->next;
        memset(branch, 0, 0x48);
    } else {
        branch = (BranchTuple *)getmem(0, 0x48);
    }
    branch->field_e |= 1;
    branch->kind = 0x11;
    branch->vtable = (void *)__identifier("??_7BranchTuple@@6B@");
    branch->flags |= 1;
    if (tls_850->vex) {
        if ((unsigned)(op - 1) <= 0x4f3)
            op = Vex_Opcodes[op];
    }
    branch->opcode = op;
    branch->condition ^= cc & 0x1f;
    if (a->kind == 0x1a) {
        BranchListTuple *node;
        if (tls_76c) {
            node = tls_76c;
            tls_76c = (BranchListTuple *)tls_76c->next;
            memset(node, 0, 0x1c);
        } else {
            node = (BranchListTuple *)getmem(0, 0x1c);
        }
        node->field_e |= 1;
        node->kind = 0x1c;
        node->vtable = (void *)__identifier("??_7BranchListTuple@@6B@");
        node->branch = branch;
        if (!a->src)
            a->src = (Tuple *)node;
        a->src->field_14 = (int)node;
        ++*(int *)((char *)*(void **)((char *)a + 0x2c) + 0x3f);
    }
    CodeAddrTuple *code;
    if (tls_7ac) {
        code = tls_7ac;
        tls_7ac = (CodeAddrTuple *)tls_7ac->next;
        memset(code, 0, 0x2c);
    } else {
        code = (CodeAddrTuple *)getmem(0, 0x2c);
    }
    code->field_e |= 1;
    code->kind = 4;
    code->vtable = (void *)__identifier("??_7CodeAddrTuple@@6B@");
    code->opcode = 0x506;
    code->field_24 = a->field_24;
    branch->src = UseLeaf((Tuple *)code);
    if (b) {
        Tuple *leaf = UseLeaf(b);
        branch->src->next = leaf;
    }
    CondSetterListTuple *setter;
    if (tls_74c) {
        setter = tls_74c;
        tls_74c = (CondSetterListTuple *)tls_74c->next;
        memset(setter, 0, 0x14);
    } else {
        setter = (CondSetterListTuple *)getmem(0, 0x14);
    }
    setter->field_e |= 1;
    setter->kind = 0x1e;
    setter->vtable = (void *)__identifier("??_7CondSetterListTuple@@6B@");
    setter->setter = c;
    setter->next = (Tuple *)branch->setters;
    branch->setters = (Tuple *)setter;
    if (opcode < 0x548) {
        for (Tuple *s = branch->src; s; s = s->next) {
            if ((1 << s->kind) & 0x60) {
                if (!(s->block && *(unsigned *)&s->block == 0x8000))
                    AppendSrcMemRefRegs(branch, s);
            }
        }
        if (opcode != 0x54f && opcode != 0x6ae)
            branch->flags |= 8;
    } else if (opcode <= 0x54f) {
        branch->flags |= 8;
    } else if (opcode == 0x6ae) {
        branch->flags |= 8;
    }
    if (fn)
        fn(branch, extra);
    branch->line = tls_850->lineOffset;
    return branch;
}


