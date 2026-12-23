// @ 0x1013de10 open 51% frame: our link gives no aligned frame/prologue (original: and esp,-8 + push ecx up front); with --force frame:align=on it is 215/220 bytes but the TLS loads and Basename/g_100163f4 immediates still differ
// CoffOpenMetaData from coff.obj: opens the module's CIL metadata.
// TLS is reached the way the original does: fs:[0x2c] -> tls_index slot -> module.
// The 2005 compiler's coff.c has the same function and names the helpers.
struct tagCILMETASCOPE { char field_0[4]; };

struct ILMAP {
    int field_0;
    char *base;                     // 0x04
    char *aux;                      // 0x08
};

struct tagMOD {
    char field_0[0x254];
    ILMAP *ltcgFile;                // 0x254
    ILMAP *ltcgObj;                 // 0x258
    char field_25c[0x298 - 0x25c];
    ILMAP il5;                      // 0x298: the source's &il[5]
    char field_2a4[0x2f4 - 0x2a4];
    tagCILMETASCOPE scope;          // 0x2f4
};

extern int Ltcg;
extern wchar_t *Basename;
extern wchar_t g_100163f4[];
extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long offset);

static __forceinline tagMOD *tls_module()
{
    return *(tagMOD **)((char *)((void **)__readfsdword(0x2c))[tls_index] + 0x850);
}

ILMAP *ModGetILMap(ILMAP *, ILMAP *, ILMAP *, int);
int ilmap_open(wchar_t *, wchar_t *, ILMAP *);
void IMetaInit();
void IMetaOpenScope(tagCILMETASCOPE *, char *, char *);
void ilmap_close(ILMAP *);

void __fastcall CoffOpenMetaData()
{
    tagMOD *mod = tls_module();
    if (!Ltcg)
        ilmap_open(Basename, g_100163f4,
            ModGetILMap(&mod->il5, mod->ltcgFile, mod->ltcgObj, 5));
    IMetaInit();
    {
        tagMOD *mod2 = tls_module();
        ILMAP *im = ModGetILMap(&mod2->il5, mod2->ltcgFile, mod2->ltcgObj, 5);
        IMetaOpenScope(&mod2->scope, im->base, im->aux);
    }
    if (!Ltcg) {
        tagMOD *mod3 = tls_module();
        ILMAP *im = ModGetILMap(&mod3->il5, mod3->ltcgFile, mod3->ltcgObj, 5);
        ilmap_close(im);
    }
}
