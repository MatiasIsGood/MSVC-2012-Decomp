// Batch 61: SsaGoptRenameLvals (ssa_alias.obj), SsaInsertVirtualDominanceFrontier (ssa_core.obj),
// SzoResizeCmp (sizeopt.obj).
//
// Tuple, tagSYM, tagBLOCK and tagOPTRENAME are the compiler's structures at the offsets 17.00.61030
// reads them at; only the members these three functions touch are named. The thread state is
// declared member by member as the separate thread-local variables the source sees.

struct tagSYM;
struct tagBLOCK;
struct tagOPTRENAME;
struct tagSBV;
struct tagBV;

class TupleType {
public:
    unsigned bits;                                              // 0x10 in Tuple
    unsigned size32() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;                                               // 0x00
    Tuple *next;                                                // 0x04
    int opcode;                                                 // 0x08
    unsigned char kind;                                         // 0x0c
    unsigned char flags;                                        // 0x0d
    unsigned char field_e;                                      // 0x0e
    unsigned char condition;                                    // 0x0f
    TupleType type;                                             // 0x10
    int field_14;                                               // 0x14
    union { Tuple *prev; Tuple *field_18; };                     // 0x18
    tagBLOCK *block;                                            // 0x1c
    unsigned short line;                                        // 0x20
    unsigned short field_22;                                    // 0x22
    union { int field_24; tagSYM *sym; };                        // 0x24
    int field_28;                                               // 0x28
    int field_2c;                                               // 0x2c
    Tuple *src;                                                 // 0x30
    Tuple *dst;                                                 // 0x34
    int field_38;                                               // 0x38
    int field_3c;                                               // 0x3c
    int field_40;                                               // 0x40
    int field_44;                                               // 0x44

    void set_ssa_DefNo(unsigned value);
};

struct tagSYM {
    int field_0;                                                // 0x00
    int field_4;                                                // 0x04
    unsigned char kind;                                         // 0x08
    unsigned char field_9;                                      // 0x09
    unsigned char field_a;                                      // 0x0a
    unsigned char field_b;                                      // 0x0b
    tagSYM *field_c;                                            // 0x0c
    int field_10;                                               // 0x10
    int field_14;                                               // 0x14
    Tuple *field_18;                                            // 0x18
    int field_1c;                                               // 0x1c
    unsigned field_20;                                          // 0x20
    int field_24;                                               // 0x24
    int field_28;                                               // 0x28
    int field_2c;                                               // 0x2c
    int field_30;                                               // 0x30
    int field_34;                                               // 0x34
    int field_38;                                               // 0x38
    int field_3c;                                               // 0x3c
    int field_40;                                               // 0x40
    int field_44;                                               // 0x44
};

// One node of a bit vector: the bit index of its first bit, two 32-bit words, the next node.
struct tagSBV {
    int index;                                                  // 0x00
    unsigned bits0;                                             // 0x04
    unsigned bits1;                                             // 0x08
    tagSBV *next;                                               // 0x0c
    int field_10;                                               // 0x10
    int field_14;                                               // 0x14
};

struct tagBV {
    tagSBV *nodes;                                              // 0x00
    int field_4;                                                // 0x04
    char pad[0x14];
};

struct tagSBVNEXTPOS {
    tagSBV *node;
    unsigned bits0;
    unsigned bits1;
};

struct tagBLOCK {
    tagBLOCK *next;                                             // 0x00
    tagBLOCK *field_4;                                          // 0x04
    void *incoming;                                             // 0x08
    void *outgoing;                                             // 0x0c
    int field_10;                                               // 0x10
    int field_14;                                               // 0x14
    int flags;                                                  // 0x18
    Tuple *first;                                               // 0x1c
    Tuple *last;                                                // 0x20
    char pad[0x6c - 0x24];
    tagBV *domFrontier;                                         // 0x6c
    char pad2[0xb8 - 0x70];
    int number;                                                 // 0xb8
};

