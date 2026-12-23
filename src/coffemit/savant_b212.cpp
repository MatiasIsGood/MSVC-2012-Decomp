// Functions from coffemit.obj, dbg.obj and rgn.obj (batch 212).
// build: /Ob2

// ---------------------------------------------------------------------------
// coffemit.obj

extern "C" long _InterlockedIncrement(volatile long *n);
extern "C" long _InterlockedDecrement(volatile long *n);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedDecrement)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void **lock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **lock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **lock);

class rwlock {
public:
    void *lock;               // 0x00
    long count;               // 0x04
    unsigned long owner;      // 0x08
    // Takes the lock for reading. The thread that holds it for writing only counts.
    __forceinline void AcquireShared()
    {
        unsigned long thread = GetCurrentThreadId();
        if (count < 0 && owner == thread) {
            count--;
        } else {
            AcquireSRWLockShared(&lock);
            _InterlockedIncrement(&count);
        }
    }
    // Gives the lock back: a reader while the count is above 0, otherwise the writer.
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

// A node of the index tree: its base index, then children (or the items, in a leaf).
struct BNode {
    unsigned index;           // 0x00
    void *items[1];           // 0x04
};

template<int Pool, class T> class BTree {
public:
    void *root;               // 0x00
    unsigned count;           // 0x04
    unsigned field_8;         // 0x08
    unsigned height;          // 0x0c
    unsigned leafSize;        // 0x10
    unsigned nodeSize;        // 0x14
    unsigned leafBits;        // 0x18
    unsigned nodeBits;        // 0x1c
    unsigned limit;           // 0x20
    char field_24[12];

    __forceinline T **FindCore(unsigned index)
    {
        unsigned level = height;
        BNode *node = (BNode *)root;
        unsigned shift = field_8;
        while (level > 1) {
            node = (BNode *)node->items[(index - node->index) >> shift];
            --level;
            shift -= level > 1 ? leafBits : nodeBits;
        }
        return (T **)&node->items[index - node->index];
    }
    __forceinline T *Find(unsigned index)
    {
        rwlock *lock = global_symtab_lock;
        lock->AcquireShared();
        T **slot = FindCore(index);
        lock->Release();
        return *slot;
    }
    __forceinline unsigned Append(T *item)
    {
        unsigned index = count++;
        Add(index, item);
        return index;
    }
    void Add(unsigned index, T *item);
};

struct tagIFILE;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x4d];
    unsigned char flags;      // 0x4d
    char field_4e[0x19];
    tagIFILE *file;           // 0x67
};
#pragma pack(pop)

struct tagIFILE {
    void *tail;               // 0x00
    unsigned size;            // 0x04
    unsigned field_8;         // 0x08
    tagIFILE *next;           // 0x0c
    tagSYMBOL *section;       // 0x10
};

struct tagCOFF_VIRTSECT;
struct tagCOFF_PHYSSECT {
    tagCOFF_PHYSSECT *next;    // 0x00
    tagCOFF_VIRTSECT *section; // 0x04
    unsigned symbolIndex;     // 0x08
    tagIFILE *file;           // 0x0c
    unsigned long size;       // 0x10
    char field_14[0x10];
    unsigned index;           // 0x24
    unsigned short flags;     // 0x28
    char field_2a[6];
    unsigned long stringIndex; // 0x30
    char field_34[4];
};

struct tagCOFF_VIRTSECT {
    tagCOFF_PHYSSECT *physical; // 0x00
    char *name;               // 0x04
    unsigned long flags;      // 0x08
    unsigned long size;       // 0x0c
    unsigned index;           // 0x10
    unsigned short flags_14;  // 0x14
    unsigned char field_16;
    char pad_17;
    long field_18;
    unsigned field_1c;
};

