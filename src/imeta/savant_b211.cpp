// Functions of batch 211: IMetaOpenImportedScope (imeta.obj), WrnUnreachable (warn.obj) and
// ExitCleanup (main.obj).
// build: /Zc:wchar_t-
#include "tuple.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

// The thread's block of thread-local variables: fs:[0x2c] is the array of blocks and
// _tls_index (__tls_index) this module's slot in it. Each section below reads its own
// view of the block.
extern "C" unsigned long __readfsdword(unsigned long);
#pragma intrinsic(__readfsdword)
extern "C" int _tls_index;
static __forceinline void *ThreadBlock()
{
    return ((void **)__readfsdword(0x2c))[_tls_index];
}

// ---- IMetaOpenImportedScope (imeta.obj) ----

struct _GUID;
struct VARIANT {
    unsigned short vt;
    unsigned short wReserved1, wReserved2, wReserved3;
    union {
        unsigned long ulVal;
        __int64 llVal;
    };
};
enum { VT_UI4 = 0x13 };

extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> SearchAltPathForScope;
struct tagFILENAMEMAP;
extern AccessControlled<tagFILENAMEMAP *, ValidateNoWorkerWrite> WinmdMap;
extern int g_103f9990;

// The compiler's global state, as this function reads it (thread offset 0x850).
struct tagGLOBALSTATE {
    char field_0[0x398];
    unsigned char field_398;
};
struct tagThreadBlockImeta {
    char pad_0[0x850];
    tagGLOBALSTATE *globalState;  // 0x850
};

