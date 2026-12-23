// Functions of mod.obj, lg.obj and p2symtab.obj (batch 147).

// ---- mod.obj ----

struct tagMOD;
struct tagILMAP {
    char *cursor;                       // 0x08
    char *start;                        // 0x0c
    unsigned size;                      // 0x10
};

// An entry of the list of opened PCH files.
struct tagPCHFILELIST {
    tagPCHFILELIST *next;               // 0x00
    unsigned short *name;               // 0x04
    tagILMAP map;                       // 0x08
    unsigned short *path;               // 0x14
    int field_18;                       // 0x18
    tagMOD *module;                     // 0x1c
    unsigned short *field_20;           // 0x20
    char *signature;                    // 0x24
};

// The module of the current thread, at thread offset 0x850. The gaps are
// fields these functions do not use.
struct tagMOD {
    char field_0[8];
    unsigned short *name;               // 0x08
    char field_c[0x2a4];
    tagPCHFILELIST *pch;                // 0x2b0
    char field_2b4[0xd4];
    unsigned char flags388;             // 0x388
    char field_389[0xf];
    unsigned char flags398;             // 0x398
};

class rwlock;
extern rwlock *global_symtab_lock;
template <class T, rwlock *&Lock> class LockedAccess {
public:
    T ptr;
};
extern LockedAccess<tagPCHFILELIST *, global_symtab_lock> PchList;  // ?PchList@@3V...

class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

extern __declspec(thread) tagMOD *tls_850;

void *p2malloc(unsigned size);
unsigned short *p2wcsdup(const unsigned short *s);
tagILMAP *ModMapPch(tagPCHFILELIST *pch);
int ModPchMatches(unsigned short *name, char *signature, tagPCHFILELIST *pch);
void __cdecl warning(unsigned location, int code, ...);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void *dest, unsigned destSize, const void *src,
                                                      unsigned srcSize);

// @ 0x101b13d0 open 83% layout: the profile's block order is not reproduced (the list loop is rotated and the 0x40 path is inline, not cold), and the cold block picks other registers
void __fastcall ModOpenPch(unsigned short *name, char *signature)
{
    tagPCHFILELIST *pch;
    for (pch = PchList.ptr; pch; pch = pch->next) {
        if (!ModPchMatches(name, signature, pch))
            continue;
        tls_850->pch = pch;
        if (tls_850->flags388 & 0x40) {
            if (!pch->module) {
                pch->module = tls_850;
            } else {
                tagMOD *mod = tls_850;
                warning(1, 0x2d7, name, mod->name,
                        pch->field_20 ? pch->field_20 : pch->module->name);
            }
        }
        return;
    }
    pch = (tagPCHFILELIST *)p2malloc(sizeof(tagPCHFILELIST));
    pch->name = pch->path = p2wcsdup(name);
    pch->next = 0;
    pch->module = 0;
    pch->field_20 = 0;
    pch->signature = 0;
    pch->field_18 = 0;
    pch->map.cursor = 0;
    pch->map.start = 0;
    pch->map.size = 0;
    tls_850->pch = pch;
    if (!Ltcg.value)
        ModMapPch(pch);
    if (tls_850->flags388 & 0x40) {
        pch->module = tls_850;
        pch->field_20 = p2wcsdup(tls_850->name);
    }
    if (signature) {
        pch->signature = (char *)p2malloc(8);
        memcpy_s(pch->signature, 8, signature, 8);
    }
    pch->next = PchList.ptr;
    PchList.ptr = pch;
}

// ---- lg.obj ----

struct tagFUNC;
struct tagARC;
struct tagLOOP;

// A tuple: one instruction of a block's list.
struct Tuple {
    char field_0[4];
    Tuple *next;                        // 0x04
    unsigned opcode;                    // 0x08
    unsigned char kind;                 // 0x0c
    char field_d[0x18 - 0xd];
    Tuple *prev;                        // 0x18
    char field_1c[0x3c - 0x1c];
    int field_3c;                       // 0x3c

    static Tuple *__fastcall FindPrevInstrBB(Tuple *t);
};

struct tagBLOCK {
    tagBLOCK *next;                     // 0x00
    tagBLOCK *prev;                     // 0x04
    tagARC *incoming;                   // 0x08
    tagARC *outgoing;                   // 0x0c
    char field_10[0xc];
    Tuple *first;                       // 0x1c
    Tuple *last;                        // 0x20
    char field_24[0x88];
    tagLOOP *loop;                      // 0xac
};