struct tagCOFF_SYM {
    int field_0;              // 0x00
    int field_4;              // 0x04
    tagSYMBOL *symbol;        // 0x08
    void *field_c;            // 0x0c
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
template<class T, rwlock *&Lock> class LockedAccess { public: T value; };

extern BTree<10, tagCOFF_VIRTSECT> *g_103e6fdc;
extern BTree<10, tagCOFF_SYM> *g_103e6fe4;
extern BTree<10, tagCOFF_PHYSSECT> *g_103e6fe0;
extern void *(__fastcall *g_103e6fb4)(unsigned);
extern int g_103e6fb0;
extern int g_103e6fc4;
extern int g_103e6fd8;      // number of open sections
extern tagIFILE *g_103e6fec, *g_103e6ff0;
extern LockedAccess<int, global_symtab_lock> NumberOfSections;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, Fcvtcil, ECoff;
__declspec(noreturn) void __cdecl fatal(int, ...);
__forceinline void CoffCheckNumberOfSections(long count)
{
    if ((!Ltcg.value || Fcvtcil.value) && count > 0xfeff && !ECoff.value)
        fatal(0x80);
}
unsigned long __fastcall CoffAddString(char *text, int length);

// @ 0x10122530 open 80% regalloc: the lock, BTree::Find and CoffCheckNumberOfSections are inlined in the original; register allocation and the flags test differ
int __fastcall CoffOpenSection(long index, unsigned long flags, tagSYMBOL *sym)
{
    tagCOFF_VIRTSECT *section = g_103e6fdc->Find(index);
    if (!section)
        return 0;
    if (section->flags_14 & 2)
        return 0;
    if (section->flags_14 & 1) {
        if ((section->flags & 0x1000) || g_103e6fc4)
            return 0;
    }
    if (g_103e6fb0 == 3 && g_103e6fd8 >= 1)
        return 0;
    if (!section->physical || (section->physical->flags & 1)) {
        tagCOFF_PHYSSECT *phys = (tagCOFF_PHYSSECT *)g_103e6fb4(0x38);
        phys->flags = 0;
        int deferred = (flags & 0xc0000080) == 0xc0000080;
        if (sym->file) {
            phys->file = sym->file;
        } else {
            tagIFILE *file = (tagIFILE *)g_103e6fb4(0x14);
            file->section = sym;
            sym->flags = (sym->flags & ~2) | ((deferred & 1) << 1);
            sym->file = file;
            file->tail = 0;
            file->size = 0;
            file->field_8 = 0;
            if (!g_103e6fec)
                g_103e6ff0 = file;
            file->next = g_103e6fec;
            g_103e6fec = file;
            CoffCheckNumberOfSections(++NumberOfSections.value);
            phys->file = file;
        }
        phys->section = section;
        if (section->physical) {
            tagCOFF_PHYSSECT *old = section->physical;
            phys->next = old->next;
            old->next = phys;
            section->physical = phys;
            section->size += old->size;
        } else {
            phys->next = phys;
            section->size = 0;
            section->physical = phys;
        }
        tagCOFF_SYM *entry = (tagCOFF_SYM *)g_103e6fb4(0x10);
        entry->field_0 = 2;
        entry->field_c = phys;
        entry->symbol = sym;
        unsigned i = g_103e6fe4->Append(entry);
        phys->symbolIndex = i;
        char *name = phys->section->name;
        // The CRT's strlen expansion: the end pointer is measured from start + 1.
        char *start = name + 1;
        char *p = name;
        while (*p++)
            ;
        int len = (int)(p - start);
        if (len > 8)
            phys->stringIndex = CoffAddString(name, len);
        tagCOFF_SYM *entry2 = (tagCOFF_SYM *)g_103e6fb4(0x10);
        entry2->field_0 = 6;
        g_103e6fe4->Append(entry2);
        phys->index = g_103e6fe0->Append(phys);
    }
    section->flags_14 |= 3;
    ++g_103e6fd8;
    return 1;
}

// ---------------------------------------------------------------------------
// dbg.obj

#include "buffer.h"
#include "tuple.h"
#include "vlines.h"

struct tagSYMBOL;
struct tagFUNC;

namespace DebugInfoClasses {

using CPPCollectionClasses::Array;

// An array whose bookkeeping the line-number code reads and clears.
template<class T, int N, class Alloc>
class DbgArray : public Array<T, N, Alloc> {
public:
    void Reset() { this->length = 0; this->count = 0; }
    unsigned Count() const { return this->count; }
};

struct CV_Line_t { unsigned long offset, flags; };
struct CV_Column_t { unsigned short start, end; };

template<class T>
class LineBuffer : public Array<T, 256, PoolAlloc0> {
};

struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};

class DebugSSubsection {
protected:
    int kind;                                          // 0x00
public:
    DbgArray<unsigned char, 1024, PoolAlloc0> bytes;   // 0x04
    DbgArray<Relocation, 16, PoolAlloc0> relocations;  // 0x418
};

class V7DebugSSectionWriter {
public:
    unsigned AddSubsection(DebugSSubsection &);
};

class DebugSLines : public DebugSSubsection {
public:
    virtual void FlushFileBlock();
    char field_530[0xc];                                // 0x530
    unsigned long file;                                // 0x53c
    unsigned lineCount;                                // 0x540
    unsigned blockSize;                                // 0x544
    LineBuffer<CV_Line_t> lines;                       // 0x548
    void db_lines(V7DebugSSectionWriter &, tagFUNC *, unsigned long);
    void InitLineNumbersForCon(tagSYMBOL *, int, int, unsigned long);
    void StartNewFileBlock(const unsigned short *, unsigned char, unsigned char, unsigned char *);
    void AddLineNumber(unsigned, unsigned long);
};

}

