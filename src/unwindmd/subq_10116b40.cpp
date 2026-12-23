// @ 0x10116b40 open 84% frame: the original aligns the frame (and esp,-8; sub esp,0x14) and keeps its locals esp-relative; this build has a plain 0x10 frame. Forcing frame:align=on reproduces the prologue but the rest still differs (the parent-walk loop is out of line in the original, and register allocation differs).
// build: /Ob1
#include "tuple.h"

struct tagSYMBOL;
struct tagSEGDSCR;
struct tagFUNCLOC;
struct tagSYMTAB { int field_0; };

struct tagWRAPRGN {
    void *sym;                  // 0x00
    void *unwindSym;            // 0x04
    tagSEGDSCR *segment;        // 0x08
    int id;                     // 0x0c
    tagWRAPRGN *parent;         // 0x10
    void *children;             // 0x14
    void *field_18;             // 0x18
    tagFUNCLOC *start;          // 0x1c
    tagFUNCLOC *end;            // 0x20
};

struct tagFUNCLOC {
    Tuple *tuple;               // 0x00
    int field_4;                // 0x04
    int field_8;                // 0x08
    int segment;                // 0x0c
    int field_10;               // 0x10
};

struct tagSEGDSCR {
    tagSYMBOL **primary;        // 0x00
    tagSYMBOL *symbol;          // 0x04
    tagFUNCLOC *base;           // 0x08
};

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;                // 0x00
    const char *name;           // 0x04
    tagSYMBOL *mod;             // 0x08
    tagSYMBOL *segment;         // 0x0c
    char field_10[0x27];
    Tuple *field_37;            // 0x37
    char field_3b[0x1f];
    tagSYMBOL *field_5a;        // 0x5a
};
#pragma pack(pop)

struct tagFUNC {
    tagSYMBOL *sym;             // 0x00
    char field_4[4];
    void *field_8;              // 0x08
};

class ValidateNoWorkerWrite;
template <class V, class Policy> class AccessControlled { public: V value; };
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void __fastcall AssociateInitSymbol(tagSYMBOL *);
};

enum tagMEMPOOL { MEMPOOL_0 = 0, MEMPOOL_4 = 4 };
enum PutSymFlags { PUTSYM_2 = 2 };

extern char Symtab0[];
extern const char *g_1001b4b8;
extern "C" unsigned long __readfsdword(unsigned long);
extern int tls_index;

int __fastcall UWIsSepSeg(tagSEGDSCR *segment);
int __fastcall UWGetSegNum(tagSEGDSCR *s);
tagFUNCLOC *__fastcall UWGetFuncLoc(Tuple *t);
tagSYMBOL *__fastcall newnametabwithname(char *name, tagSYMTAB *tab, int, unsigned, int,
                                         tagMEMPOOL, int, unsigned long, char, int, int);
void __fastcall RgnMdMakeSymName(tagSYMBOL *, const char *, const char *, int);
void __fastcall SsrChangeAlignment(tagSYMBOL *, unsigned char);
tagSYMBOL *__fastcall putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);

static __forceinline tagSYMTAB *GetTlsSymtab()
{
    return *(tagSYMTAB **)((char *)((void **)__readfsdword(0x2c))[tls_index] + 0xf704);
}

void __fastcall UWBuildPDataRecord(tagFUNC *func, tagWRAPRGN *rgn)
{
    tagWRAPRGN *p = rgn;
    int segnum = 0;
    for (tagWRAPRGN *q = rgn->parent; q; q = q->parent) {
        if (q->segment != p->segment)
            break;
        p = q;
    }
    if (p != rgn)
        segnum = rgn->id;
    tagSEGDSCR *seg = p->segment;
    tagSYMBOL *sym = seg->symbol;
    int sep = UWIsSepSeg(seg);
    rgn->field_18 = sym;
    if (sep) {
        if (p == rgn) {
            segnum = UWGetSegNum(seg);
            if (!rgn->start)
                rgn->start = UWGetFuncLoc(Tuple::FindNextInstr(sym->field_37));
        }
    } else if (p == rgn) {
        segnum = 0;
        if (!rgn->start) {
            Tuple *t = *(Tuple **)(*(char **)func->field_8 + 0x1c);
            rgn->start = UWGetFuncLoc(Tuple::FindNextInstr(t));
        }
    }
    if (!rgn->end)
        p->end = seg->base;
    bool defer = SymbolEmission::DeferSymbolEmission.value;
    tagMEMPOOL pool = defer ? MEMPOOL_4 : MEMPOOL_0;
    tagSYMTAB *tab = defer ? (tagSYMTAB *)Symtab0 : GetTlsSymtab();
    tagSYMBOL *newSym = newnametabwithname(0, tab, 6, 0xc, 4, pool, 4, 0x80, 0, 0, 0);
    RgnMdMakeSymName(newSym, g_1001b4b8, func->sym->name, segnum);
    int align = 0;
    for (unsigned m = 2; m != 0; m >>= 1)
        align++;
    SsrChangeAlignment(newSym, (unsigned char)align);
    newSym->segment = sym->segment->field_5a;
    SymbolEmission::AssociateInitSymbol(newSym);
    if (SymbolEmission::DeferSymbolEmission.value)
        putsym((tagSYMTAB *)Symtab0, newSym, PUTSYM_2);
    else
        putsym(GetTlsSymtab(), newSym, PUTSYM_2);
    *(void **)rgn = newSym;
}


