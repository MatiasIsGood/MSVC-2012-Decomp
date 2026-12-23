// @ 0x101a7d20 open 90%
// MscAvoidGlobalRefetchingSym from misc.obj: whether a global symbol should not be
// re-fetched. The original tests the module flag, then compares the symbol against the
// global symbol table singleton ten times (the accessors folded into one conversion call).
// partial: one accessor is spelled; which ten accessors the original used is unknown.
struct tagSYMBOL;
struct tagSYM {
    char field_0[4];
    tagSYMBOL *field_4;                       // 0x04
    unsigned char kind;                      // 0x08
    char field_9[3];
    void *field_c;                           // 0x0c
};
struct tagMOD {
    char field_0[0x398];
    unsigned flags;                          // 0x398
};
struct tagSYMBOL {
    char field_0[0x3f];
    unsigned char field_3f;                   // 0x3f
};
extern __declspec(thread) tagMOD *tls_850;

class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;
struct InitGlobalSymTab;

template<class T, rwlock *&Lock, class Init>
class SingletonPtr {
    T volatile value;
public:
    operator T();
};

inline tagSYMBOL *GlobalSymbolTable()
{
    return SingletonPtr<tagSYMBOL *, global_symtab_lock, InitGlobalSymTab>();
}

unsigned char __fastcall MscAvoidGlobalRefetchingSym(tagSYM *sym)
{
    if ((tls_850->flags & 0x4000) == 0)
        return 0;
    if (sym->kind != 7)
        return 0;
    tagSYMBOL *s = sym->field_4;
    if (s == 0)
        s = ((tagSYMBOL **)sym->field_c)[1];
    if (s == 0)
        return 1;
    if ((s->field_3f & 0xe) == 8)
        return 0;
    if (s == GlobalSymbolTable()
        || s == GlobalSymbolTable()
        || s == GlobalSymbolTable()
        || s == GlobalSymbolTable()
        || s == GlobalSymbolTable()
        || s == GlobalSymbolTable()
        || s == GlobalSymbolTable()
        || s == GlobalSymbolTable()
        || s == GlobalSymbolTable()
        || s == GlobalSymbolTable())
        return 0;
    return 1;
}
