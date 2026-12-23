// misc.obj, mod.obj and ptinl.obj: the initializer-record builders of the
// MSIL back end, the IL map lookup and the assertion propagation of the
// bottom-up inliner.
// build: /EHs-c-
#include <string.h>
#include "tuple.h"
#include "real_constant.h"

struct tagMOD;
struct tagSYMBOL;

enum INIT_TYPE { INIT_NONE = 0, INIT_RECORD = 1, INIT_SYMBOLIC = 2 };

// A symbolic initializer record: a 16-bit size, the constant value (a real or
// two words) and the element count.
#pragma pack(push, 1)
struct initil {
    int kind;               // 0x00
    initil *next;           // 0x04
    int field_8;            // 0x08
    unsigned short size;    // 0x0c
    union {
        s_realt real;       // 0x0e
        int value[3];
    };
    int count;              // 0x1a
};

// The back-end symbol tuple: its symbol at 4, its equivalence root at 0xc, a
// kind byte at 8, a chain of equivalents at 0xc/0x10 and a live range at
// 0x24 (length) and 0x28 (start).
struct tagSYM {
    unsigned bits;          // 0x00
    tagSYMBOL *symbol;      // 0x04
    unsigned char field_8;  // 0x08
    char field_9[3];
    union {
        tagSYM *root;       // 0x0c
        tagSYM *field_c;    // 0x0c: the list head
    };
    tagSYM *field_10;       // 0x10: the next entry
    char field_14[4];
    int field_18;           // 0x18
    char field_1c[4];
    unsigned long field_20; // 0x20: the bit number
    int field_24;           // 0x24: the length of the range
    union {
        long field_28;      // 0x28
        int start;          // 0x28: where the range starts
    };
};

// The front-end symbol: the module it belongs to, its flags and the list of
// initializer records it owns.
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;         // 0x08
    char field_c[0x14];
    unsigned flags;         // 0x20
    char field_24[4];
    unsigned long hash;     // 0x28
    char field_2c[0xb];
    void *field_37;         // 0x37
};

struct tagInitList {
    char field_0[4];
    initil *first;          // 0x04
};
#pragma pack(pop)

template <class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<unsigned long> L2Key;

initil *__fastcall new_init(INIT_TYPE type);
initil **__fastcall InitCreateSymbolicSubrec(initil **slot, tagSYMBOL *symbol, long offset, char field, INIT_TYPE type);
int __fastcall iltype(TupleType type);
extern "C" int __fastcall _FMrt_r4(const s_realt *src, float *out);
char *__fastcall getmem(unsigned pool, unsigned size);
tagSYMBOL *__fastcall symlook(unsigned long key, tagMOD *mod);
extern "C" unsigned long __readfsdword(unsigned long offset);
extern int tls_index;           // __tls_index: slot index into the thread-local array

// The thread's block, from the offset (8) of the first thread-local variable on.
#define TLS8 ((char *)((void **)__readfsdword(0x2c))[tls_index] + 8)

