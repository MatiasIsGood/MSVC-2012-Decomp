// build: ltcg
// Enumerates the external files this compile depends on (PCHs, PDBs, the pogo
// database, the symbol store and comment records) as { dword kind; wchar name[] }
// records; with a null buffer only the size in wchars is returned.
#include <intrin.h>
struct PCHFILELIST {
    PCHFILELIST *next;    // 0x00
    unsigned short *name; // 0x04
};
struct COMMENT {
    COMMENT *next;        // 0x00
    int kind;             // 0x04
    char *text;           // 0x08
};
struct tagMOD {
    char field_0[0x2f4];
    char field_2f4[0xa4];
    unsigned char flags_398;  // 0x398
};
struct TLS {
    char field_0[0x850];
    tagMOD *module;       // 0x850
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern PCHFILELIST *PchList;
extern PCHFILELIST *PdbList;
extern COMMENT *Comment_list;
extern unsigned short *PogoFilename;
extern int tls_index;

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned, unsigned long, const char *, int, unsigned short *, int);
extern "C" __declspec(dllimport) int __cdecl wcscpy_s(unsigned short *, unsigned, const unsigned short *);
static __forceinline unsigned WcsLen(const unsigned short *s) { const unsigned short *p = s; while (*p) ++p; return (unsigned)(p - s); }
static __forceinline unsigned StrLen(const char *s) { const char *p = s; while (*p) ++p; return (unsigned)(p - s); }
int __fastcall IMetaGetSymbolStoreFileName(tagMOD *scope, unsigned short *out, int *len);

// @ 0x10194800 open 72% layout: the PchList and PdbList record loops are merged in the original (shared body, kind differs) and its block order is profiled; register roles differ
unsigned long __fastcall ModEnumerateExternalFilenames(unsigned short *buf, unsigned size)
{
    unsigned *rec = (unsigned *)buf;
    unsigned long total = 0;
    PCHFILELIST *p;
    COMMENT *c;
    for (p = PchList; p; p = p->next) {
        if (rec != 0) {
            *rec = 0;
            rec++;
            size -= 2;
            wcscpy_s((unsigned short *)rec, size, p->name);
            rec = (unsigned *)((char *)rec + WcsLen(p->name) * 2 + 2);
            size += -1 - WcsLen(p->name);
        } else {
            total += WcsLen(p->name) + 3;
        }
    }
    for (p = PdbList; p; p = p->next) {
        if (rec != 0) {
            *rec = 2;
            rec++;
            size -= 2;
            wcscpy_s((unsigned short *)rec, size, p->name);
            rec = (unsigned *)((char *)rec + WcsLen(p->name) * 2 + 2);
            size += -1 - WcsLen(p->name);
        } else {
            total += WcsLen(p->name) + 3;
        }
    }
    if (PogoMasterFlag.value == 2) {
        if (rec != 0) {
            *rec = 1;
            size -= 2;
            rec++;
            wcscpy_s((unsigned short *)rec, size, PogoFilename);
            rec = (unsigned *)((char *)rec + WcsLen(PogoFilename) * 2 + 2);
        } else {
            total += WcsLen(PogoFilename) + 3;
        }
    }
    TLS *tls = (TLS *)((char *)((void **)__readfsdword(0x2c))[tls_index]);
    if (tls->module != 0) {
        int len = 0;
        unsigned short *out = rec != 0 ? (unsigned short *)(rec + 1) : 0;
        if (IMetaGetSymbolStoreFileName(tls->module, out, &len) != 0) {
            if (rec != 0) {
                *rec = 2;
                rec = (unsigned *)((char *)rec + len * 2 + 4);
            } else {
                total += len + 2;
            }
        }
    }
    for (c = Comment_list; c; c = c->next) {
        if (c->kind == 0xd) {
            int n = (int)StrLen(c->text);
            if (rec != 0) {
                *rec = 3;
                rec++;
                MultiByteToWideChar(0xfde9, 0, c->text, -1, (unsigned short *)rec, n + 1);
                rec = (unsigned *)((char *)rec + n * 2 + 2);
            } else {
                total += n + 3;
            }
        }
    }
    return total;
}
