// build: ltcg
// @ 0x101170e0 open 78% regalloc: frame not 8-aligned (original and esp,-8 for a local at 0x20), table/init kept in stack slots, and the state-table loop second variant is only approximate
// RgnMdMakeStateUnwindMap: makes the state-unwind-map symbol of a function and fills its
// init records from the state table entries.
struct tagSYMBOL;
struct tagSTATETABLE;
struct tagFUNC;
struct tagSYMTAB;
struct initil;

struct tagSYMBOL {
    int field_0;              // 0
    char *field_4;            // 4
    int field_8;              // 8
    void *field_c;            // 0xc
    char field_10[0x18];      // 0x10
    int field_28;             // 0x28
    char field_2c[0xa];       // 0x2c
    unsigned char field_36;   // 0x36
    char field_37[0x11];      // 0x37
    void *field_48;           // 0x48
};
struct tagSTATETABLE {
    int count;                // 0
    char *entries;            // 4
};
struct tagFUNC {
    tagSYMBOL *field_0;       // 0
};
struct initil {
    int field_0;
    int field_4;
    int field_8;
    unsigned short field_c;
    char field_e[2];
    int field_10;
    char field_14[6];
    unsigned short field_1a;
};
struct tagSYMTAB {
    char field_0[4];
};

extern tagSYMTAB *Symtab0;
extern unsigned char DeferSymbolEmission;
extern const char g_1001b428[];

tagSYMBOL *__fastcall newnametabwithname(const char *name, tagSYMTAB *tab, unsigned a, long b,
                                         unsigned short c, int pool, int d, int e, int f,
                                         int g, int h);
void __fastcall RgnMdMakeSymName(tagSYMBOL *sym, const char *prefix, const char *suffix, int index);
void SsrChangeAlignment(tagSYMBOL *, unsigned char);
void __fastcall AssociateInitSymbol(tagSYMBOL *sym);
initil *__fastcall new_init(int kind);
initil *__fastcall InitCreateSymbolicSubrec(initil **tail, tagSYMBOL *sym, long value,
                                            char count, int kind);
void __fastcall put_init(initil *init);
void __fastcall to_be_emitted(tagSYMBOL *sym, int flag);
void __fastcall putsym(tagSYMTAB *tab, tagSYMBOL *sym, int flags);

struct ThreadState {
    char field_0[0xf6fc];
    tagSYMTAB *field_f6fc;     // 0xf6fc
    char field_f700[4];
    tagSYMTAB *field_f704;     // 0xf704
};
extern "C" int _tls_index;
extern "C" unsigned long __readfsdword(unsigned long);

tagSYMBOL *__fastcall RgnMdMakeStateUnwindMap(tagSTATETABLE *table, tagFUNC *func)
{
    unsigned char defer = DeferSymbolEmission;
    int align = defer ? 4 : 0;
    tagSYMTAB *tab;
    if (defer)
        tab = Symtab0;
    else
        tab = ((ThreadState *)((void **)__readfsdword(0x2c))[_tls_index])->field_f6fc;
    tagSYMBOL *name = newnametabwithname(0, tab, 6, table->count * 8, 4, align, 4, 0x80, 0, 0, 0);
    RgnMdMakeSymName(name, g_1001b428, func->field_0->field_4, 0);
    int n = 2, bits = 0;
    do {
        bits++;
    } while (n >>= 1);
    SsrChangeAlignment(name, (unsigned char)bits);
    name->field_c = *(void **)((char *)func->field_0->field_c + 0x56);
    AssociateInitSymbol(name);
    initil *init = new_init(0);
    init->field_10 = name->field_28;
    initil **p = (initil **)((char *)init + 4);
    for (int i = 0; i < table->count; i++) {
        tagSYMBOL *e = *(tagSYMBOL **)(table->entries + i * 8 + 4);
        if (e && e->field_4[0] == 7) {
            *p = new_init(1);
            (*p)->field_1a = 1;
            (*p)->field_c = 4;
            (*p)->field_8 = 2;
            __int64 v = ((__int64 *)table->entries)[i];
            *(__int64 *)&(*p)->field_e = v;
            p = (initil **)InitCreateSymbolicSubrec(p, *(tagSYMBOL **)e->field_48, table->count + 4,
                                                   4, 0x12);
        } else {
            *p = new_init(1);
            (*p)->field_1a = 1;
            (*p)->field_c = 4;
            (*p)->field_8 = 2;
            __int64 v = ((__int64 *)table->entries)[i];
            *(__int64 *)&(*p)->field_e = v;
            *p = new_init(1);
            (*p)->field_1a = 1;
            (*p)->field_c = 4;
            (*p)->field_8 = 2;
            *(int *)&(*p)->field_e = 0;
            *(int *)((char *)*p + 0x12) = 0;
            p = (initil **)((char *)*p + 4);
        }
    }
    put_init(init);
    to_be_emitted(name, (name->field_36 >> 5) & 1);
    if (DeferSymbolEmission)
        putsym(Symtab0, name, 2);
    return name;
}



