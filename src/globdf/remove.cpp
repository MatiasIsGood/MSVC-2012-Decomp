// build: ltcg
// globdf.obj: removing assertion and artificial-assignment tuples.

class Tuple {
public:
    void *vtable;                 // 0
    Tuple *next;                  // 4
    int opcode;                   // 8
    unsigned char kind;            // 0xc
    unsigned char flags;           // 0xd
    unsigned char field_e;         // 0xe
    unsigned char condition;       // 0xf
    unsigned type;                 // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    void *block;                   // 0x1c
    int field_20;                  // 0x20
    unsigned char field_24;        // 0x24
    unsigned char field_25;        // 0x25
    unsigned char field_26;        // 0x26
    unsigned char field_27;        // 0x27

    static void __fastcall Remove(Tuple *t, int n);
    static void __fastcall Free(Tuple *t);
};

struct tagFUNC {
    char field_0[8];
    void *field_8;
};

struct GdfRemoveHead {
    void *field_0;                // 0
    void *field_4;                // 4
};

__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int n)
{
    Tuple *prev = t->prev;
    prev->next = t->next;
    Tuple *next = t->next;
    next->prev = prev;
    Tuple::Free(t);
}

// @ 0x1009c020 forced 0,1,3,4,2; shrinkwrap off
void GdfRemoveArtificialAssigns(tagFUNC *func)
{
    GdfRemoveHead *node = (GdfRemoveHead *)func->field_8;
    Tuple *end = *(Tuple **)((char *)node->field_4 + 0x20);
    Tuple *t = *(Tuple **)((char *)node->field_0 + 0x1c);
    t = t->next;
    for (;;) {
        if (t == end)
            break;
        Tuple *next = t->next;
        if (t->field_25 == 1)
            Tuple::Remove(t, 0);
        t = next;
    }
}

// @ 0x1009bfd0 open frame: the original aligns the stack to 8 with push ebp/mov ebp,esp/and esp,-8 and places the unlink block after the epilogue; ours has neither
void GdfRemoveAssertions(tagFUNC *func)
{
    GdfRemoveHead *node = (GdfRemoveHead *)func->field_8;
    Tuple *end = *(Tuple **)((char *)node->field_4 + 0x20);
    Tuple *t = *(Tuple **)((char *)node->field_0 + 0x1c);
    for (t = t->next; t != end; t = t->next) {
        if (t->field_25 == 2) {
            Tuple *prev = t->prev;
            prev->next = t->next;
            Tuple *next = t->next;
            next->prev = prev;
            Tuple::Free(t);
        }
    }
}
