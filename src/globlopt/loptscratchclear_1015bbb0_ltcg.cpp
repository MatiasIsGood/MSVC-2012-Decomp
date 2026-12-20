// build: ltcg
// globlopt.obj: LoptScratchClear with Tuple::Remove's body for the whole-program link (pass 10, rule A' for Remove).
class Tuple {
public:
    void *vtable;
    Tuple *next;              // 0x04
    int opcode;               // 0x08
    unsigned char kind;       // 0x0c
    char field_d[0xb];
    Tuple *prev;              // 0x18
    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall Free(Tuple *t);
};

// The standalone LTCG link places this part of the thread block at +0x10 (as cg/unlink.cpp's tls_40).
struct LoptScratchTls {
    char field_10[0xdde4 - 0x10];
    Tuple *calcList;          // 0xdde4: the calculation list
    char field_dde8[4];
    Tuple *scratchList;       // 0xddec
};
extern __declspec(thread) LoptScratchTls tls_10;

__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x1015bbb0 forced 0,1,3,4,2; frame align pad
void LoptScratchClear()
{
    for (Tuple *t = tls_10.scratchList; t; ) {
        Tuple *next = t->next;
        if (t->kind == 0x19) {
            // a block tuple is kept on the list
        } else {
            Tuple::Remove(t, 0);
        }
        t = next;
    }
}

// @ 0x10160ba0 forced 0,1,3,4,2; frame align pad
void LoptCalcClear()
{
    Tuple *t = tls_10.calcList;
    if (!t)
        return;
    while (t) {
        Tuple *next = t->next;
        if (t->kind != 0x19)
            Tuple::Remove(t, 0);
        t = next;
    }
}
