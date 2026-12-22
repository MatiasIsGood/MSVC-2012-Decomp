// build: ltcg /EHs-c-
// The vector constructor iterator emitted for arrays of two element types.
char *__fastcall getmem(unsigned pool, unsigned size);

struct ArrayElementA {
    ArrayElementA();
    char pad[8];
    static __forceinline void *__cdecl operator new[](unsigned n) { return getmem(8, n); }
};

struct ArrayElementB {
    ArrayElementB();
    char pad[12];
    static __forceinline void *__cdecl operator new[](unsigned n) { return getmem(8, n); }
};

// @ 0x100ec960 exact
void *MakeArrays(unsigned n, int which)
{
    return which ? (void *)new ArrayElementA[n] : (void *)new ArrayElementB[n];
}
