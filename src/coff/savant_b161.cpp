// Functions of batch 161: coff_sectid (coff.obj), SehGetScopeGotoLabel (except.obj)
// and OptRenameLeafTmpRegs (optimize.obj).

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

// The COFF symbol the section functions read. Many of its fields are not
// naturally aligned, so the record is packed as a whole.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];              // 0x00
    const char *name;            // 0x04
    char field_8[0x1c];          // 0x08
    unsigned long field_24;     // 0x24
    unsigned long key;          // 0x28
    char field_2c[0x17];        // 0x2c
    unsigned long alignment;    // 0x43
    char field_47[4];           // 0x47
    unsigned char storageClass; // 0x4b
    unsigned char sectionType;  // 0x4c
    unsigned char field_4d;     // 0x4d
    long section;               // 0x4e
    char field_52[0xc];         // 0x52
    tagSYMBOL *field_5e;        // 0x5e
    unsigned char field_62;     // 0x62
};
#pragma pack(pop)

struct tagMOD {
    char field_0[0x362];        // 0x000
    unsigned char field_362;    // 0x362
    char field_363[0x394 - 0x363]; // 0x363
    unsigned flags;             // 0x394
};

// The thread-local compiler state, reached through fs:[0x2c] and __tls_index.
struct EmitTls {
    char field_0[0x850];        // 0x00000
    tagMOD *module;             // 0x00850
};

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
#pragma intrinsic(__readfsdword)

extern AccessControlled<unsigned long, ValidateNoWorkerWrite> Seg_align;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Drectve;

struct section_s {
    section_s *next;
    tagSYMBOL *symbol;
};
extern section_s *g_103e5f60[16];

// A virtual section of the COFF writer.
struct tagCOFF_VIRTSECT {
    void *physical;             // 0x00
    char *name;                 // 0x04
    unsigned long flags;        // 0x08
    char pad_c[4];              // 0x0c
    unsigned index;             // 0x10
    unsigned short flags_14;    // 0x14
    unsigned char byte_16;      // 0x16
    char pad_17;                // 0x17
    long field_18;              // 0x18
    unsigned field_1c;          // 0x1c
};

template<int Pool, class T> class BTree {
public:
    void *root;                 // 0x00
    unsigned count;             // 0x04
    void Add(unsigned index, T *item);
};
extern BTree<10, tagCOFF_VIRTSECT> *g_103e6fdc;
extern void *(__fastcall *g_103e6fb4)(unsigned);

int __fastcall GetSegmentType(tagSYMBOL *);
unsigned int __fastcall SsrMapSectionAttributes(tagSYMBOL *, char **, unsigned long *);
long __fastcall CoffCreateSection(char *, unsigned long, int);
unsigned int __fastcall CoffOpenSection(long, unsigned long, tagSYMBOL *);
char *__fastcall getmem(unsigned, unsigned);

// The section id of a symbol: the one it already has, else one made for its
// segment type, cached on the symbol.
// @ 0x10122350 open 87% regalloc: the early return takes eax instead of ebx, so ebx is saved late and the epilogue is not shared; the switch cases are laid out before the shared alignment store, and the TLS byte is compared in memory where the original loads it into al
long __fastcall coff_sectid(tagSYMBOL *sym)
{
    long sectid = sym->section;
    if (sectid)
        return sectid;
    int type = GetSegmentType(sym);
    sectid = 2;
    if (!(sym->field_4d & 4)) {
        int align;
        switch (type) {
        case 0: {
            EmitTls *tls = (EmitTls *)((void **)__readfsdword(0x2c))[tls_index];
            if ((tls->module->flags & 0x400000) && tls->module->field_362)
                align = Seg_align.value;
            else
                align = 4;
            break;
        }
        case 0xa:
            align = Drectve.value->alignment;
            break;
        case 0x12:
            align = 1;
            break;
        case 0x1b:
            align = 0x10;
            break;
        case 0x20:
            align = sectid;
            break;
        default:
            align = sym->alignment;
            break;
        }
        sym->alignment = align;
    }
    char *name;
    unsigned long attributes;
    SsrMapSectionAttributes(sym, &name, &attributes);
    if (sym->storageClass == 7) {
        long field_18;
        if (sym->field_62 == 5)
            field_18 = coff_sectid(sym->field_5e);
        else if (sym->field_62 == 8)
            field_18 = sym->field_5e->field_24;
        else
            field_18 = 0;
        unsigned char kind = 2;
        switch (sym->field_62) {
        case 1: kind = 1; break;
        case 2: kind = 2; break;
        case 3: kind = 3; break;
        case 4: kind = 4; break;
        case 5: kind = 5; break;
        case 6: kind = 6; break;
        case 7: kind = 7; break;
        case 8: kind = 8; break;
        }
        tagCOFF_VIRTSECT *section = (tagCOFF_VIRTSECT *)g_103e6fb4(sizeof(tagCOFF_VIRTSECT));
        section->field_1c = 0;
        section->flags_14 |= 8;
        section->flags = attributes | 0x1000;
        section->field_18 = field_18;
        section->name = name;
        section->byte_16 = kind;
        unsigned index = g_103e6fdc->count++;
        g_103e6fdc->Add(index, section);
        section->index = index;
        sectid = index;
    } else {
        sectid = CoffCreateSection(name, attributes, 8);
    }
    sym->section = sectid;
    CoffOpenSection(sectid, attributes, sym);
    section_s *item = (section_s *)getmem(10, sizeof(section_s));
    item->symbol = sym;
    unsigned bucket = sym->key & 15;
    item->next = g_103e5f60[bucket];
    g_103e5f60[bucket] = item;
    return sectid;
}

