#include "tuple.h"
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    int id;
    char field_10[0x10];
    unsigned reg;
    int field_24;
    long offset;
};
extern const unsigned long RegAttrib[];
int PpSsaIndir1Compatible2(Tuple *, Tuple *);

// The mask in a local, returned by value, keeps the full-width `and`s of this original (docs/codegen.md).
static __forceinline int kindMaskOf(unsigned kind, unsigned mask)
{
    int m = (1u << kind) & mask;
    if (!m)
        return 0;
    return m;
}

// The general definition test survives inlining even after the kind check.
static __forceinline int hasDefinition(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (!kindMaskOf(kind, 6) && !kindMaskOf(leaf->kind, 0x60))
        return 0;
    if (kind == 1 && leaf->reg && leaf->reg->kind == 1 && (RegAttrib[leaf->reg->reg] & 4))
        return 0;
    return leaf->ud_link != 0;
}

// @ 0x1007ead0 open 92% schedule: the original shifts the seed three times for its three kind masks where this build shares shifts; the kind-1 branch of hasDefinition is in line where the original moves it to the cold area, and the blocks are in another order
int PpSsaIsMemLeaf(Tuple *leaf, long *offset)
{
    unsigned char kind = leaf->kind;
    if (!kindMaskOf(kind, 0xffe))
        return 0;
    if (kind != 6) {
        if (kind != 2 || hasDefinition(leaf))
            return 0;
    }
    if (offset) {
        if (kind == 6)
            *offset = leaf->field_38 + (leaf->indirectSym ? leaf->indirectSym->offset : 0);
        else
            *offset = leaf->sym->offset;
    }
    return 1;
}

// @ 0x1007db50 open 94% regalloc: forcing kind to bl saves ebx at entry instead of after the two leaf checks; the indirect tests issue in reverse order
int PpSsaAreMemsCompatible(Tuple *a, Tuple *b, long distance)
{
    long first, second;
    if (!PpSsaIsMemLeaf(a, &first) || !PpSsaIsMemLeaf(b, &second))
        return 0;
    unsigned char kind = a->kind;
    int indirectA = kind == 6;
    int indirectB = b->kind == 6;
    if (indirectA != indirectB)
        return 0;
    if (kind == 6) {
        if (!PpSsaIndir1Compatible2(a, b))
            return 0;
    } else if (a->sym->id != b->sym->id)
        return 0;
    if (!distance)
        return 1;
    if (((unsigned short)a->type.bits & 0xfff) != ((unsigned short)b->type.bits & 0xfff))
        return 0;
    return distance > (first > second ? first - second : second - first);
}
