// @ 0x10187c20 open 62%
// default_lib: name of the default runtime library for the /M* switches.
// default_lib() from misc.obj. The 2005 source has the same cascade; the 2012 build
// reads the module flags through TLS and tests different bits.
struct Module {
    char pad_398[0x398];
    int field_398;
};

extern __declspec(thread) Module *tls_850;
extern int LibLd, LibL, LibDd, LibTd, LibD, LibT;
extern const char g_1001870c[], g_10018714[], g_1001871c[];
extern const char g_100288bc[], g_100288c4[], g_100288d0[], g_100288d8[], g_100288e0[];

char *__fastcall default_lib(void)
{
    int mf = tls_850->field_398;
    if (mf & 2) {
        if (mf & 1)
            return 0;
        if (LibLd)
            return (char *)g_100288bc;
        if (LibL)
            return (char *)g_1001870c;
    }
    if (LibDd)
        return (char *)g_10018714;
    if (LibTd)
        return (char *)((mf & 0x78000000) ? g_100288c4 : g_100288bc);
    if (LibLd)
        return (char *)g_100288d0;
    if (LibD)
        return (char *)g_1001871c;
    if (!LibT)
        return LibL ? (char *)g_100288e0 : 0;
    if (mf & 0x78000000)
        return (char *)g_100288d8;
    return (char *)g_1001870c;
}
