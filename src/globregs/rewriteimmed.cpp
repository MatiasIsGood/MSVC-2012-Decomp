// build: ltcg
// Turn an immediate operand into a reference to a global register (globregs.obj).
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(immediate)

struct tagSYM;
enum tagMEMPOOL { DEFAULT_POOL = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short size() const { return bits & 0xfff; }
};

// The Copy call takes a tagMEMPOOL. The generic tuple header declares an int.
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char pad_d[3];
    TupleType type;
    char pad_14[0x10];
    union { tagSYM *sym; unsigned field_24; };   // 0x24
    __int64 immediate;                       // 0x28

    unsigned char get_kind();
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *, Tuple *, Tuple *);
    static void Free(Tuple *);
};

// The out-of-line accessor in tupleGetSet/operands.cpp allows LTCG to
// keep a lookup pointer live across the call.
__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }

struct ImmedInfo {
    unsigned long index;
    char pad_4[8];
    tagSYM *globreg;
    char pad_10[8];
};

struct tagSYM {
    TupleType type;
    char pad_4[4];
    unsigned char kind;
    unsigned char flags;
    char pad_a[2];
    tagSYM *base;
    char pad_10[0x14];
    int size;                                // 0x24
    char pad_28[4];
    Tuple *value;                            // 0x2c
    unsigned char alignment;
    char pad_31[7];
    ImmedInfo *info;                         // 0x38
    char pad_3c[0x28];
};

struct tagIMMEDHASH {
    tagIMMEDHASH *next;
    tagSYM *sym;
    char pad_8[0x20];
};

extern __declspec(thread) tagIMMEDHASH *tls_dfa0[64];
extern __declspec(thread) tagSYM tls_df34;    // dummy register

unsigned GrgImmedTupleHash(Tuple *, tagSYM *);
tagIMMEDHASH *GrgAddToImmedHashTable(tagSYM *, unsigned);
tagSYM *GrgNewGlobreg(tagSYM *);
unsigned char MscRestrictAlign(TupleType, unsigned char);
char *getmem(unsigned pool, unsigned size);

static __forceinline unsigned char EncodeAlignment(unsigned bytes)
{
    unsigned log = 0;
    while (bytes >>= 1)
        ++log;
    return (unsigned char)log + 1;
}

// @ 0x10188c00 open 96% regalloc: the lookup keeps the chain in edi and the value in edx, opposite to the original. The hash call also sets a spare argument and the fallback alignment loop stays hot.
Tuple *GrgRewriteImmedAsReg(Tuple *instr, Tuple *src, unsigned long *count)
{
    unsigned hash = GrgImmedTupleHash(src, 0);
    tagIMMEDHASH *entry;
    tagSYM *sym;
    Tuple *value;
    entry = tls_dfa0[hash];
    unsigned char kind = Read_kind(src);
    for (; entry; entry = entry->next) {
        sym = entry->sym;
        value = sym->value;
        if (Read_kind(value) != kind)
            continue;
        unsigned char srcKind = src->get_kind();
        if (srcKind == 7) {
            if (Read_immediate(value) == Read_immediate(src))
                break;
        } else if (srcKind == 3) {
            if (value->sym == src->sym)
                break;
        } else if (value->field_24 == src->field_24)
            break;
    }

    if (entry) {
        sym->flags |= 0x10;
        if (sym->type.size() < src->type.size()) {
            // A matching integer already has the same 64-bit payload.
            if (Read_kind(value) == 7) {
                value->immediate = Read_immediate(src);
            }
            sym->type = src->type;
        }
    } else {
        sym = (tagSYM *)getmem(DEFAULT_POOL, sizeof(tagSYM));
        sym->kind = 13;
        sym->type = src->type;
        sym->value = Tuple::Copy(src, DEFAULT_POOL);
        sym->base = sym;
        sym->size = 8;
        sym->info = (ImmedInfo *)getmem(15, sizeof(ImmedInfo));
        unsigned long index = *count;
        sym->info->index = index;
        *count = index + 1;
        GrgAddToImmedHashTable(sym, hash);
        sym->info->globreg = GrgNewGlobreg(sym);
        // Reading the size in the condition preserves the separate mask test.
        unsigned size = sym->type.size();
        unsigned char align = sym->type.size() ? EncodeAlignment(size * 2 - 1) : EncodeAlignment(8);
        sym->alignment = MscRestrictAlign(sym->type, align);
    }

    Tuple *reg = Tuple::MakeReg(0x4fb, src->type, sym, &tls_df34);
    Tuple *replacement = Tuple::ReplaceAndUnlinkSrc(instr, src, reg);
    Tuple::Free(src);
    return replacement;
}
