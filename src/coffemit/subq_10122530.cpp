// @ 0x10122530 open 57%
#include <intrin.h>`n`n// CoffOpenSection (coffemit.obj): open virtual section `id`: make a new contribution (physical
// section) if it has none open; 0 if it cannot be opened. Shape from the 2005 source
// (c2/coffemit.c:295); names and offsets from the 2012 listing.
struct tagSYMBOL {
    char pad_0[0x4d];
    unsigned char field_4d;  // 0x4d
    char pad_4e[0x19];
    unsigned long field_67;  // 0x67
};

extern unsigned long g_103e6fdc;        // the virtual-section table
extern unsigned long g_103e6fb0;        // CoffEmitterMode
extern unsigned long g_103e6fb4;        // HMEM
extern unsigned long g_103e6fec;        // the physical-section list head
extern unsigned long g_103e6fe4;        // the section symbol table
extern unsigned long g_103e6fe0;        // the section index table
extern unsigned long g_103e6fd8;        // NOpenSections
extern unsigned long g_103e6fc4;        // NMaxSections
extern unsigned long NumberOfSections;
extern unsigned long Ltcg;
extern unsigned long Fcvtcil;
extern unsigned long ECoff;
extern unsigned long global_symtab_lock;

struct COFF_PHYSSECT;
struct COFF_VIRTSECT {
    COFF_PHYSSECT *last;     // 0x00
    char field_4[8];
    int offset;             // 0x0c
    char field_10[4];
    unsigned short flags16; // 0x14
    unsigned short chars;   // 0x16
};
struct COFF_PHYSSECT {
    COFF_PHYSSECT *next;    // 0x00
    void *field_4;          // 0x04
    int field_8;            // 0x08
    int field_c;            // 0x0c
    char field_10[0x10];
    int size;               // 0x20
    unsigned name;          // 0x24
    char field_28[0x10];
};

extern "C" unsigned long __stdcall GetCurrentThreadId();
extern "C" void __stdcall AcquireSRWLockShared(void *);
extern "C" void __stdcall ReleaseSRWLockShared(void *);
extern "C" void __stdcall AcquireSRWLockExclusive(void *);
extern "C" void __stdcall ReleaseSRWLockExclusive(void *);
void __fastcall fatal(int line);
void __fastcall Add(unsigned long key, unsigned long value, unsigned long table);
unsigned long __fastcall CoffAddString(const char *s);

// The reader/writer lock in front of the COFF tables: a SRW lock plus a count and the owner.
struct SymtabLock {
    void *srw;              // 0x00
    long count;             // 0x04
    int owner;              // 0x08
    __forceinline void Lock()
    {
        int tid = (int)GetCurrentThreadId();
        if (count < 0) {
            if (owner == tid)
                --count;
            else if (++count == 0) {
                owner = 0;
                ReleaseSRWLockExclusive(&srw);
            }
        } else {
            AcquireSRWLockShared(&srw);
            _InterlockedExchangeAdd(&count, 1);
        }
    }
    __forceinline void Unlock()
    {
        if (count > 0) {
            _InterlockedExchangeAdd(&count, -1);
            ReleaseSRWLockShared(&srw);
        }
    }
};

// Btree lookup of a virtual section by id.
__forceinline COFF_VIRTSECT *LookupVirt(unsigned long id)
{
    COFF_VIRTSECT **b = (COFF_VIRTSECT **)g_103e6fdc;
    unsigned long count = ((unsigned long *)g_103e6fdc)[3];
    unsigned long shift = ((unsigned long *)g_103e6fdc)[2];
    unsigned long index = (id - (unsigned long)b[0]) >> shift;
    return b[index + 1];
}

int __fastcall CoffOpenSection(long id, unsigned long attr, tagSYMBOL *sym)
{
    COFF_VIRTSECT *v;
    COFF_PHYSSECT *last;
    COFF_PHYSSECT *p;
    unsigned key;

    SymtabLock *lock = (SymtabLock *)global_symtab_lock;
    lock->Lock();
    v = LookupVirt(id);
    lock->Unlock();
    if (v == 0 || (v->flags16 & 2))
        return 0;
    if ((v->flags16 & 1) && ((v->chars & 0x1000) || g_103e6fc4 != 0))
        return 0;
    if (g_103e6fb0 == 3 && g_103e6fd8 >= 1)
        return 0;
    last = v->last;
    if (last == 0 || (*(unsigned short *)&last->field_28[0] & 1)) {
        p = (COFF_PHYSSECT *)((unsigned long(__fastcall *)(unsigned long))g_103e6fb4)(0x38);
        p->field_28[0] = 0;
        p->field_10[0] = 0;
        if ((attr & 0xc0000080) == 0xc0000080)
            ;
        if (last != 0) {
            p->next = last->next;
            last->next = p;
            v->last = p;
            v->offset += last->size;
        } else {
            p->next = p;
            v->last = p;
            v->offset = 0;
        }
        {
            unsigned long sym16 = ((unsigned long(__fastcall *)(unsigned long))g_103e6fb4)(0x14);
            if (sym->field_67 == 0) {
                *(unsigned long *)(sym16 + 0x10) = (unsigned long)sym;
                sym->field_4d ^= 2;
                sym->field_67 = sym16;
                *(unsigned long *)(sym16 + 4) = 0;
                *(unsigned long *)sym16 = 0;
                *(unsigned long *)(sym16 + 8) = 0;
                if (g_103e6fec != 0) {
                    *(unsigned long *)(sym16 + 0xc) = g_103e6fec;
                    g_103e6fec = sym16;
                    NumberOfSections++;
                }
            }
        }
        if (Ltcg == 0 && NumberOfSections > 0xfeff)
            fatal(0x80);
        p->field_8 = 0;
        p->field_c = 0;
        if (last == 0) {
            p->next = p;
            v->offset = 0;
        }
        v->last = p;
        {
            unsigned long sym8 = ((unsigned long(__fastcall *)(unsigned long))g_103e6fb4)(0x10);
            *(unsigned long *)sym8 = 2;
            *(unsigned long *)(sym8 + 0xc) = (unsigned long)p;
            *(unsigned long *)(sym8 + 8) = (unsigned long)sym;
            key = *(unsigned long *)(g_103e6fe4 + 4);
            ++*(unsigned long *)(g_103e6fe4 + 4);
            Add(key, sym8, g_103e6fe4);
            p->field_8 = key;
            p->name = CoffAddString((const char *)p->field_4);
            {
                unsigned long aux = ((unsigned long(__fastcall *)(unsigned long))g_103e6fb4)(0x10);
                *(unsigned long *)aux = 6;
                unsigned long k2 = *(unsigned long *)(g_103e6fe4 + 4);
                ++*(unsigned long *)(g_103e6fe4 + 4);
                Add(k2, aux, g_103e6fe4);
            }
            unsigned long k3 = *(unsigned long *)(g_103e6fe0 + 4);
            ++*(unsigned long *)(g_103e6fe0 + 4);
            Add(k3, (unsigned long)p, g_103e6fe0);
            p->name = k3;
        }
        v->flags16 |= 3;
        g_103e6fd8++;
        return 1;
    }
    v->flags16 |= 3;
    g_103e6fd8++;
    return 1;
}
