// Emits an immediate call instruction with optional relative fixup.
struct tagSYMBOL;

class Tuple {
public:
    char pad_00[0x24];
    tagSYMBOL *sym;        // 0x24
};

struct ThreadState {
    char field_0[0x115bc - 0x0];
    int field_115bc;
    int field_115c0;
    int field_115c4;
};
extern __declspec(thread) ThreadState tls_0;

void __fastcall code_fixrelative(unsigned long off, tagSYMBOL *sym);
void __fastcall value(__int64 val, int size);

static __forceinline void Fix(unsigned long offset, tagSYMBOL *sym)
{
    __assume(sym != 0);
    if (tls_0.field_115c4)
        code_fixrelative(offset, sym);
}
// @ 0x100c45f0 forced 0,1,2,4,5/3
void __fastcall immedcall(Tuple *t, int size, int disp)
{
    tagSYMBOL *sym = t->sym;
    Fix(tls_0.field_115bc - tls_0.field_115c0, sym);
    if (size == 6) {
        value(0, 2);
        value((__int64)disp, 4);
    } else {
        value((__int64)disp, size);
    }
}
