// build: ltcg /Zc:wchar_t- /GS
void DestroyThreadPool();
void assert(const unsigned short *, int);
// The 42 wide characters end immediately before another string in the image.
extern const unsigned short g_10027a10[42]; // f:\dd\vctools\compiler\utc\src\p2\dll.cpp
typedef void (__cdecl *ExitFunction)();
extern int g_103e7084;
extern ExitFunction g_103e7088[128];

// @ 0x100f2360 exact
extern "C" int __stdcall CloseTypeServerPDB()
{
    DestroyThreadPool();
    return 0;
}

// @ 0x101a60e0 forced 0,1,3/2; reg index edx
extern "C" int __cdecl OurAtExit(ExitFunction fn)
{
    if (g_103e7084 < 128) {
        int index = g_103e7084;
        ++g_103e7084;
        g_103e7088[index] = fn;
        return 0;
    }
    assert(g_10027a10, 242);
    __assume(0);
}

// @ 0x100fb520 open 76% other: the SEH filter is emitted inline rather than at sub_1029a43e and the callback uses a memory call
int DoAtExitFuncs()
{
    int failed = 0;
    while (g_103e7084 > 0) {
        __try {
            ExitFunction fn = g_103e7088[--g_103e7084];
            fn();
        } __except (0) {
            failed = 1;
        }
    }
    return failed;
}
