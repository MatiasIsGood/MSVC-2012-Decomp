// @ 0x100f4f70 open 86% regalloc: size tests mix 16/32-bit forms, the dv slot is -0x18 vs -0x20, the profile moves the r4/assert/warning blocks to the cold area and _FMrt_r4 uses the LTCG register convention
// The read-only data symbol for a floating-point constant tuple.
#include "tuple.h"
#include "real_constant.h"

struct tagSYM;
struct tagSYMBOL;
struct tagSYMTAB;

// A register symbol: its base symbol, its type word and its real value.
struct tagSYM {
    char field_0[0xc];
    void *base;                                     // 0x0c
    unsigned type;                                  // 0x10
    char field_14[0x10];
    s_realt value;                                  // 0x24
};

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                                 // 0x20
    char field_24[4];
    unsigned long hash;                             // 0x28
};

struct tagSYMTAB {
    tagSYMBOL *buckets[0x400];
};
extern tagSYMTAB Symtab0;

// A symbol's base: the SSR it stands for.
struct tagSYMBase {
    char field_0[4];
    void *ssr;                                      // 0x04
};
#pragma pack(push, 1)
struct tagSSR {
    char field_0[0x5d];
    unsigned short count;                           // 0x5d
};
#pragma pack(pop)

enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

// An initializer record: the outer one carries a value, its subrecord the data.
#pragma pack(push, 1)
struct initil {
    int kind;                                       // 0x00
    initil *subrecord;                              // 0x04
    int field_8;                                    // 0x08
    union {
        struct { unsigned short size; char data[0xc]; };  // 0x0c size, 0x0e data
        int field_c;                                // 0x0c
        struct { char pad_10[4]; int value; };       // 0x10
    };
    int field_1a;                                   // 0x1a
};
#pragma pack(pop)

class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;

extern "C" const unsigned short g_10028858[];       // the source file's name
extern char g_100186fc[];                           // "__real@%.8x%.8x"
extern char g_100186f0[];                           // "__real@%.8x"
extern "C" int __cdecl sprintf_s(char *, unsigned, const char *, ...);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" int __cdecl _FMrt_r4(const s_realt *src, float *out);

void __fastcall MscRoundFloatToSize(Tuple *tuple);
tagSYM *__fastcall MscFindFloatConst(s_realt *value, int size);
void __fastcall MscAddFloatConstSsr(s_realt *value, tagSYMBOL *symbol, int size, long offset);
unsigned short __fastcall InterlockedSaturatedAdd16(volatile unsigned short *counter, unsigned short increment);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *sym);
char *__fastcall getmem(unsigned pool, unsigned size);
tagSYMBOL *newnametabwithname(char *name, tagSYMTAB *table, unsigned kind, long size,
                              unsigned short type, tagMEMPOOL pool, int storage, unsigned long flags,
                              unsigned char alignment, int insert, int zero);
initil *__fastcall new_init(int kind);
initil *__fastcall put_init(initil *init, tagSYMBOL *s);
tagSYMBOL *__fastcall putsym(tagSYMTAB *table, tagSYMBOL *sym, int flags);
void __fastcall warning(unsigned location, int code, ...);
void __fastcall assert(const unsigned short *expr, int line);

#define TSIZE(t) (((unsigned short)(t)->type.bits) & 0xfff)
#define TCLASS(t) ((t)->type.bits & 0x1f000)

tagSYM *__fastcall MscFloatConst(Tuple *t, bool b)
{
    tagSYM *sym;
    tagSYMBOL *nameTab;
    initil *init;
    initil *sub;
    char *nm;
    unsigned nameLen;
    s_realt dv;
    rwlock *lock;

    MscRoundFloatToSize(t);
    lock = global_symtab_lock;
    lock->AcquireExclusive();

    sym = MscFindFloatConst((s_realt *)&t->field_24, TSIZE(t));
    if (sym != 0) {
        InterlockedSaturatedAdd16(&((tagSSR *)((tagSYMBase *)sym->base)->ssr)->count, 1);
    } else {
        nameLen = TSIZE(t) * 2 + 9;
        nm = getmem(5, nameLen);
        if (TSIZE(t) == 8) {
            dv.value = *(double *)&t->field_24;
            sprintf_s(nm, nameLen, g_100186fc, ((unsigned *)&dv)[1], ((unsigned *)&dv)[0]);
        } else {
            if (TSIZE(t) != 4)
                assert(g_10028858, 0x1ba6);
            if (_FMrt_r4((s_realt *)&t->field_24, (float *)&dv) != 0 && b)
                warning(2, 0x2f4);
            sprintf_s(nm, nameLen, g_100186f0, *(unsigned *)&dv);
        }

        nameTab = newnametabwithname(nm, &Symtab0, 5, TSIZE(t), 4, (tagMEMPOOL)4, 1, 0x1a0, 0, 0, 1);
        nameTab->flags &= ~0x2000;
        MscAddFloatConstSsr((s_realt *)&t->field_24, nameTab, TSIZE(t), 0);

        init = new_init(0);
        init->field_c = 0;
        init->value = nameTab->hash;
        sub = new_init(1);
        init->subrecord = sub;
        sub->field_1a = 1;
        sub->field_8 = 5;
        sub->size = TSIZE(t);
        memcpy(sub->data, &dv, TSIZE(t));
        put_init(init, nameTab);
        sym = SymMakeUserVar(putsym(&Symtab0, nameTab, 1));
    }
    lock->Release();
    return SymMakeEquiv(sym, t->type, TSIZE(t), 0);
}
