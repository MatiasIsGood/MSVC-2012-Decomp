// Functions of batch 157: db_procinfo (dbg.obj), ProcessSegmentInits (p2symtab.obj) and
// RdrSetUnionAccess (reader.obj). Each object file sees its own layout of the shared
// records, so every function declares here what it needs.
#include "buffer.h"
#include "tuple.h"
#include "bottomup.h"

// ---------------------------------------------------------------------------
// db_procinfo (dbg.obj)
// ---------------------------------------------------------------------------

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x2c];
    unsigned field_2c;         // 0x2c
    char field_30[4];         // 0x30
    unsigned char field_34;   // 0x34
    char field_35[2];         // 0x35
    struct initil *initializer; // 0x37
    unsigned long field_3b;   // 0x3b
    unsigned char storageFlags; // 0x3f
    char field_40[0x1c];      // 0x40
    unsigned long field_5c;   // 0x5c
};
#pragma pack(pop)

extern "C" unsigned long __readfsdword(unsigned long);
extern int tls_index;

// The thread block of dbg.obj: only what db_procinfo reads.
struct ThreadBlock {
    char pad_0[0xdccc];
    struct tagFUNC *func;     // 0xdccc
    char pad_dcd0[0x123f4 - 0xdcd0];
    int stubProcessing;       // 0x123f4
};

// What tagFUNC::field_0 points at, as far as db_procinfo reads it.
union SymbolFlags3b {
    unsigned long dword;
    struct {
        unsigned long field_0 : 15;
        unsigned long isNoReturn : 1;
    } bits;
};
struct tagFuncRoot {
    char field_0[0x20];
    unsigned char field_20;   // 0x20
    char field_21[0x13];
    unsigned char field_34;   // 0x34
    char field_35[6];
    SymbolFlags3b field_3b;   // 0x3b
    char field_3f[0x19];
    void *field_58;           // 0x58
};

struct tagFUNC {
    tagFuncRoot *field_0;     // 0x00
    char field_4[0xe0];
    unsigned field_e4;        // 0xe4
};

namespace DebugInfoClasses {

using CPPCollectionClasses::Array;

template<int N>
class SymbolBuffer : public Array<unsigned char, N, PoolAlloc0> {
public:
    void AppendWord(unsigned short);
    void AppendDWord(unsigned long value)
    {
        const unsigned short *words = (const unsigned short *)&value;
        AppendWord(words[0]);
        AppendWord(words[1]);
    }
};

struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};

class DebugSSubsection {
protected:
    int kind;                                  // 0x00
    SymbolBuffer<1024> bytes;                  // 0x04
    Array<Relocation, 16, PoolAlloc0> relocations;
    void GenerateReloc(int, tagSYMBOL *, tagSYMBOL *);
};

class DebugSSymbols : public DebugSSubsection {
public:
    virtual void db_inlineSiteEnd();
private:
    void db_procinfo(tagSYMBOL *);
};

// @ 0x1011a000 open 72% regalloc: the TLS base spills where the original keeps it in edi, sym and this swap registers, and the frame is 8 bytes where the original has 16
void DebugSSymbols::db_procinfo(tagSYMBOL *sym)
{
    bytes.AppendDWord(sym->field_2c);
    ThreadBlock *tls = (ThreadBlock *)((void **)__readfsdword(0x2c))[tls_index];
    if (tls->stubProcessing)
        GenerateReloc(2, sym, 0);
    else
        GenerateReloc(0, sym, 0);
    bytes.AppendWord(0);
    bytes.AppendWord(0);
    bytes.AppendWord(0);
    unsigned char flags = 0;
    if (!(tls->func->field_e4 & 0x80000)) {
        tagFuncRoot *root = tls->func->field_0;
        if (root->field_20 & 0x80)
            flags = 8;
        else if (root->field_34 == 4 && root->field_3b.bits.isNoReturn
                 && ((BottomUpInformation *)((char *)root->field_58 + 0x50))->get_ipIsNoReturn())
            flags = 8;
    }
    if (sym->field_5c & 0x800000)
        flags |= 0x40;
    bytes.Append(flags);
}

}

// ---------------------------------------------------------------------------
// ProcessSegmentInits (p2symtab.obj)
// ---------------------------------------------------------------------------

struct initil {
    int kind;                 // 0x00
    initil *next;             // 0x04: the chain the segment-init list walks
    union {
        initil *subrecord;    // 0x08
        unsigned long symbolKey;
    };
    unsigned field_c;         // 0x0c
    unsigned long value;      // 0x10
    unsigned field_14;        // 0x14
    unsigned field_18;        // 0x18
};

