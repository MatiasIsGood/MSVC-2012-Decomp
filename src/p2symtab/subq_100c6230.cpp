// The library entry for a managed-code helper method name ("Class::name(sig)"),
// defining the method in the module's metadata emitter the first time
// (p2symtab.obj).
// build: /GS

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[0x30];
    void *field_54;                 // 0x54
};
struct tagCORSIG {
    unsigned len;                   // 0x00
    unsigned char data[1];          // 0x04
};
struct tagCILMETASCOPE;
struct tagSYM;

extern int tls_index;               // the module's TLS slot index
extern "C" unsigned long __readfsdword(unsigned long offset);
#define THREAD_BASE ((char *)((void **)__readfsdword(0x2c))[tls_index])

extern unsigned long security_cookie;
extern void __fastcall security_check_cookie(unsigned long cookie);
extern const unsigned short g_10018870[];
extern const char g_1002a7bc[];
extern int IsCorModule;

char *IMetaMakePrettyName(const unsigned short *type, const unsigned short *method);
void IMetaGetSystemMethod(tagCILMETASCOPE *scope, const unsigned short *type, const unsigned short *name,
                          void *blob, int n, unsigned *token);
int WvmWriteSig(unsigned char *out, unsigned long size, tagSYM *sym);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);
extern "C" void *__cdecl _alloca(unsigned n);
tagSYMBOL *__fastcall libentry(const char *name, int type, unsigned long flags);
void *getmem(unsigned pool, unsigned size);
int _snprintf_s(char *buf, unsigned size, unsigned count, const char *fmt, ...);
__declspec(noreturn) void assert(const unsigned short *file, int line);

// @ 0x100c6230 open 84% regalloc: whole body present; the original keeps sig in edi and e in esi with a 0x424 frame (ours 0x41c), and the profiled block order differs
tagSYMBOL *__cdecl GetCorMethodSym(const unsigned short *name, const unsigned short *cls, char kind, char *a4,
                                  tagCORSIG *sig, int nargs, ...)
{
    char pretty[0x400 + 4];
    char *nm;
    tagSYMBOL *e;
    int *va = &nargs;

    nm = IMetaMakePrettyName(name, cls);
    if (a4 != 0) {
        if (_snprintf_s(pretty, 0x400, -1, "%s(%s)", nm, a4) < 1)
            assert(g_10018870, 0x1f6d);
        nm = pretty;
    }
    e = libentry(nm, 0, 0);
    if (!IsCorModule)
        return e;
    if ((e->flags & 0x200000) == 0) {
        unsigned char *blob = (unsigned char *)_alloca(0x400);
        int n, k;
        unsigned token;

        blob[0] = 0;
        switch (kind) {
        case 0: case 1: case 2:
            blob[0] = 0x20;
            break;
        case 4: case 5:
            blob[0] = 0x20;
        }
        blob[1] = (unsigned char)nargs;
        if ((unsigned)sig->len + 2 >= 0x400)
            assert(g_10018870, 0x1f94);
        memcpy(blob + 2, sig->data, sig->len);
        n = sig->len + 2;
        for (k = 0; k < nargs; k++)
            n += WvmWriteSig(blob + n, 0x3ff - n, (tagSYM *)va[1 + k]);
        IMetaGetSystemMethod((tagCILMETASCOPE *)(THREAD_BASE + 0x850 + 0x2f4), name, cls, blob, n, &token);
        e->flags |= 0x20000c;
        e->field_54 = getmem(4, 0x1d);
        *(unsigned char *)((char *)e->field_54 + 0x14) = kind;
        *(unsigned *)((char *)e->field_54 + 0x10) = token;
    }
    return e;
}



