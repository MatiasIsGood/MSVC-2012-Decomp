// p2symtab.obj: the symbol table's name lookup by string.
// build: /Oi

class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;

// The four bytes of flags at 0x3b, read field by field.
struct SymbolFlags3b {
    unsigned : 5;
    unsigned symclass : 4;      // bits 5-8
    unsigned : 23;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;            // 0x00
    char *name;                 // 0x04
    char field_8[4];            // 0x08
    tagSYMBOL *field_c;         // 0x0c
    char field_10[0x10];        // 0x10
    unsigned flags;             // 0x20
    char field_24[4];           // 0x24
    unsigned long hash;         // 0x28
    char field_2c[8];           // 0x2c
    unsigned char field_34;     // 0x34
    unsigned char field_35;     // 0x35
    unsigned char flags36;      // 0x36
    char field_37[4];           // 0x37
    union {
        unsigned flags_3b;      // 0x3b
        SymbolFlags3b flags3b;
    };
    char field_3f[4];           // 0x3f
    unsigned long field_43;     // 0x43
};
#pragma pack(pop)

struct tagSYMTAB {
    tagSYMBOL *buckets[0x400];
};

enum tagMEMPOOL { MEMPOOL_ZERO = 0 };
enum PutSymFlags { PUT_DEFAULT = 0 };

extern tagSYMTAB Symtab0;
extern tagSYMBOL *g_103ea220[0x80];
extern const unsigned short g_10018870[];

unsigned long __fastcall ModHashName(const char *name);
char *__fastcall pstrdup(const char *text, tagMEMPOOL pool);
tagSYMBOL *__fastcall newnametabwithname(char *name, tagSYMTAB *table, unsigned kind,
                                         long size, unsigned short type, tagMEMPOOL pool,
                                         int storage, unsigned long flags,
                                         unsigned char alignment, int insert, int);
tagSYMBOL *putsym(tagSYMTAB *table, tagSYMBOL *sym, PutSymFlags flags);
void __fastcall to_be_emitted(tagSYMBOL *sym, int secondary);
void assert(const unsigned short *expr, int line);
extern "C" int __cdecl strcmp(const char *, const char *);

// @ 0x1019cce0 open 75% frame: the original aligns the stack with and esp,-8 (decided by the whole-program link), keeps the symbol-table lock in ebx and reads the name entry again after the search; this one-file build does none of that
tagSYMBOL *__fastcall libname(char *name, unsigned kind, long size, int flag)
{
    rwlock *lock = global_symtab_lock;
    lock->AcquireExclusive();
    unsigned hash = ModHashName(name) & 0x7f;
    unsigned bucket = hash;
    while (g_103ea220[bucket] && strcmp(g_103ea220[bucket]->name, name)) {
        bucket = (bucket + 1) & 0x7f;
        if (bucket == hash)
            assert(g_10018870, 0x172a);
    }
    tagSYMBOL *sym = g_103ea220[bucket];
    if (!sym) {
        sym = newnametabwithname(pstrdup(name, (tagMEMPOOL)4), &Symtab0, kind, size, 2,
                                 (tagMEMPOOL)4, 2, 0, 0, 0, 1);
        sym->field_35 = 0x59;
        switch (sym->flags3b.symclass) {
        case 2:
            break;
        default:
            sym->flags |= 0x2000;
            break;
        }
        sym = putsym(&Symtab0, sym, PUT_DEFAULT);
        g_103ea220[bucket] = sym;
    }
    if (flag)
        to_be_emitted(sym, (sym->flags36 >> 5) & 1);
    lock->Release();
    return sym;
}

// ---------------------------------------------------------------------------
// sdsu.obj: removing a definition whose result nothing reads.
#include "tuple.h"

// A symbol as the SDSU code reads it.
struct tagSYM {
    char field_0[8];            // 0x00
    unsigned char field_8;      // 0x08
    char field_9[3];
    tagSYM *field_c;            // 0x0c
    char field_10[8];           // 0x10
    Tuple *definition;         // 0x18
    char field_1c[4];
    unsigned long field_20;    // 0x20
    unsigned long field_24;    // 0x24
    unsigned long field_28;    // 0x28
};

extern TupleType g_103f336c;

int __fastcall SduCheckSafeToRemove(Tuple *a, Tuple *b);
Tuple *__fastcall SduRemoveNoEffect(Tuple *t, int flag);
int __fastcall remove_tmpreg(Tuple *t, Tuple *d);

