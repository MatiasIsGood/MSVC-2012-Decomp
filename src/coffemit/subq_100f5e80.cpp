// build: /GS
// Writes the object file: section data, symbol table, file header, section headers, string table.
#include <stdio.h>

#define SEEK_SET 0
#define SEEK_END 2

struct tagIFILE {
    int field_0;
    unsigned size;
    tagIFILE *rest;
    int field_c;
    void *state;
};
struct tagSYMBOL;
struct tagSTRINGTABLEITEM;
struct tagCOFF_SYM;
struct tagCOFF_VIRTSECT;
struct tagCOFF_PHYSSECT {
    int field_0;
    tagCOFF_VIRTSECT *section;
    int field_8;
    tagIFILE *file;             // +0xc
    unsigned size;             // +0x10
    int relocCount;
    int lineCount;
    unsigned position;
    unsigned relocPosition;
    int field_24;
    unsigned short flags;
    unsigned short field_2a;
    int relocs;
};
struct tagCOFF_VIRTSECT {
    tagCOFF_PHYSSECT *section;  // +0
    char *name;                // +4
    unsigned long flags;       // +8
    char pad_c[4];
    unsigned index;
    unsigned short flags_14;    // +0x14
    unsigned char byte_16;
    char pad_17;
    long field_18;
    unsigned field_1c;
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
template <int Pool, class T> class BTree {
    void *root;
    unsigned count;
    int field_8;
    unsigned height;
    unsigned leafSize, nodeSize;
    unsigned leafBits, nodeBits;
public:
    unsigned limit;
    char field_24[12];
    struct BNodeStack {
        BNodeStack *next;
        void *node;
        unsigned index;
    };
    T *Foreach(bool restart);
    void Walk(void (*visit)(T *));
};

extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, Fcvtcil, ECoff, FWvmSafe;
extern unsigned g_103e6fc4;                     // reserved section count
extern long g_103e6fc0;                         // object start
extern FILE *g_103e6fa8;
extern BTree<10, tagCOFF_VIRTSECT> *g_103e6fdc;
extern BTree<10, tagCOFF_PHYSSECT> *g_103e6fe0;
extern BTree<10, tagCOFF_SYM> *g_103e6fe4;
extern BTree<10, tagSTRINGTABLEITEM> *g_103e6fcc;
extern unsigned long g_103e6fd0;                // next string table offset
extern tagIFILE *g_103e6fc8;
extern unsigned long (*g_103e6fbc)();           // time handler
extern void (__fastcall *g_103e6fb8)(int, const unsigned short *, int);
extern int g_103e7760;
extern unsigned short g_103e6fa0;
extern const unsigned short g_10016404[];
extern const unsigned short g_10016428[];
extern const unsigned short g_100163bc[];
extern const int g_100015d4[];

extern "C" __declspec(dllimport) int __cdecl fseek(FILE *, long, int);
extern "C" __declspec(dllimport) long __cdecl ftell(FILE *);
extern "C" __declspec(dllimport) unsigned __cdecl fwrite(const void *, unsigned, unsigned, FILE *);
extern "C" __declspec(dllimport) int __cdecl memcmp(const void *, const void *, unsigned);
extern "C" __declspec(dllimport) void __cdecl free(void *);
extern int security_cookie;
extern "C" void __cdecl security_check_cookie(int);
__declspec(noreturn) void __cdecl fatal(int, ...);
void __fastcall CoffSetSectionTableSize(unsigned short);
void __fastcall CoffCheckNumberOfSections(long);
void __fastcall FlushSection(tagCOFF_VIRTSECT *);
void IfileWrite(tagIFILE *);
void SymbolWrite(tagCOFF_SYM *);
void SectionWrite(tagCOFF_PHYSSECT *);
void StringWrite(tagSTRINGTABLEITEM *);

struct COFF_FILEHDR {
    unsigned short machine;     // +0
    unsigned short nsections;   // +2
    unsigned long time;         // +4
    unsigned long symptr;       // +8
    unsigned long nsyms;        // +0xc
    unsigned short optsize;     // +0x10
    unsigned short chars;       // +0x12
};
struct COFF_BIGHDR {
    unsigned short machine;     // +0
    unsigned short nsections;   // +2
    unsigned long time;         // +4
    unsigned long classid[4];   // +8
    unsigned long metaOff;      // +0x18
    unsigned long metaSize;     // +0x1c
    unsigned long flags;        // +0x20
    unsigned short sig1;        // +0x24
    unsigned short sig2;        // +0x26
    unsigned short version;     // +0x28
    unsigned short pad;
    unsigned long sizeOfData;   // +0x2c
    unsigned long nsyms;        // +0x30
    unsigned long symptr;       // +0x34
};

// @ 0x100f5e80 open 67%
void __fastcall CoffTerm(void)
{
    COFF_FILEHDR fh;
    COFF_BIGHDR bh;
    tagCOFF_VIRTSECT *v;
    int isMeta;
    long metaOff = 0;
    unsigned metaSize = 0;
    int nsect;
    size_t n;

    if (!g_103e6fc4)
        CoffSetSectionTableSize(0);
    if (fseek(g_103e6fa8, g_103e6fc4 * 0x28 + (ECoff.value ? 0x38 : 0x14) + g_103e6fc0, SEEK_SET) != 0)
        fatal(0x25, "");
    g_103e6fdc->Foreach(true);
    while ((v = g_103e6fdc->Foreach(false)) != 0) {
        if ((v->flags_14 & 1) && !(v->flags_14 & 4)) {
            isMeta = 0;
            if (v->flags & 0x200) {
                if (memcmp(v->name, ".cormeta", 9) == 0) {
                    isMeta = 1;
                    metaOff = ftell(g_103e6fa8);
                }
            }
            FlushSection(v);
            if (isMeta)
                metaSize = v->section->size;
        }
        tagCOFF_PHYSSECT *phys = v->section;
        tagIFILE *file = phys ? phys->file : 0;
        if (file) {
            tagIFILE *first = (tagIFILE *)file->field_0;
            if (first) {
                tagIFILE *p = (tagIFILE *)first->field_0;
                if (p) {
                    for (;;) {
                        free((void *)p->field_c);
                        if (p == first)
                            break;
                        p = (tagIFILE *)p->field_0;
                    }
                }
            }
        }
    }
    nsect = g_103e6fe0->limit;
    if (!ECoff.value) {
        fh.machine = g_103e6fa0;
        fh.nsections = (unsigned short)nsect;
    } else {
        bh.machine = g_103e6fa0;
        bh.nsections = nsect;
    }
    if (!Ltcg.value || Fcvtcil.value)
        CoffCheckNumberOfSections(nsect);
    if (!ECoff.value) {
        fh.time = g_103e6fbc();
        fh.optsize = 0;
        fh.chars = 0;
        fh.nsyms = g_103e6fe4->limit;
        fh.symptr = ftell(g_103e6fa8) - g_103e6fc0;
    } else {
        int flags = g_103e7760;
        bh.time = g_103e6fbc();
        bh.classid[0] = g_100015d4[0];
        bh.classid[1] = g_100015d4[1];
        bh.classid[2] = g_100015d4[2];
        bh.classid[3] = g_100015d4[3];
        bh.metaOff = metaOff;
        bh.metaSize = metaSize;
        unsigned fl = ((flags >> 1) & 1) | ((flags & 1) << 1);
        if ((flags & 8) && flags >= 0)
            fl |= 8;
        if (FWvmSafe.value)
            fl |= 4;
        bh.flags = fl;
        bh.sig1 = 0;
        bh.sig2 = 0xffff;
        bh.version = 2;
        bh.sizeOfData = 0;
        bh.nsyms = g_103e6fe4->limit;
        bh.symptr = ftell(g_103e6fa8) - g_103e6fc0;
    }
    g_103e6fd0 = 4;
    g_103e6fe4->Walk(SymbolWrite);
    if (fseek(g_103e6fa8, g_103e6fc0, SEEK_SET) != 0)
        fatal(0x25, "");
    n = fwrite(ECoff.value ? (void *)&bh : (void *)&fh, ECoff.value ? 56 : 20, 1, g_103e6fa8);
    if (n != 1)
        g_103e6fb8(14, g_10016428, 0x2af);
    ftell(g_103e6fa8);
    g_103e6fe0->Walk(SectionWrite);
    if (fseek(g_103e6fa8, 0, SEEK_END) != 0)
        fatal(0x25, "");
    n = fwrite(&g_103e6fd0, 4, 1, g_103e6fa8);
    if (n != 1)
        g_103e6fb8(14, g_10016428, 0x2c0);
    g_103e6fcc->Walk(StringWrite);
    if (g_103e6fc8) {
        if (fseek(g_103e6fa8, 0, SEEK_END) != 0)
            fatal(0x25, "");
        IfileWrite(g_103e6fc8);
    }
}
