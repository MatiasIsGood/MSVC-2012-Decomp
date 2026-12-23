// @ 0x1007c220 open 35% other: only the value-table skeleton is reconstructed (the 2005 source's shape); the original's inlined leaf tests (RegAttrib, NoCodeGenPass, symbol chains for the entry formals and dst leaves) are much bigger and are not reproduced yet. The prologue also differs: this build reaches TLS via __tls_array (fs:[0]) where the original uses fs:[0x2c], and the original's push ecx frame word is unused (frame pad).
#include "tuple.h"
// build: /Ob1

struct tagFUNC;
struct tagSYM;
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;              // 0x1c
};
struct tagGRAPH {
    tagBLOCK *first;           // 0x00
};
struct tagFGRAPH {
    tagGRAPH g;                // 0x00
};
struct tagFUNC {
    char field_0[8];
    tagFGRAPH *fg;             // 0x08
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;        // 0x08
    char field_9[0x17];
    unsigned long field_20;    // 0x20
};

struct tagVAL {
    int field_0;               // 0x00
    unsigned refs;             // 0x04
    Tuple *def;                // 0x08
};
struct VTABLE {
    tagVAL *entries;           // 0x00
};

extern __declspec(thread) VTABLE tls_ed0c;   // the value table
extern __declspec(thread) volatile int tls_114c8;
extern unsigned char RegAttrib[];
extern char VT_value;
class ValidateNoWorkerWrite;
template<class V, class P> class AccessControlled { public: V value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

void __fastcall VtInit(VTABLE *);

enum { TK_ENTRY = 0x17, LGO_REFKINDS = 6 };

static __forceinline bool TrackedLeaf(Tuple *l)
{
    unsigned bit = 1u << l->kind;
    if (!(bit & LGO_REFKINDS))
        return false;
    if (l->kind == 1) {
        tagSYM *r = (tagSYM *)l->field_28;
        if (r && r->kind == 1 && (RegAttrib[r->field_20 * 4] & 4))
            return false;
    }
    return true;
}

// Builds the value table: for every instruction, counts each source leaf's uses and
// remembers each destination leaf's defining instruction.
void __fastcall LgoInitValueTable(tagFUNC *f)
{
    VtInit(&tls_ed0c);
    for (Tuple *t = ((tagBLOCK *)f->fg->g.first)->first; t; t = t->next) {
        if (t->kind == TK_ENTRY) {
            for (Tuple *l = (Tuple *)t->field_2c; l; l = l->next)
                if (TrackedLeaf(l))
                    tls_ed0c.entries[l->field_14 >> 2].def = t;
        } else if ((t->flags & 1) && t->kind != 0x15) {
            for (Tuple *l = t->src; l; l = l->next) {
                if (TrackedLeaf(l) && !(l->field_14 & 3) && l->ud_link) {
                    unsigned vn = *(unsigned *)((char *)l->ud_link + 0x14);
                    l->field_14 = vn & ~3u;
                    tls_ed0c.entries[vn >> 2].refs++;
                }
            }
            for (Tuple *l = t->dst; l; l = l->next)
                if (TrackedLeaf(l))
                    tls_ed0c.entries[l->field_14 >> 2].def = t;
        }
    }
}


