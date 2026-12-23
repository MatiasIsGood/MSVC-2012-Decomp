// @ 0x101abcc0 open 86%
// misc.obj: whether a tuple can lie in the loop between two statements.

struct tagSYM;
class Tuple;

class BottomUpInformation {
public:
    bool get_ipIsNoThrow();
};

struct SymExt {
    char field_0[0x50];
    BottomUpInformation info;       // 0x50
};

#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x20];
    unsigned field_20;              // 0x20
    char field_24[0x10];
    unsigned char field_34;         // 0x34
    char field_35[6];
    unsigned field_3b;              // 0x3b
    char field_3f[0x19];
    SymExt *field_58;               // 0x58
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    int type;                       // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    int field_1c;                   // 0x1c
    int field_20;                   // 0x20
    tagSYM *sym;                    // 0x24
    int field_28;                   // 0x28
    tagSYM *indirectSym;            // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static tagSYM *GetCallFeSym(Tuple *t);
};

char *__fastcall getmem(unsigned pool, unsigned size);

struct FuncFlags {
    char field_0[0xe4];
    unsigned flags;                 // 0xe4
};
struct TlsState {
    char field_0[0xdcc4];
    FuncFlags *currentFunc;         // 0xdcc4
};
extern __declspec(thread) TlsState tls_8;

struct SymListNode {
    SymListNode *next;              // 0x00
    tagSYM *sym;                    // 0x04
};

unsigned char __fastcall MscTupleCouldBeInLoop(Tuple *a, Tuple *b, Tuple *c)
{
    Tuple *t = a;
    do {
        if (t == b)
            return 0;
        if (t->kind == 0x1a) {
            int flag = (tls_8.currentFunc->flags >> 23) & 1;
            SymListNode *list = 0;
            t = c;
            while (t != a) {
                if (t == b)
                    return a == b;
                if (t->kind == 0x1a) {
                    SymListNode *node = (SymListNode *)getmem(8, 8);
                    node->sym = t->indirectSym;
                    node->next = list;
                    list = node;
                }
                if (t->kind == 0x11 && t->opcode != 0x54e) {
                    SymListNode *node = list;
                    if (!node)
                        return 1;
                    do {
                        if (t->src->sym == node->sym)
                            break;
                        node = node->next;
                    } while (node);
                    if (!node)
                        return 1;
                }
                if (flag) {
                    if (t->kind == 0xe) {
                        tagSYM *sym = Tuple::GetCallFeSym(t);
                        if (!sym)
                            return 1;
                        if (!(sym->field_20 & 0x800)) {
                            if (sym->field_34 != 4)
                                return 1;
                            if (!(sym->field_3b & 0x8000))
                                return 1;
                            if (!sym->field_58->info.get_ipIsNoThrow())
                                return 1;
                        }
                    }
                }
                t = t->prev;
            }
            return 1;
        }
        t = t->next;
    } while (t);
    return 0;
}