// The source-line record a line number comes from; only the bytes the debug
// emitter copies (kind, size, checksum) are named.
struct tagSOURCEHASH {
    unsigned char kind;                                // 0x00
    unsigned char size;                                // 0x01
    unsigned char checksum[];                          // 0x02
};
unsigned long __fastcall LinVirtualToPhysicalExtended(unsigned long, unsigned short **, tagSOURCEHASH **);

struct InlinedFrame {
    InlinedFrame *outer;                               // 0x00
    int field_4;                                       // 0x04
    unsigned long line;                                // 0x08
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                      // 0x1c
};
struct tagFUNCDATA {
    tagBLOCK *blocks;                                  // 0x00
};
struct tagLINESYM {
    tagSYMBOL *field_0;                                 // 0x00
    Tuple *tuple;                                      // 0x04
    tagLINESYM *field_8;                               // 0x08
    unsigned field_c;                                  // 0x0c
    unsigned field_10;                                 // 0x10
};
struct tagFUNC {
    tagSYMBOL *section;                                // 0x00
    int field_4;                                       // 0x04
    tagFUNCDATA *funcdat;                              // 0x08
    char field_c[0x20];                                // 0x0c
    tagREGION *root;                                   // 0x2c (rgn.obj reads it)
    char field_30[0x18];                               // 0x30
    unsigned long field_48;                            // 0x48
    char field_4c[0x20];                               // 0x4c
    int field_6c;                                      // 0x6c
    char field_70[0x88];                               // 0x70
    tagLINESYM *field_f8;                              // 0xf8
};
extern __declspec(thread) int tls_123f4;

using DebugInfoClasses::DebugSLines;
using DebugInfoClasses::V7DebugSSectionWriter;
using DebugInfoClasses::CV_Line_t;

// @ 0x100bfef0 open 91% frame: 8 bytes more stack in the original; a few register moves differ
void DebugSLines::db_lines(V7DebugSSectionWriter &writer, tagFUNC *func, unsigned long end)
{
    unsigned short *file = 0;
    unsigned last = 0;
    unsigned offset = 0;
    Tuple *t = func->funcdat->blocks->first->next;
    InitLineNumbersForCon(func->section, (int)func, func->field_6c, (unsigned long)func);

    if (!tls_123f4) {
        for (Tuple *i = t; i; i = i->next) {
            tagLINERANGE *range = LinVirtualToLineRange(i->line);
            if (!range)
                continue;
            unsigned flat = 0;
            for (InlinedFrame *f = range->frame; f; f = f->outer)
                flat = f->line;
            if (!flat)
                continue;
            unsigned line = func->field_48 + flat;
            last = line;
            tagSOURCEHASH *hash = 0;
            unsigned short *path = 0;
            unsigned long phys = LinVirtualToPhysicalExtended(line, &path, &hash);
            if (!hash)
                continue;
            file = path;
            StartNewFileBlock(path, hash->kind, hash->size, hash->checksum);
            AddLineNumber(phys, 0);
            break;
        }
    }

    {
        Tuple *i = func->funcdat->blocks->first;
        Tuple *n = Tuple::FindNextInstr(i);
        if (n && n->line == 0) {
            Tuple *m = Tuple::FindNext(n, 0x17);
            n->line = m->line;
        }
    }

    while (t) {
        unsigned cur = last;
        if (t->opcode == 0x59f) {
            FlushFileBlock();
            if (bytes.Count() == 0xc) {
                bytes.Reset();
                relocations.Reset();
            }
            writer.AddSubsection(*this);
            file = 0;
            last = 0;
            tagLINESYM *e = func->field_f8;
            while (e->tuple != t)
                e = e->field_8;
            InitLineNumbersForCon(e->field_0, (int)&writer, e->field_10, (unsigned long)&writer);
            offset = 0;
        } else if (t->flags & TUPLE_IS_INSTR) {
            unsigned line = t->line;
            tagLINERANGE *range = 0;
            if (line && line <= tls_11548) {
                range = tls_11540 ? tls_11540 : tls_1153c;
                while (line < range->start || line > range->end) {
                    if (line < range->start)
                        range = range->prev;
                    else if (line > range->end)
                        range = range->next;
                }
                tls_11540 = range;
            }
            unsigned flat = 0;
            if (range) {
                for (InlinedFrame *f = range->frame; f; f = f->outer)
                    flat = f->line;
            }
            if (flat && cur != func->field_48 + flat) {
                unsigned v = func->field_48 + flat;
                last = v;
                unsigned short *path = 0;
                tagSOURCEHASH *hash = 0;
                unsigned long phys = LinVirtualToPhysicalExtended(v, &path, &hash);
                if (path != file) {
                    StartNewFileBlock(path, hash->kind, hash->size, hash->checksum);
                    file = path;
                }
                if ((int)offset >= 0) {
                    CV_Line_t entry;
                    entry.offset = offset;
                    entry.flags = (phys & 0xffffff) | 0x80000000;
                    lines.Append(entry);
                    blockSize += sizeof(entry);
                }
            }
        }
        offset += (unsigned char)t->rangeNumber;
        t = t->next;
    }

    FlushFileBlock();
    if (bytes.Count() == 0xc) {
        bytes.Reset();
        relocations.Reset();
    }
    writer.AddSubsection(*this);
}

