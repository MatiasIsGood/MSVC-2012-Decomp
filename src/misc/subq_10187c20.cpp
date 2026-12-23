// @ 0x10187c20 open 64%
// Name of the default runtime library for the /M* switches (misc.obj).
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
struct tagMOD {
    char field_0[0x398];
    unsigned flags;
};
extern __declspec(thread) tagMOD *tls_850;
extern int LibD, LibL, LibLd, LibDd, LibTd, LibT;
extern char g_1001870c, g_10018714, g_1001871c;
extern char g_100288bc, g_100288c4, g_100288d0, g_100288d8, g_100288e0;

char *__fastcall default_lib()
{
    unsigned mf = tls_850->flags;
    if (mf & 2) {
        if (mf & 1)
            return 0;
        if (LibLd)
            return &g_100288bc;
        if (LibL)
            return &g_1001870c;
    }
    if (LibDd)
        return &g_10018714;
    if (LibTd) {
        if (!(mf & 0x78000000))
            return &g_100288bc;
        return &g_100288c4;
    }
    if (LibLd)
        return &g_100288d0;
    if (LibD)
        return &g_1001871c;
    if (LibT)
        return (mf & 0x78000000) ? &g_100288d8 : &g_1001870c;
    return LibL ? &g_100288e0 : 0;
}