// ---- except.obj, optimize.obj ----

#include "sym.h"

// One scope exit of a scope-exit switch (opcode 0x551): the level it belongs
// to, the level enclosing it, and the label the walk goes on from.
struct ScopeExit {
    int field_0;              // 0x00
    ScopeExit *next;          // 0x04
    char field_8[8];          // 0x08
    int level;                // 0x10
    int enclosingLevel;       // 0x14
    Tuple *label;             // 0x18
};

struct ExceptTls {
    char field_0[0xdd48];     // 0x00000
    int level;                // 0x0dd48
};

#define TLS_BLOCK ((ExceptTls *)((void **)__readfsdword(0x2c))[tls_index])
// The kinds of a tuple that belong to a branch.
static __forceinline unsigned BranchKindMask(Tuple *t) { return (1u << t->kind) & 0xa0000; }

// The label a scope exit goes to, for a goto branch at a given scope level:
// walks the instructions after the branch's label to the scope-exit switch,
// copies the labels it passes before the branch, and follows the switch's
// exits while they enclose the current level.
// @ 0x10183390 open 88% frame: the 8-aligned frame is reproduced with #pragma optimize("y") and an align(8) local, but it is 4 bytes larger because the level stays in the parameter slot instead of ebx; registers rotate and the kind mask is test where the original has and
#pragma optimize("y", on)
Tuple *__fastcall SehGetScopeGotoLabel(Tuple *branch, Tuple *label, int level, void (__fastcall *fn)(Tuple *))
{
    __declspec(align(8)) ExceptTls *tls = TLS_BLOCK;
    for (;;) {
        Tuple *t;
        for (t = label->next; t; t = t->next) {
            if (!BranchKindMask(t))
                continue;
            if (t->opcode == 0x551)
                break;
            if (t->opcode != 0x54d)
                t = ((tagSYM *)t->src->sym)->label.target;
        }
        if (level)
            fn(t);
        for (Tuple *p = label->next; p != t; p = p->next) {
            if (p->kind == 0x19 || p->kind == 0x1a)
                continue;
            if (p->kind == 0x16 && (p->opcode == 0x599 || p->opcode == 0x598))
                continue;
            if (BranchKindMask(p)) {
                if (p->opcode == 0x54d)
                    continue;
                p = ((tagSYM *)p->src->sym)->label.target;
                continue;
            }
            switch ((unsigned)p->opcode) {
            case 0x56e: case 0x56f: case 0x570: case 0x572:
            case 0x57f: case 0x586: case 0x587: case 0x589:
                continue;
            }
            if (!branch)
                continue;
            Tuple *copy = Tuple::Copy(p, 0);
            Tuple::InsertBefore(branch, copy);
        }
        ScopeExit *exit = (ScopeExit *)t->field_40;
        while (exit->level != level)
            exit = exit->next;
        level = exit->enclosingLevel;
        if (level != tls->level) {
            label = exit->label;
            continue;
        }
        return exit->label;
    }
}
#pragma optimize("y", off)

// ---- optimize.obj ----

Tuple *__fastcall OptDupPureTree(Tuple *);

#define IS_REG(t) ((1u << (t)->kind) & 6)
#define IS_MEM(t) ((1u << (t)->kind) & 0x60)

// A temporary's symbol renamed to the equivalent symbol of its definition,
// the type taken from the copy of it.
static __forceinline void RenameTmpReg(Tuple *t)
{
    Tuple *dup = OptDupPureTree(t->sym->sdsu.definition);
    Tuple *copy = Tuple::Copy(dup->dst, 0);
    unsigned short size = (unsigned short)t->type.bits & 0xfff;
    t->sym = t->reg = SymMakeEquiv(copy->sym, (tagSYM *)size, t->type, (unsigned long)t->sym->field_28, size);
    t->type.bits = copy->type.bits;
}

// Renames the temporary registers of a leaf's operands: the destination's
// when an operand's definition is a register, and then the source's.