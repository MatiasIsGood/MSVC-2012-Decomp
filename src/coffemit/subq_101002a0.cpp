// @ 0x101002a0 open 68% regalloc: prologue and register homes differ; the module-list flag walks and BTree allocations are not wired exactly. Profile-split block order
// CoffInit: store the emitter's settings and create the COFF tables (coffemit.obj).
// Adapted from the 2005 source (MSVC-2005-Decomp/c2/coffemit.c:54).
struct COFF_INIT {
    unsigned short version;    // 0
    unsigned short machine;    // 2
    unsigned long field_4;     // 4
    unsigned long field_8;     // 8
    unsigned long field_c;     // 0xc
    unsigned long field_10;    // 0x10
    unsigned long field_14;    // 0x14
    unsigned long field_18;    // 0x18
    unsigned long featValue;   // 0x1c
    unsigned char field_20;    // 0x20
};

extern unsigned short g_103e6fa0;
extern unsigned char g_103e6fa2;
extern unsigned long g_103e6fa4, g_103e6fa8, g_103e6fac, g_103e6fb4, g_103e6fb8, g_103e6fbc;
extern int g_103e6fb0, g_103e6fc0, g_103e6fc4, g_103e6fcc, g_103e6fd8, g_103e6fdc, g_103e6fe0, g_103e6fe4;
extern void *g_10016410, *g_1001641c;
extern int CilToObjPass;
extern int Ltcg;
extern int Fcvtcil;
extern void *ModListHead;

struct TlsState {
    char field_0[0x854];
    void *moduleName;          // 0x854
    char field_858[0x58e4 - 0x858];
    int field_58e4;            // 0x58e4
    int field_58e8;            // 0x58e8
    int field_58ec;            // 0x58ec
};
extern __declspec(thread) TlsState tls_0;

int __fastcall LtcgGetCilObjHeaderSize();
void __fastcall CoffEmitSymbol(void *sym, int kind, long aux, int value, int a, int b);

struct tagCOFF_PHYSSECT;
struct tagCOFF_SYM;

template <int N, class T> class BTree;

template <int N, class T, class A, class B, class C>
T *__fastcall Allocate(A &a, B &b, C &c);
template <int N, class T, class A, class B>
T *__fastcall Allocate(A &a, B &b);

int __fastcall CoffInit(COFF_INIT *ci)
{
    if (ci->version != 1)
        return 0;
    g_103e6fa0 = ci->machine;
    g_103e6fa4 = ci->field_8;
    g_103e6fa8 = ci->field_c;
    g_103e6fac = ci->field_4;
    g_103e6fb4 = ci->field_10;
    g_103e6fb8 = ci->field_14;
    g_103e6fbc = ci->field_18;
    g_103e6fa2 = ci->field_20;
    if (CilToObjPass)
        g_103e6fc0 = LtcgGetCilObjHeaderSize();
    else
        g_103e6fc0 = 0;
    int x = 7, y = 9, z = 1;
    g_103e6fcc = (int)Allocate<9, BTree<9, tagCOFF_PHYSSECT>, int, int, int>(x, y, z);
    x = 1; y = 8; z = 7;
    g_103e6fdc = (int)Allocate<9, BTree<9, tagCOFF_PHYSSECT>, int, int, int>(x, y, z);
    g_103e6fe0 = (int)Allocate<9, BTree<9, tagCOFF_PHYSSECT>, int, int, int>(x, y, z);
    x = 6; z = 0xa;
    g_103e6fe4 = (int)Allocate<9, BTree<9, tagCOFF_SYM>, int, int>(x, z);
    g_103e6fc4 = 0;
    g_103e6fd8 = 0;
    tls_0.field_58e8 = 0;
    tls_0.field_58e4 = 0;
    g_103e6fb0 = 1;
    tls_0.field_58ec = 0;

    if (ci->featValue != 0)
        CoffEmitSymbol(g_10016410, 3, -1, ci->featValue, 0, 0);

    int feat = 0;
    void *mod = ModListHead;
    if (mod) {
        for (; mod; mod = *(void **)mod) {
            tls_0.moduleName = ((void **)mod)[1];
            if (((unsigned char *)mod)[0x398] & 1)
                break;
        }
        if (!mod) {
            feat |= 8;
            mod = ModListHead;
            for (; mod; mod = *(void **)mod) {
                tls_0.moduleName = ((void **)mod)[1];
                if (((unsigned char *)mod)[0x388] & 8)
                    break;
            }
            feat |= 0x80000090;
        }
    }
    for (mod = ModListHead; mod; ) {
        tls_0.moduleName = ((void **)mod)[1];
        if (((unsigned char *)mod)[0x398] & 8)
            break;
        mod = *(void **)mod;
    }
    if (!mod)
        feat |= 0x100;
    for (mod = ModListHead; mod; ) {
        tls_0.moduleName = ((void **)mod)[1];
        if (((unsigned char *)mod)[0x398] & 0x4000)
            break;
        mod = *(void **)mod;
    }
    if (!mod) {
        feat |= 0x40000000;
        for (mod = ModListHead; mod; ) {
            tls_0.moduleName = ((void **)mod)[1];
            if (((unsigned char *)mod)[0x396] & 1)
                break;
            mod = *(void **)mod;
        }
        if (!mod)
            feat |= 0x200;
        for (mod = ModListHead; mod; ) {
            tls_0.moduleName = ((void **)mod)[1];
            if (((unsigned char *)mod)[0x394] & 0x20000)
                break;
            mod = *(void **)mod;
        }
        if (!mod)
            feat |= 4;
    }
    CoffEmitSymbol(g_1001641c, 3, -1, feat, 0, 0);
    return 1;
}
