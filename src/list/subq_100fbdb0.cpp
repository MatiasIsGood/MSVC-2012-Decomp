// list: LiModuleBegin - writes the listing's header comment for one module.
#pragma pack(push, 1)
struct tagMDOPTIONS {
    char pad[0x394];
    unsigned char flags;           // 0x394
};
struct tagListFuncTable {
    void (__fastcall *ModuleBegin)(unsigned short *);
};
struct StackState {
    // 16 bytes of the thread block come before the compiler's state in this build.
    char field_0[0x850];
    tagMDOPTIONS *module;          // 0x850
    char field_854[0x98a0 - 0x854];
    int column;                    // 0x98a0: current output column
    tagListFuncTable *funcTable;   // 0x98a4
};
#pragma pack(pop)
extern __declspec(thread) StackState tls_0;

extern int g_103e7f64;              // Listing
extern unsigned char g_103e78df;    // chMdComment
extern char g_10028320[];          // BOM format
extern char g_10028324[];          // version format
extern const char COMPILER_VERSION[];
extern const char szNewline[];

void LiInit();
void LiStartComment();
int __cdecl LiPrint(const char *, ...);

// @ 0x100fbdb0 open 78%
void __fastcall LiModuleBegin(unsigned short *name)
{
    char bom[4];
    bom[0] = (char)0xef;
    bom[1] = (char)0xbb;
    bom[2] = (char)0xbf;
    bom[3] = 0;
    if (!(tls_0.module->flags & 1))
        return;
    g_103e7f64 = 1;
    LiInit();
    g_103e78df = ';';
    if (tls_0.module != 0 && (tls_0.module->flags & 0x40)) {
        LiPrint(g_10028320, bom);
        LiStartComment();
        LiPrint(g_10028324, COMPILER_VERSION);
        tls_0.column = 0;
        LiPrint(szNewline);
        tls_0.column = 0;
        LiPrint(szNewline);
        tls_0.funcTable->ModuleBegin(name);
    }
}
