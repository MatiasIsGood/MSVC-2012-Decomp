// @ 0x10107bb0 open 80%
// build: ltcg /Ob1
// WpaCollectCallMemRefAlignParamInfo: for a call to a trackable function, records
// the memory-reference alignment of each parameter, or clears what cannot be tracked.

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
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
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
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
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first;
    Tuple *last;
    char field_24[0x94];
    unsigned number;
};
struct tagFUNCINFO {
    char field_0[0x2c];
    void *field_2c;
    int field_30;
    int field_34;
    char field_38[0x7a];
    unsigned char field_b2;
    char field_b3[0x49];
    unsigned field_fc;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[0x10];
    unsigned char kind;             // 0x34
    char field_35[6];
    unsigned attributes;            // 0x3b
    char field_3f[0x19];
    tagFUNCINFO *info;              // 0x58
    char field_5c[0x4e];
    tagSYMBOL *original;            // 0xaa
    unsigned flags_ae;              // 0xae
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagBLOCK *entry;
    char field_c[0xdc];
    unsigned field_e8;
};
extern const unsigned long g_10001a40[];
extern int PogoMasterFlag;
extern int Ltcg;
extern int g_103fa1b0;
extern int g_103e78a4;

struct ThreadState {
    char field_0[0x850];
    void *module;                  // 0x850
    char field_854[0x11564 - 0x854];
    char *field_11564;             // 0x11564
    char field_11568[0x123f4 - 0x11568];
    int field_123f4;               // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;
struct ModuleFlags { char pad[0x398]; unsigned flags; };

static __forceinline int IsFixedReg(Tuple *leaf)
{
    tagSYM *reg = leaf->reg;
    return reg && reg->kind == 1 && (g_10001a40[reg->number] & 4);
}

struct tagWPARANGEDESC;
struct tagWPACONSTINFO;
struct tagWPARANGEPARAMINFO { unsigned char count; };
struct tagWPAALIGNPARAMINFO { unsigned char field_0; unsigned char count; unsigned char entries[1]; };

// The real bodies: what they leave in ecx and edx decides this caller's registers.
__declspec(noinline) int WpaEntryMightBeTrackable(tagSYMBOL *sym)
{
    if (!sym || sym->kind != 4 || !(sym->attributes & 0x8000))
        return 0;
    return !(sym->flags & 0x2400);
}
__declspec(noinline) int MscCanReorderParams(tagSYMBOL *sym)
{
    if (g_103fa1b0 == 1 && (sym->flags_ae & 0x400))
        sym = sym->original;
    return !(sym->flags & 0x2440);
}
int MscNumActualParameters(Tuple *);
int MscNumFormalParameters(tagSYMBOL *);
tagWPAALIGNPARAMINFO *WpaEntryMemRefAlignParamInfo(tagSYMBOL *);
int WpaWpaParamHasKnownMemRefAlign(unsigned, tagSYMBOL *, unsigned char *);
void WpaClearMemRefAlignParamInfo(tagSYMBOL *, unsigned char, unsigned char);
void WpaClearEntryMemRefAlignParamInfo(tagSYMBOL *);
struct tagBV;
tagBV *BvAllocPbv(int);
void SbvSetBit(tagBV *, unsigned long);
int SbvTestBit(tagBV *, unsigned long);
void SbvFree(tagBV *);
char *getmem(unsigned, unsigned);

void WpaCollectCallMemRefAlignParamInfo(Tuple *call, tagSYMBOL *sym)
{
    unsigned char index = 0;
    if (tls_0.field_123f4 != 0) {
        if (((ModuleFlags *)tls_0.module)->flags & 1)
            return;
    }
    if (PogoMasterFlag == 1 || !sym || !Ltcg)
        return;
    if (!WpaEntryMightBeTrackable(sym))
        return;
    if (!MscCanReorderParams(sym))
        return;
    if (MscNumActualParameters(call) != MscNumFormalParameters(sym)) {
        if (sym->info)
            sym->info->field_34 = 0;
        return;
    }
    tagWPAALIGNPARAMINFO *info = WpaEntryMemRefAlignParamInfo(sym);
    if (!info)
        return;
    for (Tuple *arg = call->src->next; arg; arg = arg->next) {
        if (!((1 << arg->kind) & 6))
            continue;
        Tuple *def = arg->sym->def;
        if (!def || (def->opcode != 0x50d && def->opcode != 0x524))
            continue;
        if (def->opcode == 0x50d) {
            Tuple *dst = def->dst;
            if ((1 << dst->kind) & 0x66) {
                if (dst->kind == 1 && dst->reg && dst->reg->kind == 1) {
                    unsigned defNo = dst->field_14 >> 2;
                    if (defNo != 0) {
                        unsigned char limit = info->entries[index * 2 + 1];
                        unsigned char value = tls_0.field_11564[defNo];
                        if (limit >= value) {
                            if (value != 0)
                                info->entries[index * 2 + 1] = value;
                        }
                    }
                }
            }
        }
        index++;
    }
    tagBV *seen = BvAllocPbv(9);
    unsigned char count = 0;
    for (Tuple *arg = call->src->next; arg; arg = arg->next) {
        if (!((1 << arg->kind) & 6))
            continue;
        Tuple *def = arg->sym->def;
        if (!def || (def->opcode != 0x50d && def->opcode != 0x524))
            continue;
        if (def->opcode == 0x50d) {
            Tuple *dst = def->dst;
            if (((1 << dst->kind) & 0x66) && dst->kind == 1 && dst->reg && dst->reg->kind == 1) {
                unsigned defNo = dst->field_14 >> 2;
                if (defNo != 0 && tls_0.field_11564[defNo] != 0) {
                    SbvSetBit(seen, count);
                    count++;
                }
            }
        }
    }
    unsigned char n = 0;
    for (Tuple *arg = call->src->next; arg; arg = arg->next) {
        if (!((1 << arg->kind) & 6))
            continue;
        Tuple *def = arg->sym->def;
        if (!def || (def->opcode != 0x50d && def->opcode != 0x524))
            continue;
        if (def->opcode == 0x50d) {
            Tuple *dst = def->dst;
            if (((1 << dst->kind) & 0x66) && dst->kind == 1 && dst->reg && dst->reg->kind == 1) {
                unsigned defNo = dst->field_14 >> 2;
                if (defNo != 0 && SbvTestBit(seen, count) && tls_0.field_11564[defNo] != 0) {
                    info->entries[n * 2] = count + 1;
                    info->entries[n * 2 + 1] = tls_0.field_11564[defNo];
                    n++;
                    if (n == info->field_0)
                        break;
                }
            }
        }
    }
    if (info->field_0 != 0) {
        unsigned char *array = (unsigned char *)getmem(0x12, info->field_0 * 2 + 2);
        info->entries[0] = array[0];
        if (info->field_0 == 0)
            SbvFree(seen);
        else {
            for (unsigned char i = 0; i < info->field_0; i++) {
                SbvSetBit(seen, i);
            }
        }
    }
}
