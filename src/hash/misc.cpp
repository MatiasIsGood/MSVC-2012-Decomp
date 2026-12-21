// Symbol bookkeeping and hash-table initialisation.
#include "tuple.h"

struct tagSYM;
struct tagFUNC {
    char pad[8];
    void *field_8;
};
struct MFLeaf {
    int field_0;
    MFLeaf *next;                // 4
    int field_8;
    unsigned char kind;          // 0xc
    char pad[0x24 - 0xd];
    int field_24;
};
struct MFSym {
    int field_0;
    MFSym *next;                 // 4
    int field_8;
    unsigned char kind;          // 0xc
    unsigned char flags;         // 0xd
    char pad1[0x2c - 0xe];
    int field_2c;
    MFLeaf *list30;              // 0x30
    MFLeaf *list34;              // 0x34
};
struct MFB { char pad[0x1c]; MFSym *syms; };
struct MFA { MFB *b; };
struct IV {
    IV *next;                    // 0
    unsigned lo;                 // 4
    void *field_8;
    void *field_10;
    void *sym;                   // 0x18
};

extern __declspec(thread) unsigned char tls_0[0x129c0];
extern int BIT_masks[];
extern int g_100013b4[];
extern int g_100011b4[];
extern char g_100168a0[];

void *__fastcall getmem(unsigned size, unsigned pool);
void __fastcall freemem(unsigned pool);
void *__fastcall memset(void *dst, int val, unsigned size);
void *__fastcall sub_10126710();
unsigned __fastcall SbvNextEx(void *bv, void *pos);
unsigned __fastcall SbvCount(void *bv);
void *__fastcall BvAllocPbv(unsigned n);
Tuple *__fastcall FindUse(tagFUNC *fn, Tuple *t, int *out);
Tuple *__fastcall ReplaceDst(tagFUNC *fn, Tuple *t, Tuple *dst);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
void __fastcall SymFree(tagSYM *sym);
void __fastcall HshMarkAsConvertedFromSDSU(Tuple *t);
Tuple *__fastcall MakeUnary(unsigned op, TupleType type, Tuple *a, void *fn, Tuple *b);
extern void *InsertAfter;

// The mask in a local, returned by value, keeps the full-width `and eax, 0x60` of the original (docs/codegen.md);
// the expression in place lets the compiler narrow the test.
static __forceinline int memRefKindMask(unsigned kind)
{
    int mask = (1u << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101852b0 forced 0,1,2,3,7,4,6,8,12,13,14,15,16,9,11,5,10
void __fastcall HshMarkFreeSyms(tagFUNC *func)
{
    MFSym *sym = ((MFA *)func->field_8)->b->syms;
    if (sym) {
        do {
            if (sym->flags & 1) {
                for (MFLeaf *leaf = sym->list30; leaf; leaf = leaf->next)
                    if (memRefKindMask(leaf->kind))
                        leaf->field_24 = 0;
                for (MFLeaf *leaf = sym->list34; leaf; leaf = leaf->next)
                    if (memRefKindMask(leaf->kind))
                        leaf->field_24 = 0;
                sym->field_2c = 0;
            }
            sym = sym->next;
        } while (sym);
    }
}

// @ 0x1015c000 open other: the induction-variable loop's register allocation and the stack slots holding the current node do not match the original
void __fastcall HshRemoveInductionVariables()
{
    for (unsigned off = 0xe0e8; off < 0xe27c; off += 4) {
        IV *node = *(IV **)&tls_0[off + 8];
        if (!node)
            continue;
        if (node->lo >= 0x539)
            continue;
        IV *cur = node;
        while (cur->lo < 0x53c)
            cur = (IV *)cur->sym;
        if (cur->lo > 0x53c)
            continue;
        *(IV **)&tls_0[off + 8] = (IV *)cur->sym;
        void *sym = cur->field_10;
        void *list = *(void **)((char *)sym + 0x40);
        *(unsigned *)((char *)sym + 0x1c) = 0;
        while (list) {
            void *next = *(void **)((char *)list + 4);
            *(void **)((char *)sym + 0x40) = next;
            void *p = (char *)*(void **)((char *)list + 0xc) + 0x3c;
            void *target = *(void **)p;
            while (p && *(void **)p != list) {
                void *q = *(void **)p;
                p = q;
                if (!p)
                    break;
            }
            *(void **)p = *(void **)list;
            list = *(void **)((char *)sym + 0x40);
        }
    }
}

// @ 0x101a0020 open other: the original's call sequence around FindUse/ReplaceDst/ReplaceSrc and the spilled hash entry pointer differ from this source
void __fastcall HshFixDst(tagFUNC *fn, Tuple *t, Tuple *other)
{
    Tuple *dst = t->dst;
    unsigned char kind = (unsigned char)dst->kind;
    if (((1u << kind) & 0x6) == 0 || !*(void **)((char *)dst->sym + 0x18))
        return;
    int ignored;
    Tuple *use = FindUse(fn, dst, &ignored);
    Tuple *a = ReplaceDst(fn, t, use);
    Tuple *b = ReplaceSrc(a, other, t);
    if (b->type.bits != *(unsigned *)&g_100168a0) {
        Tuple *c = ChangeLeafType(b, b->type);
        SymFree((tagSYM *)dst->sym);
        HshMarkAsConvertedFromSDSU(c);
    }
    if (fn->field_8 && *(unsigned char *)((char *)fn->field_8 + 0xd) & 0x80) {
        unsigned short line = *(unsigned short *)((char *)fn->field_8 + 0x20);
        *(unsigned *)&tls_0[0xdcbc] = line;
        if (line)
            *(unsigned *)&tls_0[0xdcb0] = line + *(unsigned *)((char *)fn->field_8 + 0x48);
        Tuple *u = MakeUnary(0x510, b->type, a, &InsertAfter, 0);
        ReplaceDst(fn, t, u);
    } else {
        *(unsigned char *)((char *)other->sym + 0xa) |= 0x40;
    }
}

void __fastcall HshInit();
