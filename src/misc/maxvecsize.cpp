// Returns the maximum SIMD vector width in bytes based on target ISA flags.
struct TagModule {
    char pad_00[0x363];
    unsigned char hasSse; // 0x363
    unsigned char hasAvx; // 0x364
};

extern __declspec(thread) TagModule *tls_850;

extern __declspec(thread) char tls_8[];

// Reached through the address of the thread's state, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
static __forceinline decltype(tls_850) &State_850()
{
    char *state = tls_8;
    __assume(state != 0);
    return *(decltype(tls_850) *)(state + 0x848);
}

// @ 0x1004f480 forced counts entry=2322 fill L2=2316/6; speed off; reg _state$1#1 eax
int __fastcall MscGetMaximumVectorSize(int isFloat)
{
    if (isFloat)
        return State_850()->hasAvx ? 0x20 : 0x10;
    return State_850()->hasSse ? 0x10 : 0;
}
