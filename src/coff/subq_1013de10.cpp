// build: /Zc:wchar_t-
// Opens the module's CIL metadata: maps the metadata IL file when not linking
// with code generation, initialises the metadata reader, opens the scope on
// the mapped image, and unmaps the file again.
struct tagILMAP {
    char *cur;
    char *start;
    unsigned size;
};
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
struct tagCILMETASCOPE {
    char field_0[0x94];
};
struct tagMOD {
    tagMOD *next;                    // 0x00
    void *symtab;                    // 0x04
    char field_8[0x24c];             // 0x08
    tagFILEMAPLIST *files;           // 0x254
    tagOBJMAPLIST *objects;          // 0x258
    tagILMAP il[8];                  // 0x25c
    char field_2bc[0x38];            // 0x2bc
    tagCILMETASCOPE scope;           // 0x2f4
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> Basename;
extern __declspec(thread) tagMOD *tls_850;

tagILMAP *__fastcall ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
void __fastcall ilmap_open(unsigned short *, unsigned short *, tagILMAP *);
void __fastcall ilmap_close(tagILMAP *);
void IMetaInit();
void __fastcall IMetaOpenScope(tagCILMETASCOPE *, char *, unsigned);

// @ 0x1013de10 open 66% regalloc: `and esp,-8` frame align missing (forceable to on), then the post-IMetaInit TLS block takes edi instead of ebx so the module is cached in a register instead of reloaded from [ebx+0x850]
void __fastcall CoffOpenMetaData()
{
    if (!Ltcg.value) {
        unsigned short *base = Basename.value;
        ilmap_open(base, (unsigned short *)L"md", ModGetILMap(&tls_850->il[5], tls_850->files, tls_850->objects, 5));
    }
    IMetaInit();
    IMetaOpenScope(&tls_850->scope,
                   ModGetILMap(&tls_850->il[5], tls_850->files, tls_850->objects, 5)->start,
                   ModGetILMap(&tls_850->il[5], tls_850->files, tls_850->objects, 5)->size);
    if (!Ltcg.value)
        ilmap_close(ModGetILMap(&tls_850->il[5], tls_850->files, tls_850->objects, 5));
}




