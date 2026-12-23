// coff.obj: the COFF section id of a segment, created once.
// Logic from the 2005 reference (MSVC-2005-Decomp/c2/coff.c:1064), layouts from this object.

struct tagSYMBOL;
struct SECTNODE;
struct tagCOFF_VIRTSECT;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    void *name;                     // 0x04
    void *field_8;                  // 0x08
    char field_c[0x14];
    unsigned flags;                 // 0x20
    int field_24;                   // 0x24
    int key;                        // 0x28
    char field_2c[8];
    unsigned char kind;             // 0x34
    char field_35[6];
    unsigned attributes;            // 0x3b
    char field_3f[4];
    int field_43;                   // 0x43
    char field_47[4];
    unsigned char field_4b;         // 0x4b
    unsigned char cls;              // 0x4c
    unsigned char field_4d;         // 0x4d
    long section;                   // 0x4e
    int field_52;                   // 0x52
    int field_56;                   // 0x56
    int field_5a;                   // 0x5a
    tagSYMBOL *field_5e;            // 0x5e
    unsigned char field_62;         // 0x62
};
#pragma pack(pop)

struct SECTNODE {
    SECTNODE *next;
    tagSYMBOL *seg;
};

struct tagCOFF_PHYSSECT { char field_0[0xc]; };
struct tagCOFF_VIRTSECT {
    tagCOFF_PHYSSECT *physical;     // 0x00
    void *name;                     // 0x04
    unsigned long flags;            // 0x08
    unsigned long offset;           // 0x0c
    unsigned index;                 // 0x10
    unsigned short field_14;        // 0x14
    unsigned char field_16;         // 0x16
    char field_17[1];
    int field_18;                   // 0x18
    int field_1c;                   // 0x1c
};
struct SectionTable {
    void *root;                     // 0x0
    long count;                     // 0x4
};

struct Module {
    char field_0[0x362];
    unsigned char field_362;        // 0x362
    char field_363[0x31];
    int field_394;                  // 0x394
};
extern __declspec(thread) Module *tls_850;

extern SECTNODE *g_103e5f60[16];
extern SectionTable *g_103e6fdc;
extern void *(__fastcall *g_103e6fb4)(unsigned);
extern tagSYMBOL *Drectve;
extern int Seg_align;

void *__fastcall getmem(int pool, unsigned size);
int __fastcall GetSegmentType(tagSYMBOL *seg);
void __fastcall SsrMapSectionAttributes(tagSYMBOL *seg, void **name, unsigned long *flags);
long __fastcall CoffCreateSection(char *name, unsigned long flags, int arg);
void __fastcall CoffOpenSection(long id, unsigned long flags, tagSYMBOL *seg);
void __fastcall Add(void *tree, long key, tagCOFF_VIRTSECT *value);

static __forceinline unsigned char coff_comdat_type(unsigned char c)
{
    switch (c) {
    case 2: return 2;
    case 1: return 1;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    case 8: return 8;
    default: __assume(0);
    }
}

static __forceinline int GetSegmentAlign(int type, tagSYMBOL *seg)
{
    switch (type) {
    case 0: return Drectve->field_43;
    case 0xa: return 2;
    case 0x12:
        if (tls_850->field_394 & 0x400000) {
            if (tls_850->field_362 != 0)
                return Seg_align;
            return 0x10;
        }
        return 4;
    case 0x1b: return 1;
    case 0x20: return 2;
    default: return seg->field_43;
    }
}

static __forceinline void add_section(tagSYMBOL *sym)
{
    SECTNODE *item = (SECTNODE *)getmem(10, sizeof(SECTNODE));
    item->seg = sym;
    unsigned bucket = sym->key & 15;
    item->next = g_103e5f60[bucket];
    g_103e5f60[bucket] = item;
}

static __forceinline long CoffCreateComdatSection(char *name, unsigned long flags,
                                                  unsigned char comdat, long assoc, int arg)
{
    tagCOFF_VIRTSECT *v = (tagCOFF_VIRTSECT *)g_103e6fb4(0x20);
    v->field_1c = 0;
    v->field_14 |= 8;
    v->flags = flags | 0x1000;
    v->field_18 = assoc;
    v->name = name;
    v->field_16 = comdat;
    long id = ++g_103e6fdc->count;
    Add(g_103e6fdc, id, v);
    v->index = id;
    return id;
}

// @ 0x10122350 open 74% regalloc: frame 0x14 against the original's 0xc (seg in ebx not edi, id spilled, comdat type kept in a stack byte instead of bl) plus the profile's block order; the alignment switch, comdat section creation and section registration logic are reconstructed
long __fastcall coff_sectid(tagSYMBOL *seg)
{
    long id = seg->section;
    if (id == 0) {
        char *name;
        unsigned long flags;
        long assoc = 0;

        if (!(seg->field_4d & 4))
            seg->field_43 = GetSegmentAlign(GetSegmentType(seg), seg);
        SsrMapSectionAttributes(seg, (void **)&name, &flags);
        if (seg->field_4b == 7) {
            if (seg->field_62 == 5) {
                if (seg->field_5e->section == 0)
                    coff_sectid(seg->field_5e);
                assoc = seg->field_5e->section;
            } else if (seg->field_62 == 8) {
                assoc = seg->field_5e->field_24;
            }
            id = CoffCreateComdatSection(name, flags | 0x1000, coff_comdat_type(seg->field_62), assoc, 8);
        } else {
            id = CoffCreateSection(name, flags, 8);
        }
        seg->section = id;
        CoffOpenSection(id, flags, seg);
        add_section(seg);
    }
    return id;
}