struct tagOPTRENAME {
    int state;                                                  // 0x00
    int field_4;                                                // 0x04
    Tuple *field_8;                                             // 0x08
    int field_c;                                                // 0x0c
    int field_10;                                               // 0x10
    int field_14;                                               // 0x14
    tagOPTRENAME *field_18;                                      // 0x18
    char pad[0x84 - 0x1c];
    tagSBV *field_84;                                            // 0x84
    tagSBV *field_88;                                            // 0x88
    tagSBV *field_8c;                                            // 0x8c
    tagSBV *field_90;                                            // 0x90
    int field_94;                                               // 0x94
    int field_98;                                               // 0x98
    char pad2[0xc8 - 0x9c];
    int field_c8;                                               // 0xc8
};

enum SSACLASS { SSACLASS_ONE = 1, SSACLASS_TWO = 2, SSACLASS_THREE = 3 };
enum SSA_CONTEXT { SSA_CONTEXT_ONE = 1, SSA_CONTEXT_TWO = 2 };

// ---- thread-local state, by its offset in the thread block ----

extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) void *tls_1146c;
extern __declspec(thread) void *tls_11464;
extern __declspec(thread) void *tls_11468;
extern __declspec(thread) tagOPTRENAME **tls_114ec;             // rename entries by block number
extern __declspec(thread) int tls_114f8;                        // inserted-entry counter
extern __declspec(thread) tagSYM **tls_11488;                   // def/no -> symbol
extern __declspec(thread) tagOPTRENAME **tls_11484;             // def/no -> rename node
extern __declspec(thread) int tls_114dc;                        // virtual-def counter
extern __declspec(thread) int tls_114a8;                        // its capacity
extern __declspec(thread) int tls_114b8;
extern __declspec(thread) void *tls_114d8;

// The 0x28-byte rename-node pool and the 0x10-byte frontier-node pool.
struct SsaThreadPools {
    char pad_1e8[0x1e8];
    int free28_1e8;                                             // 0x1e8
    int next28_1ec;                                             // 0x1ec
    int size28_1f0;                                             // 0x1f0
    int next28_1f4;                                             // 0x1f4
    int size28_1f8;                                             // 0x1f8
    int free16_1fc;                                             // 0x1fc
    int next16_200;                                             // 0x200
    int size16_204;                                             // 0x204
    int next16_208;                                             // 0x208
    int size16_20c;                                             // 0x20c
};
extern __declspec(thread) SsaThreadPools tls_pools;

// The original declares this as a class template instance, which changes its public name;
// mirror that so the reference in the build has the same name.
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

extern unsigned char RegAttrib[];
extern unsigned BIT_masks[];
extern unsigned g_100011b4[];
extern unsigned g_100013b4[];
extern unsigned BIT_clear_masks[];

extern "C" void *__fastcall GetPool();
extern "C" void *__fastcall getmem(int fixed, unsigned size);
extern "C" void *__cdecl memset(void *dst, int value, unsigned n);
extern "C" void __fastcall SsaRealloc(int old, int newSize);

void __fastcall set_ssa_DefNo(Tuple *t, int no);
int __fastcall SbvTestBit(tagBV *bv, unsigned bit);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
tagOPTRENAME **__fastcall SsaObtainStackAndBv(Tuple *t, Tuple *t2, tagBV **bv);
tagOPTRENAME *__fastcall SsaOptMaintainAssociateSet(Tuple *t, Tuple *t2, int hash, tagOPTRENAME *a, tagOPTRENAME *b, tagBLOCK *block);
void __fastcall SsaOptPushDefRename(Tuple *t, SSA_CONTEXT ctx, Tuple *t2, int hash, tagBLOCK *block);
int __fastcall SsaOptIsAliasedRenameCandidate(Tuple *t);

// ---- SzoResizeCmp helpers ----