// @ 0x100f2430 open 95% frame: the double temporary sits at [ebp-8] in an 8-byte frame, the original has it at [ebp-0xc] in a 16-byte one; the loop compare has its operand order reversed
initil **__fastcall sub_100f2430(initil **pp, initil **ppUnused, Tuple *t, int size, int count)
{
    double value;
    if (size * count == 0)
        return pp;
    if (t->kind == 7) {
        *pp = new_init(INIT_RECORD);
        (*pp)->count = count;
        (*pp)->size = (unsigned short)size;
        (*pp)->field_8 = iltype(t->type);
        initil *init = *pp;
        init->value[0] = t->field_28;
        init->value[1] = t->field_2c;
        pp = &(*pp)->next;
    } else if (t->kind == 8) {
        if (((unsigned short)t->type.bits & 0xfff) == 4) {
            *pp = new_init(INIT_RECORD);
            (*pp)->count = count;
            (*pp)->size = (unsigned short)size;
            (*pp)->field_8 = iltype(t->type);
            _FMrt_r4((s_realt *)&t->field_24, (float *)&(*pp)->real);
            pp = &(*pp)->next;
        } else {
            value = *(double *)&t->field_24;
            *pp = new_init(INIT_RECORD);
            (*pp)->count = count;
            (*pp)->size = (unsigned short)size;
            (*pp)->field_8 = iltype(t->type);
            initil *init = *pp;
            init->real.value = value;
            pp = &init->next;
        }
    } else if (t->kind == 4) {
        return InitCreateSymbolicSubrec(pp, (tagSYMBOL *)t->sym, 0, (char)size, INIT_SYMBOLIC);
    } else if (t->kind == 3) {
        tagSYM *s = t->sym;
        return InitCreateSymbolicSubrec(pp, s->root->symbol, s->field_28, (char)size, INIT_SYMBOLIC);
    } else {
        tagSYMBOL *p = t->sym->symbol;
        if (!(p->flags & 0x480)) {
            *pp = new_init(INIT_RECORD);
            (*pp)->count = count;
            (*pp)->size = (unsigned short)size;
            (*pp)->value[0] = (int)getmem(5, size);
            memset((void *)(*pp)->value[0], 0, size);
            (*pp)->field_8 = 6;
            pp = &(*pp)->next;
        } else {
            initil *q = ((tagInitList *)p->field_37)->first;
            if (q) {
                char *tls = TLS8;
                do {
                    *pp = new_init((INIT_TYPE)q->kind);
                    **pp = *q;
                    if (*(tagMOD **)(tls + 0x848) != p->module
                        && ((*pp)->kind == 2 || ((*pp)->kind == 0x14 && (*pp)->field_8 < L2Key.value)))
                        (*pp)->field_8 = symlook((*pp)->field_8, p->module)->hash;
                    (*pp)->next = 0;
                    pp = &(*pp)->next;
                    q = q->next;
                } while (q);
            }
        }
    }
    return pp;
}

// ---------------------------------------------------------------------------
// ptinl.obj: propagating an assertion of a branch into its successors.
struct tagBV;
struct tagARC;
struct tagBLOCK;

struct tagARC {
    tagARC *nextOut;        // 0x00
    tagARC *nextIn;         // 0x04
    tagBLOCK *source;       // 0x08
    tagBLOCK *destination;   // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;         // 0x00
    tagBLOCK *prev;         // 0x04
    void *field_8;          // 0x08
    tagARC *outgoing;       // 0x0c
    char field_10[8];       // 0x10
    unsigned field_18;      // 0x18
    void *field_1c;         // 0x1c
};

// What a block's field_8 points at.
struct tagBlockInfo {
    char field_0[4];
    void *field_4;          // 0x04
};

// The back-end symbol of a tuple, as the inliner's assertion propagation
// reads it: a kind byte, a list of equivalent symbols and a live range.

unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall FgTakenNotTaken(tagBLOCK *block, tagARC **taken, tagARC **notTaken);
Tuple *__fastcall PtInlAssertExpr(Tuple *a, Tuple *b, unsigned char c, tagBLOCK *d);
extern const unsigned char TupCCInverse[];
extern const unsigned char TupCCReverse[];

