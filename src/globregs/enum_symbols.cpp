// Number representatives and their equivalents for the global-register pass.
class TupleType {
public:
    unsigned bits;
    int GetIndex() const;
    unsigned BaseType() const { return (bits >> 12) & 31; }
};
enum tagMEMPOOL { MP_9 = 9 };
struct tagBV {
    void *head;
    unsigned char pool;
};
struct tagSBV {
    unsigned base;
    unsigned low;
    unsigned high;
    tagSBV *next;
};
struct Candidate {
    unsigned long index;
    tagBV *members;
    char pad_8[0x10];
};

// The flags on the referenced symbol are an unaligned dword.
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x3b];
    unsigned flags;
};
#pragma pack(pop)

struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned char kind;
    unsigned char flags_9;
    unsigned char flags_a;
    char pad_b;
    tagSYM *representative;
    tagSYM *next;
    char pad_14[4];
    void *field_18;
    char pad_1c[8];
    unsigned size;
    char pad_28[0x10];
    Candidate *info;
    tagSYM *map;
    char pad_40[4];
    unsigned char flags_44;
    char pad_45[0x1f];
};
struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    unsigned field_8;
    tagSYM symbols[1];
};
struct SymTable {
    char pad_0[0x10];
    SymChunk *head;
};
extern __declspec(thread) SymTable *tls_11534;
extern __declspec(thread) unsigned tls_e0a4;
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) unsigned char tls_df30;
extern __declspec(thread) tagBV *tls_df2c;
extern __declspec(thread) tagBV *tls_df28;
extern const int g_10002820[];
extern const unsigned __int64 BIT_masks[];
extern const unsigned g_100013b4[];

tagSYM *__fastcall FindMapSym(tagSYM *, tagSYM *);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvOr(tagBV *, tagBV *);
char *__fastcall getmem(unsigned pool, unsigned size);

static __forceinline int CanEnreg(const TupleType &type)
{
    int index = type.GetIndex();
    unsigned base = type.BaseType();
    if (base == 6 || base == 7) {
        unsigned short size = (unsigned short)(type.bits & 0xfff);
        if (size && size <= 8 && !((type.bits & 0xfff) & ((type.bits & 0xfff) - 1)) && !tls_123f4)
            return true;
    }
    return g_10002820[index];
}

static __forceinline void Number(tagSYM *s, unsigned long &next)
{
    s->info = (Candidate *)getmem(15, sizeof(Candidate));
    s->info->index = next++;
}

static __forceinline void Reject(tagSYM *sym)
{
    ++tls_e0a4;
    for (tagSYM *s = sym; s; s = s->next) {
        s->info = 0;
        s->map = 0;
    }
}

// @ 0x100e01d0 open 92% layout: rejection loop duplicated and cold FP marking inline, type index spilled
int __fastcall EnumerateSymbols(unsigned long next)
{
    tagBV *members = 0;
    tls_e0a4 = 0;
    for (SymChunk *chunk = tls_11534->head; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->symbols; sym < chunk->end; ++sym) {
            if (sym->kind == 0x10)
                continue;
            sym->flags_44 &= ~1;
            if (sym->representative != sym)
                continue;

            int collect = 0;
            switch (sym->kind) {
            case 3:
                if (sym->field_18) {
                    Reject(sym);
                    continue;
                }
                sym->flags_a &= ~2;
                break;
            case 4:
            case 5:
                if (sym->flags_9 & 2)
                    collect = 1;
                break;
            case 7:
            case 8:
                collect = 1;
                break;
            case 10:
                if (!(sym->symbol->flags & 0x400) || (sym->symbol->flags & 0x8000)) {
                    Reject(sym);
                    continue;
                }
                for (tagSYM *s = sym; s; s = s->next) {
                    if (s->size == 4)
                        Number(s, next);
                    else
                        s->info = 0;
                    s->map = 0;
                }
                continue;
            default:
                Reject(sym);
                continue;
            }

            for (tagSYM *s = sym; s; s = s->next) {
                s->map = 0;
                if (!CanEnreg(s->type)) {
                    s->info = 0;
                    continue;
                }
                if (s != sym) {
                    tagSYM *map = FindMapSym(s, sym);
                    if (map) {
                        s->map = map;
                        s->info = 0;
                        continue;
                    }
                }
                if (tls_df30 && (sym->type.BaseType() == 5 || s->type.BaseType() == 5))
                    SbvSetBit(tls_df2c, next);
                if (collect) {
                    if (!members) {
                        members = BvAllocPbv(MP_9);
                        members->pool = 9;
                    }
                    tagSBV *node = SbvGetOrAddNode(members, next);
                    unsigned bit = next & 63;
                    node->low |= (unsigned)BIT_masks[bit];
                    node->high |= g_100013b4[bit * 2];
                }
                Number(s, next);
            }
            if (members) {
                if (!sym->info)
                    sym->info = (Candidate *)getmem(15, sizeof(Candidate));
                sym->info->members = members;
                SbvOr(tls_df28, members);
                members = 0;
            }
        }
    }
    return next;
}
