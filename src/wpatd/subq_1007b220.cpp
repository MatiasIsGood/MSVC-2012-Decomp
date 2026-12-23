// build: ltcg
// @ 0x1007b220 open 82% regalloc: tls_index/fs:[0x2c] registers swapped, f kept in esi not edi, fixed-reg check not moved to the cold block 82%
// WpaTDPrepareFuncForRangePropAnalysis from wpatd.obj: the value ranges the call graph
// recorded for the formals, indexed by the formal's SSA name (2005 reference wpatd.c).
// TLS is reached the way the original does: fs:[0x2c] -> tls_index slot -> block base;
// __declspec(thread) would emit fs:[0] instead (see src/globopt/symavail.cpp).
// The helpers are defined here so LTCG can see which registers they keep.

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagWPARANGEDESC;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *FindNext(Tuple *, unsigned char);
};

struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};

struct tagWPARANGEPARAMINFO {
    unsigned char param;
    char field_1[3];
    tagWPARANGEDESC *range;
};

struct tagFUNCINFO {
    char field_0[0xb2];
    unsigned char field_b2;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x58];
    tagFUNCINFO *info;                          // 0x58
};
#pragma pack(pop)

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                               // 0x1c
};

struct tagFUNC {
    tagSYMBOL *sym;                             // 0x00
    int field_4;                                // 0x04
    tagBLOCK **blocks;                          // 0x08
};

extern int tls_index;                           // the module's TLS slot index
extern tagWPARANGEDESC **g_103f9860;             // WpaSSARangeTab
extern const unsigned long RegAttrib[];
extern "C" unsigned long __readfsdword(unsigned long offset);
char *__fastcall getmem(unsigned pool, unsigned size);

__declspec(noinline) Tuple *Tuple::FindNext(Tuple *t, unsigned char kind)
{
    for (; t != 0; t = t->next)
        if (t->kind == kind)
            break;
    return t;
}

tagWPARANGEPARAMINFO *WpaEntryRangeParamInfo(tagSYMBOL *sym)
{
    if (sym == 0 || sym->info == 0)
        return 0;
    return (tagWPARANGEPARAMINFO *)sym->info;
}

tagWPARANGEDESC *WpaGetRangeParameterInfo(tagWPARANGEPARAMINFO *info, unsigned pos)
{
    int i = 0;
    while (info[i].param != 0 && info[i].param != pos)
        ++i;
    return info[i].range;
}

void __fastcall WpaTDPrepareFuncForRangePropAnalysis(tagFUNC *f)
{
    int ssaDefOrdinal = *(int *)((char *)((void **)__readfsdword(0x2c))[tls_index] + 0x114dc);
    tagWPARANGEDESC **tab = (tagWPARANGEDESC **)getmem(0, ssaDefOrdinal * 4 + 4);
    tagWPARANGEPARAMINFO *info;

    g_103f9860 = tab;
    info = WpaEntryRangeParamInfo(f->sym);
    if (info == 0 || info->param == 0)
        return;
    if (f->sym != 0 && f->sym->info != 0 && (f->sym->info->field_b2 & 3) != 0) {
        unsigned pos = f->field_4 != 0 ? 2 : 1;
        Tuple *formal = Tuple::FindNext((*f->blocks)->first, 0x17);
        for (; formal != 0; formal = formal->next) {
            if ((1 << formal->kind) & 0x66) {
                if (formal->kind == 1 && (RegAttrib[formal->reg->number] & 4))
                    continue;
                unsigned number = (unsigned)formal->field_14 >> 2;
                if (number != 0)
                    g_103f9860[number] = WpaGetRangeParameterInfo(info, pos);
            }
        }
    }
}