extern int __fastcall SzoLeafHiZero(Tuple *t);
extern int __fastcall SzoLeafHiSignExtensionOfLo8(Tuple *t);
extern int __fastcall SzoLeafHiSignExtensionOfLo16(Tuple *t);
extern int __fastcall SzoLeafHiSignExtensionOfLo32(Tuple *t);
extern int __fastcall SzoBaseLeafHiZeros(Tuple *t);
extern int __fastcall SzoUnsignedCC(Tuple *t);
extern int __fastcall SmdResizeWorthIt(Tuple *t, int n);
extern void __fastcall SzoResizeInstr(Tuple *t, int n);

// =====================================================================================
// SzoResizeCmp (sizeopt.obj)
// =====================================================================================

// @ 0x10142bc0 open 88% regalloc: the chain of width tests and the SzoLeafHi* decisions is
// reconstructed; the masks and thresholds sit in other registers than the original's (which keeps
// 0xfff in ebx and the width in esi) and the profiled cold pieces of the 0xc/0xd/0xe tests are in line.
int __fastcall SzoResizeCmp(Tuple *instr, Tuple *t)
{
    if (tls_123f4)
        return 0;
    Tuple *leaf = ((tagSYM *)t->field_24)->field_18;
    if (leaf->opcode != 0x53d)
        return 0;
    unsigned base = (leaf->type.bits >> 12) & 0x1f;
    if (base == 5 || base == 0xf)
        return 0;
    if (base == 0xc && leaf->type.size32() <= 0x10) return 0;
    if (base == 0xd && leaf->type.size32() <= 0x10) return 0;
    if (base == 0xe && leaf->type.size32() <= 0x10) return 0;
    if (leaf->type.size32() > 8) return 0;
    Tuple *src = leaf->src;
    if (src) {
        if (src->type.size32() > 8) return 0;
        if ((src->type.bits & 0x1f000) == 0x5000) return 0;
    }
    if (leaf->type.size32() > 1) {
        if ((int)src->type.size32() * 8 - SzoLeafHiZero(src) <= 8) {
            if ((int)src->next->type.size32() * 8 - SzoLeafHiZero(src->next) <= 8 &&
                SzoUnsignedCC(instr) && SmdResizeWorthIt(leaf, 1)) {
                SzoResizeInstr(leaf, 1);
                return 1;
            }
        }
        if (SzoLeafHiSignExtensionOfLo8(src) ||
            (int)src->type.size32() * 8 - SzoLeafHiZero(src) <= 7) {
            if (SzoLeafHiSignExtensionOfLo8(src->next) ||
                (int)src->next->type.size32() * 8 - SzoLeafHiZero(src->next) <= 7) {
                if (SmdResizeWorthIt(leaf, 1)) {
                    SzoResizeInstr(leaf, 1);
                    return 1;
                }
            }
        }
    }
    if (leaf->type.size32() > 2) {
        if ((int)src->type.size32() * 8 - SzoLeafHiZero(src) <= 0x10) {
            if ((int)src->next->type.size32() * 8 - SzoLeafHiZero(src->next) <= 0x10 &&
                SzoUnsignedCC(instr) && SmdResizeWorthIt(leaf, 2)) {
                SzoResizeInstr(leaf, 2);
                return 1;
            }
        }
        if (SzoLeafHiSignExtensionOfLo16(src) ||
            (int)src->type.size32() * 8 - SzoLeafHiZero(src) <= 0xf) {
            if (SzoLeafHiSignExtensionOfLo16(src->next) ||
                (int)src->next->type.size32() * 8 - SzoLeafHiZero(src->next) <= 0xf) {
                if (SmdResizeWorthIt(leaf, 2)) {
                    SzoResizeInstr(leaf, 2);
                    return 1;
                }
            }
        }
    }
    if (leaf->type.size32() > 4) {
        if ((int)src->type.size32() * 8 - SzoLeafHiZero(src) <= 0x20) {
            if ((int)src->next->type.size32() * 8 - SzoLeafHiZero(src->next) <= 0x20 &&
                SzoUnsignedCC(instr) && SmdResizeWorthIt(leaf, 4)) {
                SzoResizeInstr(leaf, 4);
                return 1;
            }
        }
        if (SzoLeafHiSignExtensionOfLo32(src) ||
            (int)src->type.size32() * 8 - SzoLeafHiZero(src) <= 0x1f) {
            if (SzoLeafHiSignExtensionOfLo32(src->next) ||
                (int)src->next->type.size32() * 8 - SzoLeafHiZero(src->next) <= 0x1f) {
                if (SmdResizeWorthIt(leaf, 4)) {
                    SzoResizeInstr(leaf, 4);
                    return 1;
                }
            }
        }
    }
    if (leaf->type.size32() == 2 && (leaf->type.bits & 0x1f000) == 0x2000) {
        int n = (8 - (int)leaf->type.size32()) * 8;
        if (SzoBaseLeafHiZeros(src) >= n) {
            if (SzoBaseLeafHiZeros(src->next) >= n || (tls_dd08 && src->next->kind == 7)) {
                SzoResizeInstr(leaf, 4);
                return 1;
            }
        }
    }
    return 0;
}

