struct tagFUNC;
enum SSACLASS;
extern __declspec(thread) tagFUNC *tls_1145c;
extern __declspec(thread) int tls_114e4, tls_114a8, tls_114f8;
void SsaResetRenameStacks(SSACLASS);
void SsaLoptRename(tagFUNC *, int, SSACLASS);
void SsaRealloc(int, int);
void SsaGoptPushEntry(tagFUNC *, SSACLASS);
void SsaGoptOptimize(tagFUNC *, int, SSACLASS);

// @ 0x1005ff00 open 78% regalloc: TLS base stays in ESI instead of spilling; the final call still clears EDX.
void SsaGoptRename(tagFUNC *func, int n, SSACLASS cls)
{
    tls_1145c = func;
    SsaResetRenameStacks(cls);
    SsaLoptRename(func, n, cls);
    tls_114e4 = 1;
    if (tls_114f8 >= tls_114a8 / 2)
        SsaRealloc(tls_114f8, 0);
    SsaResetRenameStacks(cls);
    SsaGoptPushEntry(func, cls);
    SsaGoptOptimize(func, 0, cls);
}
