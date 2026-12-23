// build: ltcg /Oi
// p2symtab.obj: libentry, the library entry-point symbol for a name (open-addressed table
// of 0x80 buckets), guarded by the global symbol table lock.
struct tagMOD;
struct tagSYMBOL;
enum tagSSR_TYPE { Function = 4 };
enum tagMEMPOOL { SymbolPool = 4 };

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;        // 0x00
    char *name;             // 0x04
    tagMOD *module;         // 0x08
    char field_c[0x14];
    unsigned flags;         // 0x20
    char field_24[0x12];
    unsigned char field_36_0 : 5;
    unsigned char permanent : 1;   // 0x36 bit 5
    char field_37[4];
    unsigned long flags_3b; // 0x3b
    char field_3f[0x1d];
    unsigned char field_5c; // 0x5c
};
#pragma pack(pop)
struct tagMOD {
    char field_0[8];
    char *objName;          // 0x08
};

class rwlock {
public:
    void AcquireExclusive() throw();
    void Release() throw();
};
extern rwlock *global_symtab_lock;
extern tagSYMBOL *g_103ea220[0x80];
extern const unsigned short g_10018870[];

tagSYMBOL *newsym(tagSSR_TYPE kind, tagMEMPOOL pool);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *sym, unsigned long key);
char *pstrdup(const char *s, tagMEMPOOL pool);
tagSYMBOL *symadd(tagSYMBOL *sym, int a2);
int to_be_emitted(tagSYMBOL *sym, int deferred);
void MarkAsCompilerGenerated(tagSYMBOL *sym);
void CgMarkInstantiateAndPropagate(tagSYMBOL *sym, int propagate);
unsigned __fastcall ModHashName(const char *name);
void assert(const unsigned short *expr, int line);
unsigned short *__fastcall und_namew(tagSYMBOL *sym, int flags);
void __cdecl error(int code, ...);
tagSYMBOL *get_nonimport(tagSYMBOL *sym);
extern "C" int __cdecl strcmp(const char *, const char *);

// The original's whole-program link knows the second argument is unused, so the call
// leaves it out. A stand-in body in this file is what tells it that.
__declspec(noinline) tagSYMBOL *get_import_helper(tagSYMBOL *sym, int)
{
    return sym;
}

// @ 0x10118780 open 86% regalloc: the lock is spilled here but kept in ebx in the original, which also has an 8-aligned esp frame; the kind test stays shr/and/cmp there
tagSYMBOL *__fastcall libentry(const char *name, int a2, unsigned long a3)
{
    rwlock *lock = global_symtab_lock;
    lock->AcquireExclusive();
    unsigned h = ModHashName(name) & 0x7f;
    tagSYMBOL *s;
    unsigned i = h;
    for (;;) {
        s = g_103ea220[i];
        if (!s)
            break;
        if (strcmp(s->name, name) == 0) {
            if (s->flags_3b & 0x800)
                s = get_import_helper(s, 0);
            break;
        }
        i = (i + 1) & 0x7f;
        if (i == h)
            assert(g_10018870, 0x1784);
    }
    if (!s) {
        s = newsym(Function, SymbolPool);
        SSSetKey(s, newkey());
        s->name = pstrdup(name, SymbolPool);
        s->flags = a3;
        s->flags_3b = (s->flags_3b & 0xfffffe87) | 0x104087;
        if (a2 == 0)
            MarkAsCompilerGenerated(s);
        s = symadd(s, 0);
        unsigned kind = (s->flags_3b >> 5) & 0xf;
        if (kind != Function) {
            if ((s->field_5c & 0x20) == 0)
                CgMarkInstantiateAndPropagate(s, 1);
            if (a2 == 0 && (s->flags & 0x2000) == 0)
                error(0x10c, und_namew((s->flags_3b & 0x400) ? get_nonimport(s) : s, 0),
                      s->module->objName);
        }
        if (s->flags_3b & 0x400)
            g_103ea220[i] = get_nonimport(s);
        else
            g_103ea220[i] = s;
        to_be_emitted(s, s->permanent);
    }
    lock->Release();
    return s;
}
