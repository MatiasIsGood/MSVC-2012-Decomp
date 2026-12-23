struct tagFUNC;
enum SSACLASS;
extern __declspec(thread) tagFUNC *tls_1145c;
extern __declspec(thread) int tls_114e4, tls_114a8, tls_114f8;
void SsaResetRenameStacks(SSACLASS);
void SsaLoptRename(tagFUNC *, int, SSACLASS);
void SsaRealloc(int, int);
void SsaGoptPushEntry(tagFUNC *, SSACLASS);
void SsaGoptOptimize(tagFUNC *, int, SSACLASS);

// The assertion keeps the two reads of the size apart (src/include/accessors.h).
static __forceinline int RenameStackSize(int *size)
{
    __assume(size != 0);
    return *size;
}

// @ 0x1005ff00 forced 0,2,1; conv ?SsaGoptOptimize@@YIXPAUtagFUNC@@HW4SSACLASS@@@Z dead=1; reg _func$1 ebx; reg _cls$1 esi; frame align pad; order 0 19 < 20
void SsaGoptRename(tagFUNC *func, int n, SSACLASS cls)
{
    tls_1145c = func;
    SsaResetRenameStacks(cls);
    SsaLoptRename(func, n, cls);
    tls_114e4 = 1;
    if (RenameStackSize(&tls_114f8) >= tls_114a8 / 2)
        SsaRealloc(RenameStackSize(&tls_114f8), 0);
    SsaResetRenameStacks(cls);
    SsaGoptPushEntry(func, cls);
    SsaGoptOptimize(func, 0, cls);
}
