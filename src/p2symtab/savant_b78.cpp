// ---------------------------------------------------------------------------
// SsrAddInitializerSyms (p2symtab.obj): adds a symbol to the module's list of
// initializer symbols, keeping the ones with an initializer first.
struct tagSYMLIST;
struct tagSYMBOL;
struct tagMOD;

struct tagSYMLIST {
    tagSYMLIST *next;      // 0x00
    tagSYMBOL *symbol;     // 0x04
};

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;        // 0x00
    char *name;             // 0x04
    tagMOD *module;         // 0x08
    unsigned field_c;       // 0x0c
    char field_10[0x10];     // 0x10
    unsigned flags;         // 0x20
    char field_24[0x10];     // 0x24
    unsigned char field_34; // 0x34
    char field_35[0x27];    // 0x35
    unsigned char field_5c; // 0x5c
    char field_5d[0x45];    // 0x5d
    unsigned long field_a2; // 0xa2
};
#pragma pack(pop)

struct tagMOD {
    char field_0[0x24];
    tagSYMLIST *initlist;   // 0x24
};

extern int tls_index;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) tagSYMLIST *tls_3b8;

template <class T> T *MscListNew(int pool, T **freeList);
template <class T> T *MscListGetTail(T *list);
tagSYMBOL *SsrInitGetFirstSymbolic(tagSYMBOL *sym);
tagSYMBOL *SsrAddInitializerSeg(tagSYMBOL *sym);
