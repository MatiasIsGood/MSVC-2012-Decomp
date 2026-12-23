// Emits a COFF WVM offset fixup for a symbol.
struct tagSYMBOL {
    char pad_00[0x34];
    unsigned char cls;     // 0x34
};

struct Tls850 {
    char pad_00[0x398];
    unsigned char flag0 : 1; // 0x398
};

extern __declspec(thread) Tls850 *tls_850;

void __fastcall coff_fixup(unsigned long off, tagSYMBOL *sym, unsigned short type);

extern __declspec(thread) char tls_8[];

// Reached through the address of the thread's state, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
static __forceinline decltype(tls_850) &State_850()
{
    char *state = tls_8;
    __assume(state != 0);
    return *(decltype(tls_850) *)(state + 0x848);
}
static __forceinline bool Flag0() { return State_850()->flag0; }

// @ 0x100c4ad0 forced 0,1,2,4,3; frame align pad
void __fastcall coff_fixWvmoffset(unsigned long, tagSYMBOL *sym, tagSYMBOL *, tagSYMBOL *, int flag)
{
    int type;
    if (!flag && sym->cls == 4)
        type = Flag0() ? 13 : 1;
    else
        type = 1;
    coff_fixup(0, sym, type);
}
