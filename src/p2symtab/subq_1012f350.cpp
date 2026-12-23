// read_gloil_header (p2symtab.obj): check the 'g' stream header and set the IL-format feature flags.
#include "tuple.h"

struct tagMODULE {
    char pad_0[0x348];
    int field_348;                  // 0x348
    char pad_34c[0x3a4 - 0x34c];
    unsigned short field_3a4;       // 0x3a4
    unsigned short field_3a6;       // 0x3a6
    unsigned short field_3a8;       // 0x3a8
    unsigned short field_3aa;       // 0x3aa
};
extern __declspec(thread) char tls_8[];

struct tagILMAP {
    unsigned char *cur;             // 0x00
    unsigned char *end;             // 0x04
};

extern int g_103fa9f8;              // the flags already initialised
extern int g_10304044;              // FirstILVersion
extern void *g_10304048;            // FirstILModule
extern int g_103ea448;
extern int g_103ea44c;
extern int g_103ea428;
extern int g_103ea434;
extern int g_103ea424;
extern int g_103ea430;
extern int g_103ea43c;
extern int g_103ea440;
extern int g_103ea438;
extern int ClrCallIL;
extern int LongTypeIndex;
extern int WideAsmIL;
extern int AlignmentInfo;
extern int IsCorModule;
extern int AlwaysOPfunctionTI;
extern int GeneralizedOPthunkx;
extern int DebugCallSiteInfo;
extern int LinenumbersAre32bit;
extern int NoExtraOPextractOnOPmfunc;
extern int QuestionHasCorsig;
extern int ExpectAssemblyLocations;
extern int EmitIDRefProcSym;
extern int BitfieldoptSupported;
extern int GeneralizedHFA;
extern int DeferredDiagnosticPragma;
extern int Key;
extern int P2_Start_Key;
extern int SsrTrailerOffset;

__declspec(noreturn) void __cdecl fatal(int, ...);
unsigned short __fastcall shread(tagILMAP *map);
int __fastcall compare_il_version_compatibility(int version);
void __fastcall readsym(tagILMAP *map, int a, int b, int c);

// @ 0x1012f350 open 26% other: header bytes, magic, version/FirstILVersion and key/flags reconstructed; the 2012 version ladder has new build numbers and was rebuilt as a binary-search switch whose case list is not reconstructed (default fatal only)
void __fastcall read_gloil_header(tagILMAP *map)
{
    unsigned char *p = map->cur;
    int ver;
    int hasFlags = 0;
    int hasTrailer = 0;

    if (!(g_103fa9f8 & 1)) {
        g_103fa9f8 |= 1;
        g_10304044 = 0;
    }
    if (!(g_103fa9f8 & 2)) {
        g_103fa9f8 |= 2;
        g_10304048 = 0;
    }
    {
        unsigned char b0 = *p++;
        map->cur = p;
        if (b0 != 0x11)
            fatal(900, (void *)0x1002a734, 0, (void *)0x1002a73c, 0x130e21f);
    }
    {
        unsigned short magic;
        unsigned char lo = *p++;
        unsigned char hi = *p++;
        map->cur = p;
        magic = (unsigned short)(lo | (hi << 8));
        if (magic != 0x1d46)
            fatal(0x389);
    }
    ver = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
    map->cur = p + 4;
    g_103ea448 = 0;
    ClrCallIL = 0;
    g_103ea44c = 0;
    if (g_10304044 == 0) {
        g_10304044 = ver;
        g_10304048 = *(void **)&tls_8[0x850];
    } else {
        int r = compare_il_version_compatibility(ver);
        if (r > 0)
            fatal(0x2f, *(int *)((char *)((void **)g_10304048)[0] + 8));
        if (r < 0)
            fatal(0x2f, *(int *)((char *)((void **)g_10304048)[0] + 8));
    }
    switch (ver) {
    case 0x1326a31:
    case 0x1326e0f:
    case 0x1326e6e:
    case 0x132b73e:
    case 0x132b802:
    case 0x132b8da: {
        EmitIDRefProcSym = 1;
        BitfieldoptSupported = 1;
        GeneralizedHFA = 1;
        g_103ea424 = 1;
        DeferredDiagnosticPragma = 1;
        AlwaysOPfunctionTI = 1;
        GeneralizedOPthunkx = 1;
        DebugCallSiteInfo = 1;
        LinenumbersAre32bit = 1;
        hasTrailer = 1;
        NoExtraOPextractOnOPmfunc = 1;
        QuestionHasCorsig = 1;
        ExpectAssemblyLocations = 1;
        g_103ea44c = 1;
        g_103ea448 = 1;
        ClrCallIL = 1;
        g_103ea43c = 1;
        g_103ea440 = 1;
        g_103ea438 = 1;
        g_103ea430 = 1;
        AlignmentInfo = 1;
        LongTypeIndex = 0;
        WideAsmIL = 1;
        break;
    }
    default:
        fatal(900, (void *)0x1002a734, ver, (void *)0x1002a73c, 0x132b6da);
    }
    {
        int key;
        unsigned char b0 = *p++;
        unsigned char b1 = *p++;
        unsigned char b2 = *p++;
        unsigned char b3 = *p++;
        map->cur = p;
        key = b0 | (b1 << 8) | (b2 << 16) | (b3 << 24);
        if (Key > key)
            key = Key;
        P2_Start_Key = key;
        Key = key;
    }
    {
        int signedByte = (signed char)*p++;
        map->cur = p;
        ((tagMODULE *)g_10304048)->field_348 = signedByte;
    }
    if (hasFlags) {
        unsigned fl = *p++ | (*p++ << 8) | (*p++ << 16) | (*p++ << 24);
        map->cur = p;
        if (fl & 2)
            LongTypeIndex = 1;
        if (fl & 4)
            IsCorModule = 1;
        if (fl & 0x10)
            g_103ea428 = 1;
        if (fl & 0x20)
            g_103ea434 = 1;
        if (fl & 0x200) {
            ((tagMODULE *)g_10304048)->field_3a4 = shread(map);
            ((tagMODULE *)g_10304048)->field_3a6 = shread(map);
            ((tagMODULE *)g_10304048)->field_3a8 = shread(map);
            if (g_103ea424 != 0)
                ((tagMODULE *)g_10304048)->field_3aa = shread(map);
        }
    }
    if (hasTrailer) {
        int trailer = *p++ | (*p++ << 8) | (*p++ << 16) | (*p++ << 24);
        map->cur = p;
        SsrTrailerOffset = trailer;
        if (trailer != 0) {
            unsigned char *save = map->cur;
            map->cur = map->end + trailer;
            readsym(map, 1, 1, 0);
            map->cur = save;
        }
    }
}
