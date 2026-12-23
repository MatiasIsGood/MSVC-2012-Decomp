// Global-optimisation decisions: folding a comparison, bounds of a loop constant, the condition a
// branch decides, and the trip count of a loop.
enum TyBaseType { TY_SIGNED = 1, TY_UNSIGNED = 2 };
enum { TY_BASE_MASK = 0x1f000, TY_BASE_SIGNED = TY_SIGNED << 12, TY_BASE_UNSIGNED = TY_UNSIGNED << 12 };

class TupleType {
public:
    unsigned bits;                                  // 0x00  bits 12..16: the base type
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    int IsCompatibleWith(TupleType other) const;
};

enum tagMEMPOOL { Mempool_0 = 0 };

struct tagSYM;

#pragma pack(push, 1)
class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union {
        tagSYM *sym;                                // 0x24
        struct {
            unsigned char field_24;
            unsigned char cseState;
        };
    };
    union {
        __int64 value;                              // 0x28  an integer constant
        struct {
            int field_28;
            int field_2c;
        };
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    int field_3c;                                   // 0x3c

    static __int64 __fastcall FixIval(__int64 value, TupleType type);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void Free(Tuple *t);
    static Tuple *UseLeaf(Tuple *t);
    static void Remove(Tuple *t, int how);
    static void SwapSrcs(Tuple *t);
    static void ReverseCBranch(Tuple *t);
    static void RemoveBranch(Tuple *t);
};
#pragma pack(pop)

struct tagLOOP;
struct tagBLOCK;
struct tagFUNC;
struct tagBV;

// The part of a symbol the loop optimiser reads: its number in the bit vectors.
struct tagHASHENTRY;
struct tagSYM {
    char field_0[0x1c];
    tagHASHENTRY *field_1c;                         // 0x1c  the definition of the condition
    unsigned long field_20;                         // 0x20  its number in the bit vectors
    char field_24[4];
    int field_28;                                   // 0x28
};

// A node of a sparse bit vector and the vector itself.
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;                         // 0x00
    unsigned __int64 bits;                          // 0x04
    tagSBV *next;                                   // 0x0c
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;                                   // 0x00
};

// An expression in the value hash table.
struct tagHASHENTRY {
    tagHASHENTRY *next;                             // 0x00
    unsigned long opcode;                           // 0x04
    TupleType type;                                 // 0x08
    Tuple *src;                                     // 0x0c
    tagSYM *sym;                                    // 0x10
};

extern const unsigned __int64 BIT_masks[];
extern __declspec(thread) Tuple *tls_e2b4[];         // the source operands of the key being made

unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
void __cdecl HshMakeSrcList(unsigned n, ...);
tagHASHENTRY *HshFindEntry(unsigned hash, unsigned long opcode, TupleType type);
const unsigned long *HshGetTrueAssertionOpcodeTable(unsigned long opcode);
const unsigned long *HshGetFalseAssertionOpcodeTable(unsigned long opcode);

// SbvGetNode (0x100d3950), inlined: the node that holds the bit, or 0.
static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}

static __forceinline unsigned char TestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

// The value a leaf contributes to a hash key.
static __forceinline unsigned LeafValue(Tuple *t)
{
    if (!t)
        return 0;
    unsigned char k = t->kind;
    if (k <= 3)
        return t->sym->field_20;
    if (k == 4)
        return (unsigned)t->sym->field_28;
    if (k <= 6)
        return t->sym->field_20;
    if (k == 7)
        return (unsigned char)t->field_28;
    if (k == 8)
        return (unsigned)t->field_24;
    return (unsigned)t->field_24;
}

// HshGetKey, inlined: the hash slot of an opcode with the operands in the source list.
static __forceinline unsigned KeySlot(unsigned long opcode, TupleType type)
{
    unsigned sum = opcode + (type.bits & 0xfff);
    for (int i = 0; tls_e2b4[i]; i++)
        sum += LeafValue(tls_e2b4[i]);
    return sum % 0x65;
}

// A node of the loop's block list: the block and the next node.
struct tagLoopBlockNode {
    tagBLOCK *block;                                // 0x00
    tagLoopBlockNode *next;                         // 0x04
};

#pragma pack(push, 1)
struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *field_14;                             // 0x14
    tagBLOCK *field_18;                             // 0x18
    char field_1c[8];
    tagLoopBlockNode *field_24;                     // 0x24
    Tuple *field_28;                                // 0x28
    Tuple *field_2c;                                // 0x2c
};
#pragma pack(pop)

Tuple *LoptCalcRegionConstantValue(Tuple *t, tagLOOP *loop);
int OvAddOverflowed(__int64 a, __int64 b, TupleType type);
int OvSubtractOverflowed(__int64 a, __int64 b, TupleType type);
int OvMultiplyOverflowed(__int64 a, __int64 b, TupleType type);
unsigned char LoptHasContinue(tagLOOP *loop);
Tuple *LoptLoopTailCompare(tagBLOCK *block, Tuple **out);
int LoptIsInductionVariable(Tuple *t);
int LoptIsRegionConstant(Tuple *t);
Tuple *LoptFinishLoopCount(tagLOOP *loop, Tuple *cond, Tuple *rc, Tuple *value, Tuple *tail, unsigned char *folded);
int LoptConsistentTypes(Tuple *t);
void SbvSetBit(tagBV *bv, unsigned long bit);
void GoptDeleteFlowArc(tagBLOCK *from, tagBLOCK *to, tagFUNC *func, int flag);
void PogoTupCondToUncondBranch(Tuple *t, int flag);

extern int tls_index;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) tagBV *tls_dda4;

extern "C" __int64 __cdecl _allrem(__int64 a, __int64 b);    // __allrem in msvcrt.lib

// Whether the comparison of an induction variable's use against a region constant can be folded,
// knowing the arithmetic that defines the variable (op) and the branch's condition code (cc).
// @ 0x100a3fc0 open 67% inline: without LTCG the build does not inline SbvTestBit and HshGetKey the way the original does, so it is 556 bytes against 768
int __fastcall GoptDetermineCondition(tagBV *available, tagSYM *cond)
{
    if (TestBit(available, cond->field_20))
        return 1;
    tagHASHENTRY *def = cond->field_1c;
    const unsigned long *p;
    tagHASHENTRY *entry;

    for (p = HshGetTrueAssertionOpcodeTable(def->opcode); *p; p++) {
        HshMakeSrcList(2, def->src, def->src->next);
        entry = HshFindEntry(KeySlot(*p, def->type), *p, def->type);
        if (entry && entry->sym && TestBit(available, entry->sym->field_20))
            return 1;
    }
    for (p = HshGetFalseAssertionOpcodeTable(def->opcode); *p; p++) {
        HshMakeSrcList(2, def->src, def->src->next);
        entry = HshFindEntry(KeySlot(*p, def->type), *p, def->type);
        if (entry && entry->sym && SbvTestBit(available, entry->sym->field_20))
            return 2;
    }
    return 3;
}