// =====================================================================================
// SsaGoptRenameLvals (ssa_alias.obj)
// =====================================================================================

// Take one 0x28-byte rename node from the thread's pool, zeroed.
static tagOPTRENAME *AllocateRenameNode()
{
    tagOPTRENAME *node;
    if (tls_pools.size28_1f8 >= 0x28) {
        node = (tagOPTRENAME *)tls_pools.next28_1f4;
        tls_pools.size28_1f8 -= 0x28;
        tls_pools.next28_1f4 = (int)node + 0x28;
    } else if (tls_pools.size28_1f0 >= 0x28) {
        node = (tagOPTRENAME *)tls_pools.next28_1ec;
        tls_pools.next28_1ec = (int)node + 0x28;
        tls_pools.size28_1f0 -= 0x28;
    } else {
        char *chunk = (char *)GetPool();
        node = (tagOPTRENAME *)(chunk + 8);
        if (tls_pools.size28_1f0 > 0xfd0) {
            *(char **)chunk = (char *)tls_pools.free28_1e8;
            *(char **)tls_pools.free28_1e8 = chunk;
            tls_pools.size28_1f8 = *(int *)(chunk + 4) - 0x28;
            memset(node, 0, *(unsigned *)(chunk + 4) & 0xfffffffc);
            tls_pools.next28_1ec = (int)node + 0x28;
        } else {
            *(char **)chunk = (char *)tls_pools.free28_1e8;
            tls_pools.next28_1f4 = tls_pools.next28_1ec;
            tls_pools.free28_1e8 = (int)chunk;
            tls_pools.size28_1f8 = tls_pools.size28_1f0;
            tls_pools.next28_1ec = (int)node;
            tls_pools.size28_1f0 = *(int *)(chunk + 4) - 0x28;
            memset(node, 0, *(unsigned *)(chunk + 4) & 0xfffffffc);
            tls_pools.next28_1ec += 0x28;
        }
    }
    return node;
}

