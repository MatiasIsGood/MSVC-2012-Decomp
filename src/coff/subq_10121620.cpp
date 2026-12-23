// @ 0x10121620 open 85% layout: the original's profile order splits the section loop between the hot area and the cold pieces, and the inlined rwlock/btree/CoffGetOffset bodies pick different registers and a 0xc-byte frame; source structure (2 inlined align blocks, sectid + setsection + getoffset per segment) is otherwise reproduced from the 2005 coff_end
// coff_end: pad and close every section, then close the object file.

struct tagIFILE;
struct tagCOFF_VIRTSECT;
struct tagSYMBOL;

extern "C" long _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)
extern "C" long _InterlockedDecrement(volatile long *);
#pragma intrinsic(_InterlockedDecrement)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **);
extern "C" __declspec(dllimport) int __cdecl fclose(void *);

// A reader/writer lock around the global symbol tables.
class rwlock {
    void *lock;
    long count;
    unsigned long owner;
public:
    __forceinline void AcquireShared()
    {
        unsigned long thread = GetCurrentThreadId();
        if (count < 0 && owner == thread)
            --count;
        else {
            AcquireSRWLockShared(&lock);
            _InterlockedIncrement(&count);
        }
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

struct FileBuffer {
    FileBuffer *next;
    unsigned long used;
    int field_8;
    char *data;
};
struct tagIFILE {
    FileBuffer *first;
    unsigned long size;
    FileBuffer *current;
};
struct tagCOFF_PHYSSECT {
    char field_0[0xc];
    tagIFILE *file;
};
struct tagCOFF_VIRTSECT {
    tagCOFF_PHYSSECT *physical;
    int field_4;
    unsigned long flags;
    unsigned long offset;
    unsigned index;
    unsigned short field_16;
};

extern __declspec(thread) tagCOFF_VIRTSECT *tls_58e4;
extern __declspec(thread) long tls_58e8;
extern __declspec(thread) tagIFILE *tls_58ec;

// The section table: a B-tree keyed by section number.
template<int Pool, class T> class BTree {
public:
    T **root;
    int field_4;
    int shift;
    unsigned height;
    int field_10;
    int field_14;
    int innerBits;
    int leafBits;
    __forceinline T **FindCore(unsigned key)
    {
        unsigned *node = (unsigned *)root;
        int sh = shift;
        unsigned h = height;
        while (h > 1) {
            unsigned idx = ((key - node[0]) >> sh) + 1;
            node = (unsigned *)node[idx];
            sh -= --h < 2 ? leafBits : innerBits;
        }
        return (T **)&node[(key - node[0]) + 1];
    }
    __forceinline T *Find(unsigned index)
    {
        rwlock *lock = global_symtab_lock;
        lock->AcquireShared();
        T **slot = FindCore(index);
        lock->Release();
        return *slot;
    }
};
extern BTree<10, tagCOFF_VIRTSECT> *g_103e6fdc;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    unsigned long section_size;                     // 0x18
    char field_1c[12];
    unsigned long key;                              // 0x28
    char field_2c[0x17];
    unsigned alignment;                             // 0x43
    char field_47[7];
    long section;                                   // 0x4e
    unsigned long characteristics;                  // 0x52
};
#pragma pack(pop)

struct SECTNODE {
    SECTNODE *next;
    tagSYMBOL *symbol;
};
extern SECTNODE *g_103e5f60[16];

extern int P2IsCOM;
extern int CilToObjPass;
extern int FWvmSafe;
struct _iobuf;
extern _iobuf *Obj;
extern int ObjDirty;
extern unsigned g_103e7760;
extern const unsigned short g_10016428[];

void __fastcall assert(const unsigned short *, int);
long __fastcall coff_sectid(tagSYMBOL *);
unsigned long __fastcall coff_scn_align(unsigned);
void __fastcall CoffCloseAllSections();
void __fastcall CoffTerm();
void __fastcall CoffCleanupTmpFile();
void __fastcall CoffDeleteSections();
void __fastcall LtcgWriteCilObjHeader(_iobuf *, unsigned long, unsigned long);
unsigned long __fastcall coff_gettime();
void __fastcall IfilePutNbytes(const char *, unsigned, int);

// The current output section, put in the thread-local state (coff_setsection).
static __forceinline void CoffSetSectionInlined(long section)
{
    tagCOFF_VIRTSECT *v = g_103e6fdc->Find(section);
    if (v && (v->flags & 2)) {
        tls_58e8 = section;
        tls_58e4 = v;
        tls_58ec = v->physical->file;
    }
}

// The section's current output offset (CoffGetOffset).
static __forceinline unsigned long CoffGetOffsetInlined(long section)
{
    tagCOFF_VIRTSECT *v = g_103e6fdc->Find(section);
    if (!v)
        assert(g_10016428, 0x74a);
    if (v->flags & 1)
        return v->physical->file->size +
               (v->physical->file->current ? v->physical->file->current->used : 0) + v->offset;
    return 0;
}

// Make the segment's section current and pad it to its size so far (coff_setsection).
static __forceinline void coff_setsection_inlined(tagSYMBOL *sym)
{
    long section = coff_sectid(sym);
    CoffSetSectionInlined(section);
    unsigned long offset = CoffGetOffsetInlined(section);
    if (offset >= sym->section_size)
        return;
    char fill[8];
    fill[4] = 0;
    IfilePutNbytes(&fill[4], sym->section_size - offset, 1);
}

void __fastcall coff_end(void)
{
    SECTNODE **p;

    for (p = g_103e5f60; p < &g_103e5f60[16]; p++) {
        SECTNODE *n;
        for (n = *p; n; n = n->next) {
            tagSYMBOL *seg = n->symbol;
            if (*(unsigned char *)((char *)seg + 0x4c) == 0x1d) {
                if (seg->section == 0)
                    continue;
                unsigned al = coff_scn_align(seg->alignment);
                g_103e6fdc->Find((unsigned)seg->section)->flags |= al;
            } else if (!(seg->characteristics & 0xf00000)) {
                unsigned al = coff_scn_align(seg->alignment);
                g_103e6fdc->Find((unsigned)seg->section)->flags |= al;
            }
            if (seg->section_size)
                coff_setsection_inlined(seg);
        }
    }
    CoffCloseAllSections();
    if (!P2IsCOM) {
        CoffTerm();
        CoffCleanupTmpFile();
        CoffDeleteSections();
        if (CilToObjPass) {
            unsigned b = g_103e7760;
            unsigned flags = ((b >> 1) & 1) | ((b & 1) << 1);
            flags |= FWvmSafe ? 4 : 0;
            unsigned extra = 0;
            if (b & 8)
                extra = 8;
            LtcgWriteCilObjHeader(Obj, coff_gettime(), flags | extra);
        }
        fclose(Obj);
    }
    ObjDirty = 0;
}
