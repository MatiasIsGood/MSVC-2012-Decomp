// HshUpdateKillLists (hash.obj): a symbol is put on the kill lists of everything its value depends on: the
// definitions on the list at +0x1c of the symbol, each a tuple whose symbol (for a register or constant leaf, for
// a leaf of kind 5 or 6) gets the symbol, and for a set of memory locations (kind 0xb) every leaf of its tree.
#include "tuple.h"

struct tagSYM;

// A symbol keeps a list of definitions of its operands (+0x1c).
struct DepList {
    char pad_0[0xc];
    Tuple *first;
};

struct KillNode {
    KillNode *next;
    char pad_4[4];
    tagSYM *sym;
};

struct tagSYM {
    char pad_0[0x1c];
    DepList *field_1c;
    char pad_20[0x3c - 0x20];
    KillNode *field_3c;
};

// A set of memory locations is kept as a tree: each node holds the list of its leaves.
struct tagPAS {
    tagPAS *next;                                   // 0x00
    struct PasLeaf *leaves;                         // 0x04
};

struct PasLeaf {
    char pad_0[8];
    unsigned char tag;                              // 0x08: 0xc when what follows is a list of child nodes
    char pad_9[0x10 - 9];
    PasLeaf *next;                                  // 0x10
    char pad_14[0x24 - 0x14];
    union { int field_24; tagSYM *sym; };           // 0x24
    char pad_28[0x38 - 0x28];
    tagPAS *children;                               // 0x38
};

tagPAS *ItfGetPas(unsigned pas);
void HshInsertKill(tagSYM *sym, tagSYM *kill);
void HshAddToKillList(tagSYM *sym, tagSYM *kill);

// The bit of the tuple's kind in `kinds`, as a mask that is tested.
static __forceinline unsigned kindMask(Tuple *t, unsigned kinds)
{
    unsigned mask = (1u << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x100cec40 open 92% cse: the two kind masks share one shift in this build (the original shifts the kind again for
// the mask 0x60), so the masks are kept in frame slots where the original has `sym` and the parent; the walks
// themselves are the original's. With `counts:entry=1000 bi@1.0=0:0:0 bi@9.0=0:0:0 bi@41.0=0:0:0 bi@53.0=0:0:0 fill` and
// `speed off` the four loops stay as written. No `cse` site off (all 22) gives the second shift; two helpers, one
// taking the tuple and one the kind, shift once as well; the helpers as ordinary inline functions with a profile are
// not inlined and `inline:...#1=yes` is refused (rejected before the cost model).
void __fastcall HshUpdateKillLists(tagSYM *sym)
{
    for (Tuple *t = sym->field_1c->first; t; t = t->next) {
        if (kindMask(t, 6)) {
            // HshAddToKillList's walk, inlined here as the original has it
            KillNode *node = t->sym->field_3c;
            while (node && node->sym != sym)
                node = node->next;
            if (!node)
                HshInsertKill(t->sym, sym);
        } else if (kindMask(t, 0x60)) {
            HshAddToKillList(t->sym, sym);
        } else if (t->kind == KIND_PAS) {
            tagPAS *node = ItfGetPas((unsigned)t->sym);
            tagPAS *parent = 0;
            while (node) {
                PasLeaf *leaf = node->leaves;
                if (leaf->tag == 0xc) {
                    parent = node;
                    node = leaf->children;
                    if (!node) {
                        node = parent->next;
                        continue;
                    }
                    leaf = node->leaves;
                }
                for (; leaf; leaf = leaf->next)
                    HshAddToKillList(leaf->sym, sym);
                node = node->next;
                if (!node) {
                    if (!parent)
                        break;
                    node = parent->next;
                    parent = 0;
                }
            }
        }
    }
}