struct tagARC {
    tagARC *nextOutgoing;               // 0x00
    tagARC *nextIncoming;               // 0x04
    tagBLOCK *source;                   // 0x08
    tagBLOCK *destination;              // 0x0c
};

struct tagLOOP {
    tagLOOP *next;                      // 0x00
    tagLOOP *nested;                    // 0x04
    tagLOOP *parent;                    // 0x08
    char field_c[8];
    tagBLOCK *header;                   // 0x14
    tagBLOCK *latch;                    // 0x18
};

enum { TK_BRANCH = 0x11 };

void FgTakenNotTaken(tagBLOCK *block, tagARC **taken, tagARC **notTaken);
tagBLOCK *FgJumpInvert(tagBLOCK *block, tagFUNC *func);

static __forceinline int IsUncondBranch(Tuple *t)
{
    if (t->field_3c != 0 || t->opcode == 0x54d)
        return 0;
    unsigned op = t->opcode;
    if (op <= 0x5bb)
        return 1;
    if (op >= 0x71d)
        return 1;
    if (op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
        return 1;
    return 0;
}

// @ 0x10102a90 open 89% regalloc: func is spilled where the original keeps it in ebx (whole-program link), and the profile's block order is missing
int __fastcall LgUsefulZtripTest(tagFUNC *func, tagLOOP *loop, tagBLOCK *head, tagBLOCK *tail)
{
    if (Tuple::FindPrevInstrBB(tail->last->prev))
        return 1;
    if (tail == head->next) {
        tail->loop = loop->parent;
        loop->latch = head;
        FgJumpInvert(head, func);
        return 0;
    }
    tagBLOCK *block = head->next;
    for (; block != tail; block = block->next) {
        Tuple *branch = block->last->prev;
        if (branch->kind == TK_BRANCH && IsUncondBranch(branch) && Tuple::FindPrevInstrBB(branch))
            break;
    }
    if (block == tail)
        return 0;
    Tuple *prev = tail->first->prev;
    if (prev->kind != TK_BRANCH || IsUncondBranch(prev))
        return 1;
    tagARC *taken, *notTaken;
    FgTakenNotTaken(tail->prev, &taken, &notTaken);
    return taken->destination->loop != tail->loop->parent;
}

// ---- p2symtab.obj ----

#include <string.h>

extern __declspec(thread) char tls_1858[0x1020];    // the undecorated name being built
extern __declspec(thread) char tls_2878[0x1020];    // the adjustor thunk's name

extern const unsigned short g_10018870[];
void assert(const unsigned short *expr, int line);
void *__cdecl undname_getmem(unsigned size);
void __cdecl undname_freemem(void *memory);
extern "C" __declspec(dllimport) char *__cdecl __unDName(char *outputString, const char *name,
    int maxStringLength, void *(__cdecl *pAlloc)(unsigned), void (__cdecl *pFree)(void *),
    unsigned short disableFlags);
#pragma intrinsic(strlen)

// The undecorated name, with an adjustor thunk turned into a "[thunk]:" name.
// @ 0x10119490 open 72% regalloc: the frame has four slots where the original keeps out and found in registers (whole-program link), and its block order differs
char *__fastcall cxx_undname_aux(char *name, int noAccess, int nameOnly)
{
    char *found = 0;
    char *out = tls_1858;
    int size = 0x1020;
    if (!noAccess) {
        if (nameOnly) {
            __unDName(out, name, size, undname_getmem, undname_freemem, 0);
            found = strstr(out, "`adjustor");
            if (found) {
                char *quote = strchr(out, '\'');
                if (!quote)
                    assert(g_10018870, 0xb42);
                quote[1] = 0;
                if (strlen(found) >= size)
                    assert(g_10018870, 0xb46);
                strcpy_s(tls_2878, size, found);
                strcpy_s(out, size, "[thunk]:");
                out += 8;
                size -= 8;
                found = tls_2878;
            }
        }
        __unDName(out, name, size, undname_getmem, undname_freemem, 0x1000 | 0x800);
        if (found) {
            if (strlen(tls_1858) + strlen(found) > 0x101e)
                assert(g_10018870, 0xb5b);
            strcat_s(tls_1858, 0x1020, found);
        }
    } else {
        __unDName(out, name, size, undname_getmem, undname_freemem, 0x80 | 0x800);
    }
    return tls_1858;
}