// @ 0x1017da80 open 76% regalloc: the original keeps bv in edi and passes the block to PtInlAssertExpr straight from ecx (it knows FgTakenNotTaken leaves ecx alone); local slots and the compare-swap registers differ
void __fastcall sub_1017da80(Tuple *t, tagBV *bv, tagBLOCK *block, tagBLOCK *block2)
{
    Tuple *found;
    Tuple *use = Tuple::FindUse(t, &found);
    if (use->kind != 0x11)
        return;
    int op = use->opcode;
    if (use->field_3c == 0 && op != 0x54d
        && (op <= 0x5bb || op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af))
        return;
    if (!block->outgoing || !block->outgoing->nextOut)
        return;

    Tuple *cur = t->src;
    Tuple *other = cur->next;
    unsigned char cc = use->condition & 0x1f;
    int bit = 1;
    int swap = 0;
    for (;;) {
        if (cur->kind == 2 && cur->sym->field_18 == 0) {
            if ((bit << other->kind) & 0x180)
                break;
            if ((bit << other->kind) & 0x18)
                break;
        }
        if ((bit << cur->kind) & 0x180) {
            swap = 1;
            break;
        }
        if ((bit << cur->kind) & 0x18) {
            swap = 1;
            break;
        }
        return;
    }
    if (swap) {
        if (other->kind != 2)
            return;
        Tuple *tmp = cur;
        cur = other;
        other = tmp;
        cc = TupCCReverse[cc];
    }

    tagSYM *sym = cur->sym;
    if (SbvTestBit(bv, sym->field_20))
        return;
    if (sym->field_8 == 5) {
        for (tagSYM *p = sym->field_c; p; p = p->field_10)
            if (p == sym || (p->field_24 + p->field_28 > sym->field_28 && p->field_28 < sym->field_24 + sym->field_28))
                SbvSetBit(bv, p->field_20);
    } else if (sym->field_8 == 4 || sym->field_8 == 3 || sym->field_8 == 6) {
    } else if (SbvTestBit(bv, -2)) {
        return;
    }

    tagARC *taken, *notTaken;
    FgTakenNotTaken(block, &taken, &notTaken);
    tagBLOCK *dest = taken->destination;
    tagBLOCK *dest2 = notTaken->destination;
    if (!(dest->field_18 & 1) && (dest->field_8 == 0 || ((tagBlockInfo *)dest->field_8)->field_4 == 0))
        Tuple::InsertAfter(*(Tuple **)((char *)dest->field_1c + 4), PtInlAssertExpr(cur, other, cc, block));
    if (dest2->field_18 & 1)
        return;
    if (dest2->field_8 && ((tagBlockInfo *)dest2->field_8)->field_4)
        return;
    Tuple *expr = PtInlAssertExpr(cur, other, TupCCInverse[cc], block);
    Tuple *where = (Tuple *)dest2->field_1c;
    Tuple *after = where->next;
    if (after->kind == KIND_LABEL)
        where = after;
    Tuple::InsertAfter(where, expr);
}

// ---------------------------------------------------------------------------
// mod.obj: the IL map of an object file, mapped or promoted on demand.

struct tagMOD;
struct tagOBJMAPLIST;

struct tagILMAP {
    char *cursor;           // 0x00
    char *start;            // 0x04
    unsigned size;          // 0x08
};

struct tagFILEMAPLIST {
    tagFILEMAPLIST *next;   // 0x00
    tagFILEMAPLIST *prev;   // 0x04
    unsigned short *name;   // 0x08
    char field_c[8];        // 0x0c
    unsigned field_14;      // 0x14
    int field_18;           // 0x18
    unsigned field_1c;      // 0x1c
};

// The parallel per-object arrays: section bases, mapped views, their offsets,
// their sizes and their states.
struct tagOBJMAPLIST {
    char field_0[0xc];
    int sectionBase[8];     // 0x0c
    void *views[8];         // 0x2c
    int sectionOffset[8];   // 0x4c
    char field_6c[0x20];    // 0x6c
    unsigned sizes[8];      // 0x8c
    int states[8];          // 0xac
};

struct tagMOD {
    char field_0[0x250];
    int field_250;          // 0x250
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void *);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void *);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void *);
extern "C" __declspec(dllimport) int __stdcall UnmapViewOfFile(const void *);
extern "C" long _InterlockedDecrement(volatile long *);
#pragma intrinsic(_InterlockedDecrement)

