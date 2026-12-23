// Prints the warnings that were put off while functions were inlined.
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
struct tagWARNING {
    tagWARNING *next;
    unsigned number;
    int level;
    tagSYMBOL *sym;
    void *file;
    int line;
    tagMOD *module;
    void *symtab;
};
struct TLSSTATE {
    char field_0[0x850];
    tagMOD *module;
    void *symtab;
    char field_858[0xdcb0 - 0x858];
    int line;
    int field_dcb4;
    void *file;
    char field_dcbc[0xeba8 - 0xdcbc];
    tagWARNING *warnings;
    tagWARNING **lastWarning;
};
extern __declspec(thread) TLSSTATE tls_0;
int WillEmitWarning(unsigned, int);
void __cdecl warning(unsigned, int, ...);
unsigned short *und_namew(tagSYMBOL *, int);
tagSYMBOL *get_nonimport(tagSYMBOL *);
// @ 0x100fa420 forced 0,7,1,5,6/2,3,4
void InlEmitAllWarnings()
{
    void *file = tls_0.file;
    int line = tls_0.line;
    tagMOD *module = tls_0.module;
    void *symtab = tls_0.symtab;
    for (tagWARNING *item = tls_0.warnings; item; item = item->next) {
        tls_0.file = item->file;
        tls_0.line = item->line;
        tls_0.module = item->module;
        tls_0.symtab = item->symtab;
        tagSYMBOL *sym = item->sym;
        if (WillEmitWarning(item->number, item->level)) {
            if (sym->bits & 0x400)
                sym = get_nonimport(sym);
            warning(item->number, item->level, und_namew(sym, 1));
        }
    }
    tls_0.file = file;
    tls_0.line = line;
    tls_0.module = module;
    tls_0.symtab = symtab;
    tls_0.warnings = 0;
    tls_0.lastWarning = &tls_0.warnings;
}
