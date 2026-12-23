// coff: create (once) the COFF section of a segment and register it in the section table.
// @ 0x10122350 open 59% inline: the 2012 source inlines the section-node creation (allocator through g_103e6fb4, Add, comdat jump table) that we still write as calls; profile block order 59%

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    unsigned long section_size;    // 0x18
    char field_1c[12];
    unsigned long key;             // 0x28
    char field_2c[0x17];
    unsigned alignment;            // 0x43
    char field_47[7];              // 0x47
    long section;                  // 0x4e
    unsigned long characteristics; // 0x52
    char field_56[8];              // 0x56
    tagSYMBOL *other;              // 0x5e
    unsigned char comdat;          // 0x62
};
#pragma pack(pop)

struct section_s {
    section_s *next;
    tagSYMBOL *symbol;
};

extern section_s *g_103e5f60[16];
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Drectve;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> Seg_align;
extern AccessControlled<int, ValidateNoWorkerWrite> ForceFuncAlign, PogoMasterFlag;

struct tagMOD {
    char field_0[0x362];
    bool field_362;
    char field_363[0x31];
    unsigned flags;                // 0x394
};
struct ThreadState {
    char field_0[0x850];
    tagMOD *module;                // 0x850
    char field_854[0xdd08 - 0x854];
    int field_dd08;                // 0xdd08
    char field_dd0c[0x10740 - 0xdd0c];
    int field_10740;               // 0x10740
    char field_10744[0x123f4 - 0x10744];
    int field_123f4;               // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;

int __fastcall GetSegmentType(tagSYMBOL *seg);

static __forceinline unsigned SegmentAlign(int type, tagSYMBOL *seg, int function)
{
    if (type) {
        if (type == 0x12) {
            if (function && tls_0.field_dd08)
                return Seg_align.value;
            return 1;
        }
        if (type == 0xa)
            return Drectve.value->alignment;
        if (type == 0x1b)
            return 0x10;
        if (type == 0x20)
            return 2;
        return seg->alignment;
    }
    if (function && tls_0.field_123f4)
        return 4;
    if (function && (tls_0.field_dd08 || ForceFuncAlign.value || PogoMasterFlag.value == 2 && tls_0.field_10740))
        return Seg_align.value;
    if ((tls_0.module->flags & 0x400000) && !function && tls_0.module->field_362)
        return Seg_align.value;
    return 4;
}
void __fastcall SsrMapSectionAttributes(tagSYMBOL *seg, char **name, unsigned long *flags);
long __fastcall CoffCreateSection(char *name, unsigned long flags, long assoc);
void __fastcall CoffOpenSection(long id, unsigned long flags, tagSYMBOL *seg);
char *getmem(unsigned pool, unsigned size);
long __fastcall coff_sectid(tagSYMBOL *seg);

// The comdat selection kind of a segment as IMAGE_COMDAT_SELECT_*.
static __forceinline unsigned char ComdatType(unsigned char t)
{
    switch (t) {
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    case 8: return 8;
    }
    return 0;
}

long __fastcall coff_sectid(tagSYMBOL *seg)
{
    if (seg->section != 0)
        return seg->section;

    long id;
    section_s *n;
    unsigned h;
    char *name;
    unsigned long flags;
    long assoc;

    seg->alignment = SegmentAlign(GetSegmentType(seg), seg, *(unsigned char *)((char *)seg + 0x4d) & 4);
    SsrMapSectionAttributes(seg, &name, &flags);
    if (*(unsigned char *)((char *)seg + 0x4b) == 7) {
        assoc = 0;
        if (seg->comdat == 5) {
            assoc = coff_sectid(seg->other);
        } else if (seg->comdat == 8) {
            assoc = seg->other->key;
        }
        id = CoffCreateSection(name, flags | 0x1000, assoc);
    } else {
        id = CoffCreateSection(name, flags, 0);
    }
    seg->section = id;
    CoffOpenSection(id, flags, seg);
    n = (section_s *)getmem(10, sizeof(section_s));
    n->symbol = seg;
    h = seg->key & 0xf;
    n->next = g_103e5f60[h];
    g_103e5f60[h] = n;
    return seg->section;
}
