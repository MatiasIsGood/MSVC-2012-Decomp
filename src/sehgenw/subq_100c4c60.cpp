// Numbers the try nesting and gives every catch its marker tuples; then sizes the per-depth tables.
// build: /GS
#include <malloc.h>

class Tuple;
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
extern TupleType g_103fa150;

struct EHaux {
    char field_0[0x14];
    int depth;                  // 0x14
};

class Tuple {
public:
    char field_0[4];
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    char field_c[0x14];
    unsigned short line;        // 0x20
    char field_22[2];
    unsigned char mark;         // 0x24
    char field_25[0x17];
    EHaux *aux;                 // 0x3c
    static Tuple *MakeExcept(unsigned long opcode, TupleType type);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
};

struct tagBLOCK { char field_0[0x1c]; Tuple *first; };
struct tagGRAPH { tagBLOCK *first; };
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;            // 0x08
    char field_c[0x3c];
    int baseLine;               // 0x48
};

struct TRYSTK {
    Tuple *tuple;               // 0x00
    Tuple *catchT;              // 0x04
    TRYSTK *next;               // 0x08
    int field_c;                // 0x0c
};

extern __declspec(thread) int tls_1297c;    // MaxDepth
extern __declspec(thread) int tls_12984;    // FInitialized
extern __declspec(thread) int tls_dcb0;     // LineNumber
extern __declspec(thread) int tls_dcbc;     // LineOffset
extern __declspec(thread) Tuple **tls_dce4; // SymRethrow
extern __declspec(thread) Tuple **tls_dce8; // SymStorage
extern __declspec(thread) Tuple **tls_dcec; // SymExCode
char *getmem(unsigned pool, unsigned size);
void __fastcall WvmEHTransformCatch(Tuple *catchT, Tuple *end, Tuple *t, int depth);

#define EH_FIRST(f) ((f)->graph->first->first)
#define T_MARK(t)   ((t)->mark)
#define T_AUX_DEPTH(t) ((t)->aux->depth)

// The line number of a tuple becomes the current line, when it has one.
static __forceinline void LineFrom(tagFUNC *f, Tuple *t)
{
    tls_dcbc = t->line;
    if (t->line)
        tls_dcb0 = f->baseLine + t->line;
}

// @ 0x100c4c60 open 85% regalloc: profile-compiled; frame is 4 bytes larger (cur/nc not joined into one slot, f spills one slot lower), the EH list loop is rotated, the cold blocks are inline, and the 2012 _alloca calls __alloca_probe where the original calls __chkstk
void __fastcall ComEHTryCatchFinallyTransform(tagFUNC *f)
{
    TRYSTK *cur = 0;
    TRYSTK *freeStk = 0;
    int depth = 0;

    tls_1297c = 0;
    for (Tuple *t = EH_FIRST(f); t; t = t->next)
        T_MARK(t) = 0;
    for (Tuple *t = EH_FIRST(f); t; t = t->next) {
        TRYSTK *nc = cur;
        if (T_MARK(t) == 0) {
            switch (t->opcode) {
            case 0x57d:         // OPEHTRY
                if (freeStk == 0)
                    nc = (TRYSTK *)_alloca(sizeof(TRYSTK));
                else {
                    nc = freeStk;
                    freeStk = freeStk->next;
                }
                nc->next = cur;
                nc->tuple = t;
                nc->catchT = 0;
                depth++;
                T_AUX_DEPTH(t) = depth;
                break;
            case 0x57e:         // OPCATCH
                if (cur->catchT)
                    WvmEHTransformCatch(cur->catchT, 0, t, depth);
                cur->catchT = t;
                break;
            case 0x57f:         // OPEHENDTRY
                if (cur->catchT)
                    WvmEHTransformCatch(cur->catchT, 0, t, depth);
                nc = cur->next;
                cur->next = freeStk;
                depth--;
                freeStk = cur;
                break;
            case 0x586:         // OPEHFINALLY
            case 0x58b:         // OPEHFAULT
                if (cur->catchT) {
                    Tuple *n;
                    WvmEHTransformCatch(cur->catchT, 0, t, depth);
                    LineFrom(f, t);
                    n = Tuple::MakeExcept(0x57f, g_103fa150);
                    n->aux = (EHaux *)getmem(0, 0x1c);
                    Tuple::InsertBefore(t, n);
                    LineFrom(f, cur->tuple);
                    n = Tuple::MakeExcept(0x57d, g_103fa150);
                    n->aux = (EHaux *)getmem(0, 0x1c);
                    n->aux->depth = cur->tuple->aux->depth;
                    Tuple::InsertAfter(cur->tuple, n);
                    cur->catchT = 0;
                }
                break;
            }
        }
        cur = nc;
    }
    tls_12984 = 0;
    if (tls_1297c == 0) {
        tls_dcec = 0;
        tls_dce8 = 0;
        tls_dce4 = 0;
    } else {
        tls_dce4 = (Tuple **)getmem(0, tls_1297c * 4);
        tls_dce8 = (Tuple **)getmem(0, tls_1297c * 4);
        tls_dcec = (Tuple **)getmem(0, tls_1297c * 4);
    }
}
