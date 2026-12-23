// @ 0x1013e0b0 open 82% layout: the 2005 body is in the 2005 tree (imeta.c 10b60f30); the 2012 version is reproduced (VARIANT set-option, OpenScopeOnMemory v2 then v1 fallback with the Ltcg fatal, emit/assembly QueryInterface, the assembly-ref scan comparing the name with g_1001a7a4 and the g_1001d4fc table) with the same /GS cookie and a frame 4 bytes smaller (0x84 vs 0x88); the profiled original moves rare blocks to the cold piece at 0x102c4241 and keeps different registers
// build: /GS

struct _GUID { unsigned long data1; unsigned short data2, data3; unsigned char data4[8]; };

struct tagCILMETASCOPE {
    void *field_0, *field_4, *field_8, *field_c, *field_10, *field_14;
    void *import;                 // 0x18
    void *emit;                   // 0x1c
    void *asmimport;              // 0x20
    char field_24[0xc];
    unsigned char flags;          // 0x30
};

extern "C" const _GUID IID_IMetaDataImport2, IID_IMetaDataImport, IID_IMetaDataEmit2, IID_IMetaDataEmit;
extern "C" const _GUID IID_IMetaDataAssemblyImport, MetaDataSetUpdate;
extern void *g_103fa950;          // the metadata dispenser
extern int g_103f9990;            // metadata v1 was opened
extern const wchar_t *g_1001a7a4;
extern const wchar_t *g_1001a7b8;
extern const unsigned long g_1001d4fc[];
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

void __fastcall fatal(int code);

// vtable calls: index is the byte offset in the COM vtable
typedef long (__stdcall *FnSetOption)(void *, const _GUID &, void *);
typedef long (__stdcall *FnOpenScope)(void *, const void *, unsigned long, unsigned long, const _GUID &, void **);
typedef long (__stdcall *FnQueryInterface)(void *, const _GUID &, void **);
typedef long (__stdcall *FnEnumAssemblyRefs)(void *, unsigned long *, unsigned *, unsigned long, void **);
typedef long (__stdcall *FnGetAssemblyRefProps)(void *, unsigned, const wchar_t *, unsigned long, wchar_t *,
                                               unsigned long, unsigned long *, unsigned long *, void *, void *);
typedef long (__stdcall *FnCloseEnum)(void *, void *);
typedef long (__stdcall *FnImportDc)(void *, unsigned, const _GUID &, void *);
typedef long (__stdcall *FnImportF0)(void *, void *, unsigned long, unsigned long, unsigned long);

// Open the metadata scope on a memory image and get the emit and assembly-import interfaces;
// falls back to IMetaDataImport (v1) when v2 is not available.
void __fastcall IMetaOpenScope(tagCILMETASCOPE *scope, char *data, unsigned cb)
{
    struct { unsigned short vt; unsigned short pad[3]; unsigned val; unsigned pad2; } var;
    unsigned char openFlag;
    long hr;
    const _GUID *emitIid;

    var.vt = 0x13;                          // VT_UI4
    var.val = 4;                            // MDUpdateIncremental
    openFlag = ~scope->flags & 1;
    void *dispenser = g_103fa950;
    hr = ((FnSetOption)(*(void ***)dispenser)[0x18 / 4])(dispenser, MetaDataSetUpdate, &var);
    if (hr < 0)
        fatal(0x161);
    hr = ((FnOpenScope)(*(void ***)dispenser)[0x14 / 4])(dispenser, data, cb, openFlag,
                                                        IID_IMetaDataImport2, &scope->import);
    if (hr < 0) {
        hr = ((FnOpenScope)(*(void ***)dispenser)[0x14 / 4])(dispenser, data, cb, openFlag,
                                                            IID_IMetaDataImport, &scope->import);
        if (hr < 0)
            fatal(0x161);
        g_103f9990 = 1;
        if (Ltcg.value != 0)
            fatal(0x17f);
        emitIid = &IID_IMetaDataEmit;
    } else if (g_103f9990 == 0) {
        emitIid = &IID_IMetaDataEmit2;
    } else {
        emitIid = &IID_IMetaDataEmit;
    }
    hr = ((FnQueryInterface)(*(void ***)scope->import)[0])(scope->import, *emitIid, &scope->emit);
    if (hr < 0)
        fatal(0x161);
    hr = ((FnQueryInterface)(*(void ***)scope->import)[0])(scope->import, IID_IMetaDataAssemblyImport,
                                                           &scope->asmimport);
    if (hr < 0)
        fatal(0x161);
    for (unsigned long index = 0; index < 0xc; index += 4) {
        if (scope->asmimport == 0)
            break;
        unsigned long count = 0;
        unsigned refs[4];
        void *enumerator = 0;
        for (;;) {
            hr = ((FnEnumAssemblyRefs)(*(void ***)scope->asmimport)[0x20 / 4])(scope->asmimport, &count, refs, 4,
                                                                              &enumerator);
            if (hr < 0 || enumerator == 0)
                break;
            for (unsigned long i = 0; i < (unsigned long)enumerator; i++) {
                wchar_t name[0x20];
                unsigned long nameLen = 0;
                hr = ((FnGetAssemblyRefProps)(*(void ***)scope->asmimport)[0x10 / 4])(
                    scope->asmimport, refs[i], 0, 0, name, 0x20, &nameLen, 0, 0, 0);
                if (hr < 0 || nameLen != 9)
                    continue;
                const wchar_t *p = name;
                const wchar_t *q = g_1001a7a4;
                while (*p == *q) {
                    if (*p == 0) {
                        unsigned token = 0;
                        if (((FnImportDc)(*(void ***)scope->import)[0xdc / 4])(scope->import, refs[i],
                                                                              *(_GUID *)g_1001a7b8, &token) >= 0) {
                            if (((FnImportF0)(*(void ***)scope->import)[0xf0 / 4])(scope->import, (void *)token,
                                                                                  g_1001d4fc[index / 4], 0, 0) == 0) {
                                ((FnCloseEnum)(*(void ***)scope->asmimport)[0x3c / 4])(scope->asmimport, enumerator);
                                scope->flags |= 2;
                                return;
                            }
                        }
                        break;
                    }
                    p++;
                    q++;
                }
            }
        }
        if (enumerator)
            ((FnCloseEnum)(*(void ***)scope->asmimport)[0x3c / 4])(scope->asmimport, enumerator);
    }
}