// The data of a segment initializer record, as CoffWriteSegmentInit gets it.
#pragma pack(push, 1)
struct SegmentInitData {
    char pad_0[0xc];
    unsigned short length;    // 0x0c
    char *data;               // 0x0e
};
#pragma pack(pop)

struct tagMOD {
    char field_0[0x10];
    initil *initlist;         // 0x10
    unsigned field_14;        // 0x14
    char field_18[0x10];
    initil *field_28;         // 0x28
};

extern __declspec(thread) tagMOD *tls_850;

struct AccessControl { int value; };
extern AccessControl Obj_name;

tagSYMBOL *__fastcall symlook(unsigned long, tagMOD *);
initil *__fastcall find_initil(unsigned long, tagMOD *);
void __fastcall free_init(initil *);
void __fastcall CoffWriteSegmentInit(tagSYMBOL *, long, char *);

// @ 0x100fbdf0 open 76% frame: 8-byte frame where the original has 12, ebx is saved late (shrink-wrapped), and the loop test loads the field instead of comparing it in memory
void __fastcall ProcessSegmentInits()
{
    initil *init;
    while (tls_850->field_28) {
        initil *next = tls_850->field_28->subrecord;
        tagSYMBOL *sym = symlook(tls_850->field_28->value, tls_850);
        for (initil *i = tls_850->field_28->next; i; i = i->next) {
            tagSYMBOL *found = symlook(i->symbolKey, tls_850);
            if (found)
                init = found->initializer;
            else
                init = find_initil(i->symbolKey, tls_850);
            if (Obj_name.value) {
                SegmentInitData *data = (SegmentInitData *)init->next;
                CoffWriteSegmentInit(sym, data->length, data->data);
            }
        }
        free_init(tls_850->field_28);
        tagSYMBOL *s = symlook(init->value, tls_850);
        init->field_14 = (unsigned)s;
        init->field_18 |= 1;
        tls_850->field_28 = next;
    }
    initil *p = tls_850->initlist;
    while (p) {
        initil *next = p->next;
        free_init(p);
        p = next;
    }
    tls_850->initlist = 0;
    tls_850->field_14 = 0;
}

// ---------------------------------------------------------------------------
// RdrSetUnionAccess (reader.obj)
// ---------------------------------------------------------------------------

struct tagCILMETASCOPE;
struct tagMOD;
struct tagSYMInfo {
    char field_0[4];
    void *field_4;            // 0x04
};
struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;        // 0x04
    char field_8[4];
    tagSYMInfo *field_c;      // 0x0c
};

int __fastcall ItfManagedParseObjectField(Tuple *t, int *a, int *b, tagMOD **c);
int __fastcall IMetaIsSafeLayout(tagCILMETASCOPE *scope, unsigned long field);

static __forceinline tagSYM *UnionAccessSym(Tuple *a, Tuple *b)
{
    if (a->kind != 2)
        return 0;
    tagSYM *sym = a->sym;
    if (!sym->field_c->field_4 || !sym->symbol)
        return 0;
    if (b->kind != 7)
        return 0;
    return sym;
}

static __forceinline void SetUnionAccessBit(Tuple *t, tagSYM *sym)
{
    t->operandFlags = (t->operandFlags & ~0x40000u)
                      | ((sym->symbol->storageFlags << 12) & 0x40000u);
}

// @ 0x100b8920 open 97% regalloc: the second union-access attempt keeps src->kind in bl (pushing ebx) where the original reloads it, and the bit-set blocks merge differently
void __fastcall RdrSetUnionAccess(Tuple *t)
{
    if (t->kind == 0x12) {
        int field, offset;
        tagMOD *mod;
        if (ItfManagedParseObjectField(t, &field, &offset, &mod)) {
            if (IMetaIsSafeLayout((tagCILMETASCOPE *)((char *)mod + 0x2f4), (unsigned long)field))
                return;
            t->dst->operandFlags |= 0x40000;
            return;
        }
    }
    tagSYM *s;
    if (t->flags & 1) {
        Tuple *dst = t->dst;
        if (t->opcode == 0x52c) {
            Tuple *src = t->src;
            s = UnionAccessSym(src, src->next);
            if (!s)
                s = UnionAccessSym(src->next, src);
            if (s)
                SetUnionAccessBit(dst, s);
            else
                dst->operandFlags |= 0x40000;
        } else {
            dst->operandFlags |= 0x40000;
        }
    } else if (t->kind == 2 && (s = t->sym)->field_c->field_4 && s->symbol) {
        SetUnionAccessBit(t, s);
    } else {
        t->operandFlags |= 0x40000;
    }
}