// The rename node for one lval definition: take the old stack entry, hand out a virtual
// definition number when the lval has one, push the node on the stack and set its bit.
static __forceinline void RenameLvalDef(tagBLOCK *block, Tuple *t, Tuple *u)
{
    tagSYM *old = tls_11488[u->field_14 >> 2];
    if (u->field_14 & 3) {
        int n = ++tls_114dc;
        set_ssa_DefNo(u, n);
        u->field_14 = (u->field_14 & ~3) | 2;
        u->field_18 = t;
        if (n >= tls_114a8)
            SsaRealloc(tls_114a8, 1);
    }
    tls_11488[u->field_14 >> 2] = old;
    tagBV *bv;
    tagOPTRENAME **stack = SsaObtainStackAndBv(t, u, &bv);
    tagOPTRENAME *node = AllocateRenameNode();
    node->field_4 = (int)block;
    node->field_8 = u;
    node->field_c = (int)old;
    node->state = 1;
    node->field_10 = 0;
    if (tls_114b8)
        node = SsaOptMaintainAssociateSet(u, u, (int)old, node, node, block);
    tagOPTRENAME **link = &stack[(unsigned)old >> 2];
    node->field_18 = *link;
    *link = node;
    // SbvSetBit(bv, (unsigned)old), inlined
    tagSBV *bvNode = bv->nodes;
    unsigned word = (unsigned)old & ~0x3f;
    while (bvNode && bvNode->index < (int)word)
        bvNode = bvNode->next;
    if (!bvNode || bvNode->index != (int)word) {
        bvNode = SbvAlloc(bv);
        bvNode->index = word;
        bvNode->next = bv->nodes;
        bv->nodes = bvNode;
    }
    unsigned bit = (unsigned)old & 0x3f;
    bvNode->bits0 |= BIT_masks[bit];
    bvNode->bits1 |= g_100013b4[bit];
    if (t->opcode == 0x529)
        node->field_14 = node->field_18->field_14;
    tls_11484[u->field_14 >> 2] = node;
}

// @ 0x1005c4a0 open 58% partial: the three per-class loops are laid out (SSACLASS_ONE and
// SSACLASS_TWO push through SsaOptPushDefRename, SSACLASS_THREE does the 0x4fc clear and the
// rename-node bookkeeping), but their exact tests and the shared-tail split differ.
void __fastcall SsaGoptRenameLvals(tagBLOCK *block, Tuple *t, SSACLASS cls)
{
    if (cls == SSACLASS_ONE) {
        for (Tuple *u = t->dst; u; u = u->next) {
            unsigned char kind = u->kind;
            int tryCandidate = 1;
            if ((1u << kind) & 6) {
                tagSYM *sym = (tagSYM *)u->field_24;
                tryCandidate = kind == 1 || sym->field_18 != 0;
            }
            if (tryCandidate && SsaOptIsAliasedRenameCandidate(u)) {
                SsaOptPushDefRename(u, SSA_CONTEXT_TWO, u, (int)tls_11488[u->field_14 >> 2], block);
                continue;
            }
            if (u->kind == 7)
                SsaOptPushDefRename(u, SSA_CONTEXT_TWO, (Tuple *)u->field_28, 0, block);
        }
        return;
    }
    if (cls == SSACLASS_TWO) {
        for (Tuple *u = t->dst; u; u = u->next) {
            unsigned char kind = u->kind;
            unsigned mask = 1u << kind;
            if ((mask & 6) && kind != 1 && ((tagSYM *)u->field_24)->field_18)
                continue;
            if (mask & 6) {
                if (kind == 1) {
                    tagSYM *r = (tagSYM *)u->field_28;
                    if (r && r->kind == 1 && (RegAttrib[r->field_20 * 4] & 4))
                        continue;
                }
            } else if (!(mask & 0x60)) {
                if (u->kind != 7)
                    continue;
                SsaOptPushDefRename(u, SSA_CONTEXT_TWO, (Tuple *)u->field_28, 0, block);
                continue;
            }
            SsaOptPushDefRename(u, SSA_CONTEXT_TWO, u, (int)tls_11488[u->field_14 >> 2], block);
        }
        return;
    }
    for (Tuple *u = t->dst; u; u = u->next) {
        if (u->opcode == 0x4fc) {
            tagBV *act = (tagBV *)tls_1146c;
            if (act && SbvTestBit(act, ((tagSYM *)u->field_24)->field_20)) {
                u->field_18 = 0;
                set_ssa_DefNo(u, 0);
                u->field_14 &= ~3;
                continue;
            }
        }
        unsigned char kind = u->kind;
        if ((1u << kind) & 6) {
            tagSYM *sym = (tagSYM *)u->field_24;
            if (sym->field_18 && kind != 1)
                continue;
        } else if (!((1u << kind) & 0x60)) {
            continue;
        }
        if (kind == 1) {
            tagSYM *r = (tagSYM *)u->field_28;
            if (r && r->kind == 1 && (RegAttrib[r->field_20 * 4] & 4))
                continue;
        }
        int rename = 0;
        if (NoCodeGenPass) {
            if (kind == 1)
                rename = 1;
            else if (kind == 2 && (((tagSYM *)u->field_24)->field_44 & 4))
                rename = 1;
        } else if (kind == 1) {
            rename = 1;
        } else if (kind == 2) {
            tagSYM *sym = (tagSYM *)u->field_24;
            tagSYM *base = sym->field_c;
            unsigned char sk = sym->kind;
            if (!base->field_10 && sk >= 3 && sk <= 6 && (!(sym->field_9 & 2) || !(sym->field_a & 0x80)))
                rename = 1;
        }
        if (rename)
            RenameLvalDef(block, t, u);
    }
}