// A reader/writer lock: a bare SRW lock, the count of the readers (negative
// while a writer holds it) and the thread that holds it for writing.
class rwlock {
    void *lock;                 // 0x0
    long count;                 // 0x4
    unsigned long owner;        // 0x8
public:
    __forceinline void AcquireExclusive()
    {
        unsigned long thread = GetCurrentThreadId();
        if (owner != thread) {
            AcquireSRWLockExclusive(&lock);
            owner = thread;
        }
        count--;
    }
    __forceinline void Release()
    {
        if (count > 0) {
            _InterlockedDecrement(&count);
            ReleaseSRWLockShared(&lock);
        } else if (++count == 0) {
            owner = 0;
            ReleaseSRWLockExclusive(&lock);
        }
    }
};
extern rwlock *global_symtab_lock;

class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    __forceinline AutoWriteLock(rwlock *l, char *, int) throw() : lock(l), held(true) { lock->AcquireExclusive(); }
    __forceinline ~AutoWriteLock() throw() { if (held) lock->Release(); }
};

template <class T, rwlock *&Lock> class LockedAccess {
public:
    T ptr;
};
extern LockedAccess<tagFILEMAPLIST *, global_symtab_lock> FileMapList;      // 0x103049e0
extern LockedAccess<tagFILEMAPLIST *, global_symtab_lock> FileMapListEnd;   // 0x103049d8

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

// The module at thread offset 0x850.
#define TLS850 (*(tagMOD **)(TLS8 + 0x848))
extern int g_103e7f9c;

unsigned roundUp(unsigned size);
void __fastcall ModRepointILPtrs(unsigned long offset);
void __fastcall LtcgPromoteObj(tagOBJMAPLIST *);
char *__fastcall LtcgMapILSection(unsigned short *name, tagOBJMAPLIST *, int index, int *size);

static __forceinline void PromoteFile(tagFILEMAPLIST *map)
{
    AutoWriteLock guard(global_symtab_lock, 0, 0);
    if (map->prev) {
        map->prev->next = map->next;
        if (map->next)
            map->next->prev = map->prev;
        else {
            FileMapListEnd.ptr = FileMapListEnd.ptr->prev;
            FileMapListEnd.ptr->next = 0;
        }
        map->next = FileMapList.ptr;
        map->prev = 0;
        FileMapList.ptr->prev = map;
        FileMapList.ptr = map;
    }
}

// @ 0x100fb1f0 open 68% frame: the original has the double-aligned frame (and esp,-8), a whole-program link decision; with the plain ebp frame the inlined lock code and register allocation differ too
tagILMAP *__fastcall sub_100fb1f0(tagILMAP *map, tagFILEMAPLIST *files, tagOBJMAPLIST *objects, int index)
{
    if (!Ltcg.value)
        return map;
    {
        AutoWriteLock guard(global_symtab_lock, 0, 0);
        if (files->field_14) {
            for (int i = 0; i < 8; i++) {
                if (objects->states[i] == i) {
                    UnmapViewOfFile(objects->views[i]);
                    g_103e7f9c -= roundUp(objects->sizes[i]);
                }
                if (objects->states[i] != -1)
                    objects->states[i] = -1;
            }
            tagMOD *mod = TLS850;
            int offset = (files->field_1c << 8) >> 8;
            if (offset != mod->field_250) {
                ModRepointILPtrs(files->field_14);
                mod->field_250 = offset;
            }
        } else {
            int size;
            if (objects->states[index] == -1) {
                char *base = LtcgMapILSection(files->name, objects, index, &size);
                map->start = base;
                map->cursor = base + (map->cursor - map->start);
                map->size = size;
            } else {
                int delta = map->cursor - map->start;
                map->start = (char *)objects->sectionBase[index];
                map->cursor = map->start + delta;
                map->size = objects->sectionOffset[index];
                LtcgPromoteObj(objects);
            }
        }
        PromoteFile(files);
    }
    return map;
}
