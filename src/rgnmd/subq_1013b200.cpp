// build: /GS
// rgnmd.obj: build the try-block map symbol for a state table.
#include "tuple.h"
#include <malloc.h>

struct tagFUNC;

struct StateEntry {
    int field_0;
    struct tagSYMBOL *symbol;                          // +4
};
struct tagSTATETABLE {
    int count;                                         // 0
    StateEntry *entries;                               // +4
};

#pragma pack(push, 1)
struct initil {
    initil *next;                                      // 0
    int field_4;
    int field_8;                                       // +8
    unsigned short field_c;                            // +0xc
    int field_e;                                       // +0xe
    int field_12;                                      // +0x12
    int field_16;                                      // +0x16
    unsigned char field_1a;                             // +0x1a
};
#pragma pack(pop)

struct tagSYMBOL {
    int count;                                         // 0
    char field_4[8];
    tagSYMBOL *field_c;                                 // +0xc
    char field_10[0x18];
    unsigned number;                                   // +0x28
    char field_2c[0x54];
    unsigned char field_80;
};

extern unsigned long security_cookie;
extern "C" void __cdecl security_check_cookie(unsigned long);
extern "C" unsigned __cdecl alloca_probe_16(unsigned);
extern "C" void __cdecl qsort(void *, unsigned, unsigned, int (__cdecl *)(const void *, const void *));
extern const unsigned char DeferSymbolEmission;
extern tagSYMBOL *Symtab0;

int __cdecl RgnMdTrySortInvertedNesting(const void *, const void *);

tagSYMBOL *__fastcall newnametabwithname(int, int, int, int, int, int, int, int, tagSYMBOL *);
void __fastcall SsrChangeAlignment(tagSYMBOL *, unsigned char);
void __fastcall AssociateInitSymbol(tagSYMBOL *);
void __fastcall put_init(initil *, tagSYMBOL *);
void __fastcall to_be_emitted(tagSYMBOL *);
void __fastcall putsym(tagSYMBOL *, int, tagSYMBOL *);
initil *__fastcall new_init();

// @ 0x1013b200 open 22% partial: the symbol/name-table creation, qsort of the try entries and the init-record walk are only a skeleton of the 1277-byte hot body; the nested initializer construction is not reconstructed
tagSYMBOL *__fastcall RgnMdMakeTryBlockMap(tagSTATETABLE *table, int level, tagFUNC *func)
{
    int count = level;
    tagSYMBOL **entries = (tagSYMBOL **)_alloca(count * 4);
    int n = 0;

    for (int i = 0; i < table->count; i++) {
        tagSYMBOL *e = table->entries[i].symbol;
        if (e && *(int *)((char *)e + 4) == 3)
            entries[n++] = e;
    }
    qsort(entries, count, 4, RgnMdTrySortInvertedNesting);
    tagSYMBOL *symTab = newnametabwithname(0, 0, 0x80, 4, 0, n * 0x14, 0, 6, Symtab0);
    SsrChangeAlignment(symTab, 1);
    AssociateInitSymbol(symTab);
    initil *first = new_init();
    *(int *)((char *)first + 0x10) = symTab->number;
    for (int j = 0; j < count; j++) {
        tagSYMBOL *e = entries[j];
        tagSYMBOL *map = newnametabwithname(0, 0, 0x80, 4, 0, e->number * 0x14, 4, 6, Symtab0);
        AssociateInitSymbol(map);
        initil *rec = new_init();
        *(int *)((char *)rec + 0x10) = map->number;
        put_init(rec, map);
        to_be_emitted(map);
        if (DeferSymbolEmission)
            putsym(Symtab0, 2, map);
    }
    put_init(first, symTab);
    to_be_emitted(symTab);
    if (DeferSymbolEmission)
        putsym(Symtab0, 2, symTab);
    return symTab;
}