// Returning the mask by value keeps the full-width `and eax, 6` (docs/codegen.md).
static __forceinline unsigned RegOrMemMask(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The public name of this helper has a second argument the original call sites leave out.
#pragma warning(disable: 4483)
extern "C" void __fastcall __identifier("?Remove@Tuple@@SIXPAV1@H@Z")(Tuple *t);

__forceinline void Remove(Tuple *t)
{
    __identifier("?Remove@Tuple@@SIXPAV1@H@Z")(t);
}

// @ 0x10184c00 open 95% regalloc: two compares keep their operands in the original (byte [sym+8] against cl, [def+0xc] against al); the block order differs too
Tuple *__fastcall SduRemoveNoEffectDef(Tuple *t)
{
    Tuple *def = t->sym->definition;
    Tuple *dst = Tuple::FindDstSym(def, t->sym);
    if (SduCheckSafeToRemove(def, dst)) {
        Tuple *next;
        for (Tuple *p = def->dst; p; p = next) {
            next = p->next;
            if (p == dst)
                continue;
            if (p->kind == 1 && p->sym->field_8 == 1)
                continue;
            if (!RegOrMemMask(p))
                break;
            if (!p->sym->definition)
                break;
            Tuple *out;
            Tuple *use = Tuple::FindUseSym(def, p->sym, &out);
            if (use->opcode == 0x577) {
                Tuple::RemoveDst(def, p);
                Remove(use);
            } else {
                Tuple *reg = Tuple::FindReg(def->src, p->reg);
                Tuple::ReplaceSrc(use, out, reg);
                Tuple::RemoveDst(def, p);
                Tuple *tmp = Tuple::MakeTmpVar(reg->type);
                Tuple::ReplaceSrc(def, reg, tmp);
            }
        }
        return SduRemoveNoEffect(def, 0);
    }
    if ((unsigned long)def->opcode > 0 && (unsigned long)def->opcode < 0x4f5 && def->kind == 0xc) {
        unsigned char k = dst->kind;
        if (!(RegOrMemMask(dst) && dst->sym->definition && Tuple::FindReg(def->src, dst->reg))) {
            if (k == 1 && dst->reg && dst->reg->field_8 == k) {
                dst->sym = dst->reg;
            } else {
                Tuple *e = Tuple::MakeExcept(0x577, g_103f336c);
                Tuple::AppendSrc(e, dst);
                Tuple::InsertAfter(def, e);
            }
            return def;
        }
    }
    if (def->kind == 0xe || def->kind == 0x12) {
        remove_tmpreg(def, dst);
    } else {
        Tuple *tmp = Tuple::MakeTmpVar(dst->type);
        if (remove_tmpreg(def, dst))
            Tuple::AppendDst(def, tmp);
    }
    return def;
}

// ---------------------------------------------------------------------------
// gz.obj: emitting the symbols of the run-time checks.
#include <string.h>

struct tagFUNC {
    char field_0[0x18];
    tagSYMTAB *symbols;         // 0x18
};

struct initil {
    int kind;                  // 0x00
    initil *subrecord;         // 0x04
    initil *next;              // 0x08
    char field_c[4];
    unsigned long field_10;    // 0x10
};

enum INIT_TYPE { INIT_ZERO = 0 };

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct SymbolEmission {
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};

extern tagSYMTAB Symtab0;
extern char *g_100163a4;
extern __declspec(thread) char tls_0[];
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char *dst, unsigned size, const char *src);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char *dst, unsigned size, const char *src);

char *__fastcall getmem(unsigned pool, unsigned size);
unsigned long __fastcall newkey();
tagSYMBOL *__fastcall libentry(const char *name, int type, unsigned long flags);
initil *__fastcall new_init(INIT_TYPE type);
initil **__fastcall InitCreateSymbolicSubrec(initil **pp, tagSYMBOL *sym, long off, char size, INIT_TYPE type);
initil *__fastcall put_init(initil *init, tagSYMBOL *sym);
void __fastcall SsrSegmap(tagSYMBOL *sym, int seg);

// The public name of newcomdat has a last argument the original call site leaves out.
#pragma warning(disable: 4483)
extern "C" tagSYMBOL *__fastcall __identifier("?newcomdat@@YIPAUtagSYMBOL@@PAD0KHHPAU1@H@Z")(char *name, char *className, unsigned long key, int, int, tagSYMBOL *sym);

__forceinline tagSYMBOL *newcomdat(char *name, char *className, unsigned long key, int a, int b, tagSYMBOL *sym)
{
    return __identifier("?newcomdat@@YIPAUtagSYMBOL@@PAD0KHHPAU1@H@Z")(name, className, key, a, b, sym);
}

// @ 0x1018dec0 open 81% frame: the original aligns the stack with and esp,-8 (decided by the whole-program link) and keeps its locals esp-relative; the buffer stays in ebx there
void __fastcall RtcEmitSymb(const char *name, char *className, tagSYMBOL *sym)
{
    tagSYMTAB *table;
    if (SymbolEmission::DeferSymbolEmission.value)
        table = (*(tagFUNC **)(tls_0 + 0xdcd0))->symbols;
    else
        table = &Symtab0;
    unsigned size = *(unsigned short *)(tls_0 + 0xdca0) & 0xfff;
    unsigned len = strlen(name) + strlen(className) + 1;
    char *buf = getmem(4, len);
    strcpy_s(buf, len, name);
    strcat_s(buf, len, className);
    tagSYMBOL *comdat = newcomdat(buf, g_100163a4, newkey(), 4, 2, sym);
    tagSYMBOL *entry = libentry(name, 0, 0);
    initil *init = new_init(INIT_ZERO);
    tagSYMBOL *nametab = newnametabwithname(buf, table, 3, size, 2,
        SymbolEmission::DeferSymbolEmission.value ? (tagMEMPOOL)4 : MEMPOOL_ZERO, 4, 0xa0, 0, 0, 1);
    comdat->field_43 = size;
    nametab->field_c = comdat;
    init->field_10 = nametab->hash;
    SsrSegmap(nametab, 0);
    InitCreateSymbolicSubrec(&init->subrecord, entry, 0, size, (INIT_TYPE)2);
    put_init(init, nametab);
    to_be_emitted(nametab, (nametab->flags36 >> 5) & 1);
    putsym(table, nametab, PUT_DEFAULT);
    putsym(&Symtab0, comdat, PUT_DEFAULT);
}
