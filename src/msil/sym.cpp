// MSIL symbol lookup: the address of an argument.
struct tagSYMBOL {
    char field_0[4];
    const char *name;
    char field_8[0x5a];
    short argumentCount;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0xd4];
    tagSYMBOL **arguments;
};
struct SourceFile {
    char field_0[4];
    const char *name;
};
extern __declspec(thread) SourceFile *tls_850;
extern __declspec(thread) tagFUNC *tls_dcd0;
extern __declspec(thread) int tls_129b0;

class Tuple {
public:
    static Tuple *MakeUserAddr(tagSYMBOL *);
};
__declspec(noreturn) void __cdecl fatal_sz(int, ...);

// @ 0x101fd980 forced 0,2,3,4,1,5; reg _index$1 edi; reg _func$1 ecx; reg t188 esi
Tuple *MSILGetArgSym(unsigned index)
{
    if (tls_129b0)
        return 0;
    tagFUNC *func = tls_dcd0;
    if ((unsigned)func->symbol->argumentCount <= index)
        fatal_sz(0x160, func->symbol->name, tls_850->name);
    return Tuple::MakeUserAddr(func->arguments[index]);
}