// =====================================================================================
// SsaInsertVirtualDominanceFrontier (ssa_core.obj)
// =====================================================================================

#ifdef _MSC_VER
#include <intrin.h>
#endif

// The next set bit of a bit vector, with the position kept between calls.
static __forceinline int SbvNext(tagSBVNEXTPOS *pos)
{
    tagSBV *node = pos->node;
    unsigned bits0 = pos->bits0, bits1 = pos->bits1;
    for (;;) {
        unsigned long i;
        if (bits0) {
            _BitScanForward(&i, bits0);
        } else if (bits1) {
            _BitScanForward(&i, bits1);
            i += 0x20;
        } else {
            node = node->next;
            if (!node)
                return -1;
            bits0 = node->bits0;
            bits1 = node->bits1;
            continue;
        }
        int bit = node->index + (int)i;
        bits0 &= BIT_clear_masks[bit & 0x3f];
        bits1 &= g_100011b4[bit & 0x3f];
        pos->node = node;
        pos->bits0 = bits0;
        pos->bits1 = bits1;
        return bit;
    }
}

// @ 0x10169cc0 open 28% partial: the walk of each block's dominance-frontier bit vector and the
// per-frontier bit set are reconstructed, but the bit-set bookkeeping (the tagSBV hash with
// BIT_masks, the entry at tls_114ec and its cached key at +0xc8), the special kind==4 path and the
// worklist of blocks are simplified, and the pool allocation is not written.
void __fastcall SsaInsertVirtualDominanceFrontier(tagOPTRENAME *p, tagBLOCK *block, int kind)
{
    int number = p->field_c;
    tagBLOCK *b = block;
    for (;;) {
        tagBV *frontier = b->domFrontier;
        if (frontier) {
            tagSBVNEXTPOS pos;
            pos.node = frontier->nodes;
            pos.bits0 = pos.node ? pos.node->bits0 : 0;
            pos.bits1 = pos.node ? pos.node->bits1 : 0;
            int bit;
            while ((bit = SbvNext(&pos)) != -1) {
                tagOPTRENAME *entry = tls_114ec[bit];
                tagSBV **bucket;
                switch (kind) {
                case 1: bucket = &entry->field_88; break;
                case 2: bucket = &entry->field_8c; break;
                case 4: bucket = &entry->field_84; break;
                default: bucket = &entry->field_90; break;
                }
                unsigned word = (unsigned)number & ~0x3f;
                unsigned mask = (unsigned)number & 0x3f;
                tagSBV *node = *bucket;
                while (node && node->index < (int)word)
                    node = node->next;
                if (!node || node->index != (int)word) {
                    node = SbvAlloc(frontier);
                    node->index = word;
                    node->next = *bucket;
                    *bucket = node;
                }
                node->bits0 |= BIT_masks[mask];
                node->bits1 |= g_100011b4[mask];
                ++tls_114f8;
                int key = ((number << 0xe) | b->number) << 2 | kind;
                if (entry->field_c8 != key) {
                    entry->field_c8 = key;
                }
            }
        }
        if (b->next) {
            b = b->next;
            continue;
        }
        break;
    }
}
