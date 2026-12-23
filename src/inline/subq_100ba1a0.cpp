// @ 0x100ba1a0 open 64%

struct tagSYMBOL;
struct tagSYMTAB { tagSYMBOL *buckets[0x400]; };
struct tagSYMBOL {
    tagSYMBOL *next;          // 0x00
    char field_4[4];
    void *module;             // 0x08
    char field_c[0x14];
    unsigned flags;           // 0x20
    char field_24[4];
    unsigned long key;        // 0x28
    char field_2c[8];
    unsigned char storage;    // 0x34
    unsigned char field_35;
    unsigned char field_36;   // 0x36
    unsigned char field_37;
    char field_38[6];
    unsigned char field_3e;
    unsigned char field_3f;   // 0x3f
    char field_40[0x1e];
    unsigned char field_5e;   // 0x5e
    char field_5f[4];
    unsigned char field_63;   // 0x63
};

template<class T> class InterlockedCounter { public: volatile T value; };
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern InterlockedCounter<unsigned long> Key;
extern InterlockedCounter<unsigned long> L2Key;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern "C" long _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)
extern __declspec(thread) char tls_0[];
extern __declspec(thread) char tls_5924[0x70];

struct MapEntry {
    MapEntry *next;           // 0x00
    tagSYMBOL *sym;           // 0x04
    char field_8[8];
};
struct FESYMMAP {
    MapEntry *buckets[0x400];
    MapEntry *GetEntry(tagSYMBOL *sym, bool insert, bool expanding);
    int TransferEntry(tagSYMBOL *sym, unsigned long hash);
};
extern __declspec(thread) FESYMMAP tls_858;

__declspec(noreturn) void __cdecl fatal(int, ...);
tagSYMBOL *__fastcall putsym(tagSYMTAB *, tagSYMBOL *, int);

__forceinline MapEntry *FESYMMAP::GetEntry(tagSYMBOL *sym, bool insert, bool expanding)
{
    unsigned index = sym->key & 0x3ff;
    MapEntry *entry = buckets[index];
    MapEntry *prev = 0;
    while (entry) {
        if (entry->sym == sym) {
            if (expanding) {
                if (prev)
                    prev->next = entry->next;
                else
                    buckets[index] = entry->next;
            }
            return entry;
        }
        prev = entry;
        entry = entry->next;
    }
    return 0;
}

__forceinline int FESYMMAP::TransferEntry(tagSYMBOL *sym, unsigned long hash)
{
    unsigned from = sym->key & 0x3ff;
    unsigned to = hash & 0x3ff;
    bool moves = from != to;
    int found = 0;
    MapEntry *entry = GetEntry(sym, false, moves);
    if (entry) {
        if (moves) {
            entry->next = buckets[to];
            buckets[to] = entry;
        }
        found = 1;
    }
    return found;
}

static __forceinline unsigned long NewKey()
{
    unsigned long key;
    if (Key.value == 0 || (key = _InterlockedIncrement((volatile long *)&Key.value)) == 0)
        fatal(0x37);
    return key - 1;
}

static __forceinline void SetKey(tagSYMBOL *sym, unsigned long key)
{
    if (sym->key != key) {
        if (sym->key && key && sym != (tagSYMBOL *)&tls_5924) {
            tls_858.TransferEntry(sym, key);
            if ((sym->flags & 0x480) && sym->field_3e)
                *(unsigned long *)((char *)sym + 0x10) = key;
            if (!Ltcg.value || key < L2Key.value)
                sym->field_36 &= ~0x10;
        }
        sym->key = key;
    }
}

// Gives every symbol of the inlinee's symbol table a fresh key in the caller's table and hands it to putsym.
void __fastcall MergeSymTab(tagSYMTAB *to, tagSYMTAB *from)
{
    int i;
    for (i = 0; i < 0x400; i++) {
        tagSYMBOL *s = from->buckets[i];
        while (s) {
            tagSYMBOL *nx = s->next;
            if (s->storage != 1 || (*(unsigned *)((char *)s + 0x37) & 0x1c000) != 0xc000) {
                tagSYMBOL *old;
                SetKey(s, NewKey());
                if (s->storage == 1 && (*(unsigned *)((char *)s + 0x37) & 0x1c000) == 0x4000)
                    s->field_5e++;
                old = (tagSYMBOL *)s->module;
                putsym(to, s, 0);
                if (s->flags & 0x2000000)
                    s->module = old;
            }
            if (s->storage == 1) {
                unsigned v;
                if (Ltcg.value)
                    v = s->key >= L2Key.value;
                else
                    v = 0;
                if (v == 0)
                    *(unsigned *)((char *)s + 0x37) &= ~0x2000;
            }
            s = nx;
        }
        from->buckets[i] = 0;
    }
}
