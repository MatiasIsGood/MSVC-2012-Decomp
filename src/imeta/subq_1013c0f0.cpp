// build: ltcg
// Opens an imported assembly's metadata scope: import interface, ALink assembly
// import, and the further modules of a multi-module assembly.
#include <intrin.h>

struct _GUID;
struct ImportNode {
    void *import;                // 0x00
    int field_4;
    unsigned short *name;        // 0x08
    ImportNode *next;            // 0x0c
};
struct tagCILMETASCOPE {
    char field_0[0xc];
    unsigned f0c;                // 0x0c
    unsigned f10;                // 0x10
    ImportNode *others;          // 0x14
    void *import;                // 0x18
    void *asmimport;             // 0x1c
    char field_28[0xc];
    int borrowed;                // 0x34
};
struct tagASSEMBLYLIST {
    unsigned field_0;            // 0x00
    unsigned short *name;        // 0x04
    unsigned short *path;        // 0x08
    unsigned token;              // 0x0c
    tagCILMETASCOPE scope;       // 0x10
    tagASSEMBLYLIST *next;
};
struct tagMOD {
    char field_0[0x398];
    unsigned char flags_398;     // 0x398
};

class ValidateNoWorkerWrite;
class NoValidation;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, NoValidation> MetaV1;
extern AccessControlled<int, ValidateNoWorkerWrite> SearchAltPathForScope;
extern void *g_103fa950;           // MetaDispenser
extern void *g_103f9984;           // ALink
extern void *g_103f9990;           // MetaV1 import
extern int tls_index;
extern const _GUID IID_IMetaDataImport;
extern const _GUID IID_IMetaDataImport2;
extern const _GUID GUID_c8e77f39_3604_4fd4_85cf_38bdeb233ad5;

unsigned short *__fastcall IMetaGetAlternativeScopeName(unsigned short *path);
unsigned short *__fastcall IMetaGetStrongAssemblyName(void *scope, unsigned token, int);
unsigned short *__fastcall sub_1013c320(void *import);
void __fastcall sub_1013db70(void *map, unsigned short *name);
void __fastcall fatal(unsigned);
void __fastcall error(unsigned, ...);
char *__fastcall getmem(unsigned pool, unsigned size);
extern void *MetaDataSetUpdate;
extern void *WinmdMap;

// @ 0x1013c0f0 open 67% layout: COM vtable call sequence and error/fatal paths are reconstructed but the profiled block order and register roles differ
void __fastcall IMetaOpenImportedScope(tagASSEMBLYLIST *al, unsigned short *path)
{
    tagCILMETASCOPE *sc = &al->scope;
    void **pimp = &sc->import;
    unsigned flags = 0;
    tagMOD *module = ((tagMOD **)((void **)__readfsdword(0x2c))[tls_index])[0x850 / 4];
    if (module->flags_398 & 8)
        flags = 0x1000;
    sc->others = 0;
    al->name = 0;
    void **dispenserVt = *(void ***)g_103fa950;
    if (MetaV1.value == 0) {
        struct { unsigned short vt; unsigned short pad0, pad1, pad2; unsigned val; } var;
        var.vt = 0x13;
        var.val = 1;
        long hr = ((long (__stdcall *)(void *, void *, void *))dispenserVt[6])(g_103fa950, &MetaDataSetUpdate, &var);
        if (hr < 0)
            fatal(0x161);
    }
    const _GUID *iid = MetaV1.value ? &IID_IMetaDataImport : &IID_IMetaDataImport2;
    long hr = ((long (__stdcall *)(void *, const unsigned short *, unsigned, const _GUID *, void **))dispenserVt[4])
              (g_103fa950, path, flags, iid, pimp);
    unsigned short *opened = path;
    if (hr < 0) {
        if (SearchAltPathForScope.value != 0) {
            opened = IMetaGetAlternativeScopeName(path);
            hr = ((long (__stdcall *)(void *, const unsigned short *, unsigned, const _GUID *, void **))dispenserVt[4])
                 (g_103fa950, opened, flags, iid, pimp);
        }
        if (hr < 0) {
            error(0x237, path, hr == 0x8007000e ? 0xec : 0xeb);
            return;
        }
    }
    void **alinkVt = *(void ***)g_103f9984;
    hr = ((long (__stdcall *)(void *, const unsigned short *, int, int, unsigned *, void **, unsigned *))alinkVt[4])
         (g_103f9984, opened, 0, 0, &sc->f10, &sc->asmimport, &sc->f0c);
    if (hr < 0) {
        error(0x237, path, hr == 0x8007000e ? 0xec : 0xeb);
        if (*pimp) {
            ((unsigned long (__stdcall *)(void *))(*(void ***)*pimp)[2])(*pimp);
            *pimp = 0;
        }
        return;
    }
    if (sc->asmimport == 0) {
        al->name = sub_1013c320(sc->import);
        return;
    }
    unsigned asmTok = 0;
    ((long (__stdcall *)(void *, unsigned *))(*(void ***)sc->asmimport)[12])(sc->asmimport, &asmTok);
    al->name = IMetaGetStrongAssemblyName(sc, asmTok, 0);
    ImportNode *tail = 0;
    for (unsigned i = 0; i < sc->f0c; i++) {
        void *modImp = 0;
        hr = ((long (__stdcall *)(void *, unsigned, unsigned, unsigned, void **))alinkVt[8])
             (g_103f9984, 0x20000000, i, sc->f10, &modImp);
        if (hr != 1 && modImp != 0) {
            if (MetaV1.value == 0) {
                void *imp2 = 0;
                ((long (__stdcall *)(void *, const _GUID &, void **))(*(void ***)modImp)[0])(modImp, IID_IMetaDataImport2, &imp2);
                ((unsigned long (__stdcall *)(void *))(*(void ***)modImp)[2])(modImp);
                modImp = imp2;
            }
            ImportNode *n = (ImportNode *)getmem(0x10, 0x10);
            n->import = modImp;
            n->name = sub_1013c320(modImp);
            n->next = 0;
            if (tail == 0)
                sc->others = n;
            else
                tail->next = n;
            tail = n;
        }
    }
}
