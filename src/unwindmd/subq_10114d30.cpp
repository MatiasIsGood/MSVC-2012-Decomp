// @ 0x10114d30 open 90%
// UWExtendProlog: after the prolog tuples of a function, clear the unwind-info
// bits that the instructions following the prolog marker use.

class Tuple;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char field_e[0xe];
    int field_1c;                   // 0x1c
    char field_20[8];
    int field_28;                   // 0x28
    char field_2c[4];
    Tuple *src;                     // 0x30
    static Tuple *FindNextInstr(Tuple *t);
    static void MoveAfter(Tuple *where, Tuple *t);
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *head;
};

struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;
    char field_c[0xa0];
    int field_ac;                   // 0xac
};

struct tagSYM {
    char field_0[0x20];
    int field_20;                   // 0x20
};

struct UwInfo {
    char field_0[0x2c];
    int field_2c;                   // 0x2c
    char field_30[0x64 - 0x30];
};

extern __declspec(thread) char tls_0[];

void __fastcall UWExtendProlog(tagFUNC *func)
{
    Tuple *t;
    Tuple *last = 0;
    int ok = 0;
    int seen = 0;

    t = (*func->blocks)->head;
    ok = 1;
    for (; t; t = t->next) {
        if (t->flags & 1)
            ok = 0;
        if (t->opcode == 0x59f) {
            seen = 1;
            ok = 1;
            continue;
        }
        if (t->opcode == 0x595) {
            last = t;
            break;
        }
    }
    if (!ok)
        return;
    if (seen)
        return;
    if (func->field_ac == 0)
        return;
    for (;;) {
        Tuple *x = Tuple::FindNextInstr(last);
        tagSYM *src;
        UwInfo *info;
        int idx;
        int bit;
        int extra;

        if (x->opcode != 0x7e && x->opcode != 0x141)
            return;
        src = (tagSYM *)x->src;
        idx = src->field_20;
        info = *(UwInfo **)(tls_0 + 0x113f4);
        extra = idx > 0x10 ? 0x10 : 0;
        bit = info[idx].field_2c + extra;
        func->field_ac &= ~(1 << bit);
        Tuple::MoveAfter(x, last);
    }
}