struct IMetaUnknown {
    virtual long __stdcall QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

// The metadata dispenser: OpenScope (slot 4) and SetOption (slot 6).
struct IMetaDataDispenser : IMetaUnknown {
    virtual long __stdcall slot3() = 0;
    virtual long __stdcall OpenScope(const unsigned short *, unsigned, const _GUID &, void **) = 0;
    virtual long __stdcall slot5() = 0;
    virtual long __stdcall SetOption(const _GUID &, VARIANT *) = 0;
};
extern IMetaDataDispenser *g_103fa950;

// The ALink interface: opens an assembly file (slot 4) and enumerates its refs (slot 8).
struct IAssemblyLink : IMetaUnknown {
    virtual long __stdcall slot3() = 0;
    virtual long __stdcall OpenAssembly(const unsigned short *, unsigned, unsigned, unsigned,
                                        unsigned **, IMetaUnknown **, unsigned *) = 0;
    virtual long __stdcall slot5() = 0;
    virtual long __stdcall slot6() = 0;
    virtual long __stdcall slot7() = 0;
    virtual long __stdcall EnumAssemblyRefs(unsigned, unsigned *, unsigned, unsigned *);
};
extern IAssemblyLink *g_103f9984;

// The import interface queried from ALink in the WinMD path; slot 38 opens the assembly.
struct IWinmdImport : IMetaUnknown {
#define VS(n) virtual void __stdcall vf##n() = 0;
    VS(3) VS(4) VS(5) VS(6) VS(7) VS(8) VS(9)
    VS(10) VS(11) VS(12) VS(13) VS(14) VS(15) VS(16) VS(17) VS(18) VS(19)
    VS(20) VS(21) VS(22) VS(23) VS(24) VS(25) VS(26) VS(27) VS(28) VS(29)
    VS(30) VS(31) VS(32) VS(33) VS(34) VS(35) VS(36) VS(37)
    virtual long __stdcall OpenAssembly(const unsigned short *, unsigned, unsigned, unsigned,
                                        unsigned **, IMetaUnknown **, unsigned *) = 0;
#undef VS
};

// The assembly import interface; slot 12 returns the assembly token of the scope.
struct IAssemblyImport : IMetaUnknown {
#define VS(n) virtual void __stdcall vf##n() = 0;
    VS(3) VS(4) VS(5) VS(6) VS(7) VS(8) VS(9) VS(10) VS(11)
    virtual long __stdcall GetAssemblyFromScope(unsigned *) = 0;
#undef VS
};

struct ImportNode {
    IMetaUnknown *reader;     // 0x00
    unsigned field_4;         // 0x04
    unsigned short *name;     // 0x08
    ImportNode *next;         // 0x0c
};

// The part of a metadata scope this function reads.
struct tagCILMETASCOPE {
    char field_0[0xc];
    unsigned count;            // 0x0c: assembly references
    unsigned *tokens;          // 0x10
    ImportNode *readers;       // 0x14
    IMetaUnknown *metadata;    // 0x18
    IMetaUnknown *field_1c;    // 0x1c
    IAssemblyImport *assembly; // 0x20
};

struct tagASSEMBLYLIST {
    unsigned field_0;
    unsigned short *name;      // 0x04
    unsigned short *path;      // 0x08
    unsigned token;            // 0x0c
    tagCILMETASCOPE scope;     // 0x10
};

extern "C" const _GUID _IID_IMetaDataImport;
extern "C" const _GUID _IID_IMetaDataImport2;
extern "C" const _GUID _MetaDataSetUpdate;
extern "C" const _GUID __GUID_c8e77f39_3604_4fd4_85cf_38bdeb233ad5;

char *__fastcall getmem(unsigned, unsigned);
unsigned short *__fastcall sub_1013c320(IMetaUnknown *);
unsigned short *__fastcall sub_1013db70(tagFILENAMEMAP *, unsigned short *);
unsigned short *__fastcall IMetaGetStrongAssemblyName(tagCILMETASCOPE *, unsigned, int);
unsigned short *__fastcall IMetaGetAlternativeScopeName(unsigned short *);
unsigned short *__fastcall __NMSG_TEXT(unsigned);
void __cdecl error(int, ...);
__declspec(noreturn) void __cdecl fatal(int, ...);

// ---- ExitCleanup (main.obj) ----

struct _iobuf;
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
struct tagILMAP {
    char *cursor;              // 0x00
    char *start;               // 0x04
    unsigned size;             // 0x08
};
struct tagMOD {
    tagMOD *next;              // 0x00
    void *context;             // 0x04
    char field_8[0x24c];       // 0x08
    tagFILEMAPLIST *files;     // 0x254
    tagOBJMAPLIST *objects;     // 0x258
    char field_25c[0xc];       // 0x25c
    tagILMAP map_268;          // 0x268
    tagILMAP map_274;          // 0x274
    tagILMAP map_280;          // 0x280
    char field_28c[0x44];      // 0x28c
    unsigned short *field_2d0; // 0x2d0: a file to delete
    char field_2d4[0xc];       // 0x2d4
    void **field_2e0;          // 0x2e0
    char field_2e4[0xa4];      // 0x2e4
    unsigned char ilFlags;     // 0x388
    char field_389[15];        // 0x389
    unsigned char targetFlags; // 0x398
};
struct DebugState {
    char pad_0[0x6e4];
    int field_6e4;             // 0x6e4
};
struct tagThreadBlockExit {
    char pad_0[8];
    DebugState field_8;        // 0x08
    char pad_6f0[0x160];
    tagMOD *field_850;         // 0x850
    void *field_854;           // 0x854
};

extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<int, ValidateNoWorkerWrite> ObjDirty;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> Obj;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> Obj_name;
template<class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<long> Nerrors;
extern AccessControlled<int, ValidateNoWorkerWrite> CilToObjPass;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoOverride;
extern volatile long AbortInProgress;
extern "C" long __cdecl _InterlockedOr(volatile long *, long);
#pragma intrinsic(_InterlockedOr)
extern "C" __declspec(dllimport) int __cdecl fclose(_iobuf *);
extern "C" __declspec(dllimport) int __cdecl _wremove(const unsigned short *);
extern "C" __declspec(dllimport) int __cdecl _remove(const unsigned short *);
extern "C" __declspec(dllimport) int __cdecl PDBClose(void *);

void HardTerminate();
void DestroyThreadPool();
void __fastcall PogoModuleDone(int);
void LtcgUnmapAllFiles();
void __fastcall ModReleasePchs();
tagILMAP *ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
void IlClose(tagILMAP *);
int DoAtExitFuncs();
void realfreefreedpools();
void CoffCleanupTmpFile();
void __fastcall freemem(int);
bool sub_100fb560();

namespace TypeSystem {
class Builder {
public:
    void DestroyTypes();
};
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
}

// The visitor handed to MEMALLO::ForEachAllocator; the instantiation's own name cannot be
// written, so the function is named by its address.
struct AllocatorVisitor {
    bool field_0;
};
void __cdecl sub_100fb460(AllocatorVisitor);

// @ 0x100fad00 open 77% frame: the original realigns the stack (and esp,-8, locals from esp; needs the link-wide alignment decision) and takes its argument in ecx although its public name is cdecl (the whole-program build changed the convention); CheckAndSet is called with no this, and ForEachAllocator's lambda name cannot be written
void __cdecl ExitCleanup(int exiting)
{
    if (sub_100fb560())
        return;
    if (exiting) {
        DebugState *state = &((tagThreadBlockExit *)ThreadBlock())->field_8;
        if (state && state->field_6e4)
            HardTerminate();
        _InterlockedOr(&AbortInProgress, 1);
        DestroyThreadPool();
    }
    if (!Ltcg.value) {
        tagThreadBlockExit *tls = (tagThreadBlockExit *)ThreadBlock();
        tls->field_850 = ModListHead.value;
        while (tls->field_850) {
            tls->field_854 = tls->field_850->context;
            if (tls->field_850->ilFlags & 1)
                PDBClose(*(void **)tls->field_850->field_2e0);
            IlClose(ModGetILMap(&tls->field_850->map_274, tls->field_850->files, tls->field_850->objects, 2));
            IlClose(ModGetILMap(&tls->field_850->map_268, tls->field_850->files, tls->field_850->objects, 1));
            IlClose(ModGetILMap(&tls->field_850->map_280, tls->field_850->files, tls->field_850->objects, 3));
            tls->field_850 = tls->field_850->next;
        }
        if (ObjDirty.value || Nerrors.value) {
            if (Obj.value)
                fclose(Obj.value);
            if (Obj_name.value)
                _wremove(Obj_name.value);
        }
    }
    if (exiting) {
        if (!CilToObjPass.value && (PogoMasterFlag.value || FPogoOverride.value))
            PogoModuleDone(1);
    }
    for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
        ((tagThreadBlockExit *)ThreadBlock())->field_854 = mod->context;
        if (mod->field_2d0)
            _remove(mod->field_2d0);
    }
    if (Ltcg.value)
        LtcgUnmapAllFiles();
    else
        ModReleasePchs();
    if (TypeSystem::builder.value) {
        TypeSystem::builder.value->DestroyTypes();
        freemem(0x27);
    }
    DoAtExitFuncs();
    if (!exiting) {
        AllocatorVisitor visitor;
        visitor.field_0 = false;
        sub_100fb460(visitor);
        realfreefreedpools();
    }
    CoffCleanupTmpFile();
}
