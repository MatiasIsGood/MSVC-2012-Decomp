// CoffEmitSymbol: add one symbol to the COFF symbol table and return its
// index. Adapted from the 2005 compiler's coffemit.c:350 to the 17.00.61030
// code, where the section lookup takes the symbol-table read lock and the
// long-name path allocates a string-table item.

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

extern "C" unsigned long __stdcall GetCurrentThreadId();
extern "C" void __stdcall AcquireSRWLockShared(void **);
extern "C" long _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)

class rwlock {
public:
    void *lock;                    // 0x00
    long count;                    // 0x04
    unsigned long owner;           // 0x08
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
    void Release();
};
extern rwlock *global_symtab_lock;

template<int Pool, class T> class BTree {
public:
    void *root;                    // 0x00
    unsigned count;                // 0x04  next key
    unsigned field_8;              // 0x08  first shift
    unsigned height;               // 0x0c
    unsigned leafSize;             // 0x10
    unsigned nodeSize;             // 0x14
    unsigned leafBits;             // 0x18
    unsigned nodeBits;             // 0x1c
    void Add(unsigned index, T *item);

    __forceinline T **FindCore(unsigned index)
    {
        struct Node {
            unsigned base;
            union {
                Node *children[1];
                T *items[1];
            };
        };
        unsigned shift = field_8;
        Node *node = (Node *)root;
        unsigned level = height;
        for (;;) {
            if (level <= 1)
                return &node->items[index - node->base];
            node = node->children[(index - node->base) >> shift];
            --level;
            shift -= level > 1 ? leafBits : nodeBits;
        }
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

struct tagSYMBOL;

struct tagDATABUF {
    char field_0[0x24];
    unsigned long index;           // 0x24
};

struct tagCOFF_VIRTSECT {
    tagDATABUF *last;              // 0x00
};

struct tagCOFF_SYM {
    int kind;                      // 0x00
    long sec;                      // 0x04
    tagSYMBOL *symbol;             // 0x08
    void *payload;                 // 0x0c
};

#pragma pack(push, 1)
struct tagCOFF_SYM16 {
    union {
        char name[8];
        struct { unsigned long zero; unsigned long offset; };
    };
    unsigned long value;           // 0x08
    unsigned short field_c;        // 0x0c
    unsigned short type;           // 0x0e
    unsigned char sc;              // 0x10
    unsigned char naux;            // 0x11
};
#pragma pack(pop)

struct tagSTRINGTABLEITEM {
    char *text;                    // 0x00
    unsigned short size;           // 0x04
    unsigned char emitted : 1;     // 0x06
};

extern BTree<10, tagCOFF_VIRTSECT> *g_103e6fdc;
extern BTree<10, tagCOFF_SYM> *g_103e6fe4;
extern void *(__fastcall *g_103e6fb4)(unsigned);
extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" __declspec(dllimport) void *__cdecl memset(void *, int, unsigned);

tagSTRINGTABLEITEM *CoffAllocSTI(unsigned long *index);
void RemoveOrPatchReloc(tagSYMBOL *sym, unsigned long symbol, int patch, int sectionRelative);

// @ 0x101201f0 open 90% regalloc: the symbol record, name writing, section lookup with the symbol-table read lock and the table insert are reconstructed from the 2005 source and the listing; remaining differences are register homes, a 0x14 frame and operand encodings
unsigned long __fastcall CoffEmitSymbol(char *name, long sec, unsigned char sc,
                                        unsigned long value, unsigned short type,
                                        tagSYMBOL *sym)
{
    tagCOFF_SYM *cs = (tagCOFF_SYM *)g_103e6fb4(sizeof(tagCOFF_SYM));
    tagCOFF_SYM16 *is = (tagCOFF_SYM16 *)g_103e6fb4(sizeof(tagCOFF_SYM16));
    unsigned long idx;

    is->value = value;
    is->sc = sc;
    if (sec == 0)
        cs->sec = 0;
    else if (sec == -1)
        cs->sec = -1;
    else
        cs->sec = g_103e6fdc->Find((unsigned)sec)->last->index;
    is->naux = 0;
    is->type = type;

    const char *q = name;
    while (*q++)
        ;
    unsigned len = (unsigned)(q - (name + 1));
    if (len < 9) {
        memcpy(is->name, name, len);
        memset(is->name + len, 0, 8 - len);
    } else {
        unsigned long index;
        tagSTRINGTABLEITEM *item = CoffAllocSTI(&index);
        item->text = name;
        item->size = (unsigned short)(len + 1);
        is->zero = 0;
        is->offset = index;
    }

    cs->payload = is;
    cs->kind = 3;
    cs->symbol = sym;
    idx = g_103e6fe4->count++;
    g_103e6fe4->Add(idx, cs);
    if (sym != 0)
        RemoveOrPatchReloc(sym, idx, 1, 0);
    return idx;
}