// ---------------------------------------------------------------------------
// rgn.obj

struct tagREGION {
    int id;                                            // 0x00
    int kind;                                          // 0x04
};
struct tagSYM {
    char field_0[0x37];
    Tuple *field_37;                                   // 0x37
};

void __fastcall RgnAddErrorTargets(Tuple *);
int __fastcall RgnIs1ContainedBy2(tagREGION *, tagREGION *);
tagSYMBOL *__fastcall newlabel();
unsigned long __fastcall MapOpcode(unsigned long op);

// @ 0x10105410 open 67% layout: the profile moved most of the body to cold blocks; the reconstructed control flow differs
void __fastcall RgnCleanupTransfer(tagFUNC *func, Tuple *t)
{
    for (;;) {
        unsigned op = t->opcode;
        if (op >= 0x548 && (op <= 0x54f || op == 0x551))
            return;

        if (op == 0x550) {
            if (t->region == func->root)
                return;
            Tuple *p = (t->field_50 & 2) ? (Tuple *)t->field_40 : t;
            while (p) {
                Tuple *n = p->kind == 0x13 ? (Tuple *)p->field_3c : p->prev;
                n = Tuple::FindNextInstr(n);
                if (n && n->opcode == 0x57f)
                    n = Tuple::FindNextInstr(n);
                if (!n || !RgnIs1ContainedBy2(n->region, t->region)) {
                    Tuple *label = Tuple::MakeLabel(newlabel());
                    Tuple::InsertAfter(t, label);
                    Tuple *branch =
                        Tuple::MakeBranch(0x54f, 0, t->src->sym->field_37, 0, 0, Tuple::InsertAfter, t);
                    branch->set_region(t->region);
                    RgnAddErrorTargets(branch);
                    Tuple::InvertCBranch(t);
                    Tuple::ReplaceBranchTarget(t, label, 0);
                    return;
                }
                p = p->kind == 0x13 ? (Tuple *)t->field_40 : p->next;
            }
            return;
        }

        if (t->kind == 0x14) {
            Tuple *n = Tuple::FindNextLabelOrInstr(t);
            for (;;) {
                if (!n)
                    return;
                if (n->opcode == 0x54d) {
                    t = n;
                    n = Tuple::FindNextLabelOrInstr(n);
                    continue;
                }
                unsigned bit = 1u << n->kind;
                if (bit & 0xa0000)
                    break;
                if (n->kind != 0x1a) {
                    Tuple *label = Tuple::MakeLabel(newlabel());
                    Tuple::InsertAfter(n->prev, label);
                    Tuple *branch = Tuple::MakeBranch(0x54f, 0, n, 0, 0, Tuple::InsertAfter, t);
                    branch->set_region(t->region);
                    return;
                }
                Tuple *branch = Tuple::MakeBranch(0x54f, 0, n, 0, 0, Tuple::InsertAfter, t);
                branch->set_region(t->region);
                return;
            }
            t = n;
            continue;
        }

        if (t->region == func->root)
            return;

        Tuple *n = 0;
        if (Tuple::HasBranchLabel(t))
            n = Tuple::FindNextInstr(t->src->sym->field_37);
        if (n && n->opcode == 0x57f)
            n = Tuple::FindNextInstr(n);
        if (n && RgnIs1ContainedBy2(n->region, t->region))
            return;

        unsigned kind = t->kind;
        bool mapDirect =
            kind == 0x11 && t->field_3c == 0 && op != 0x54d &&
            (op <= 0x5bb ||
             (op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af &&
              (t->condition & 0x1f) == 0));
        if (!mapDirect) {
            Tuple *label = Tuple::MakeLabel(newlabel());
            Tuple::InsertAfter(t, label);
            Tuple *branch =
                Tuple::MakeBranch(0x54f, 0, t->src->sym->field_37, 0, 0, Tuple::InsertAfter, t);
            branch->set_region(t->region);
            RgnAddErrorTargets(branch);
            Tuple::InvertCBranch(t);
            Tuple::ReplaceBranchTarget(t, label, 0);
            return;
        }
        if (t->region->kind == 8) {
            t->opcode = MapOpcode(0x548);
        } else {
            RgnAddErrorTargets(t);
            t->opcode = MapOpcode(0x54f);
        }
        t->flags |= 8;
        return;
    }
}




