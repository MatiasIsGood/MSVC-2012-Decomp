#include "tuple.h"

// ---------------------------------------------------------------------------
// Views of the compiler's structures: only the fields these functions read are named.
// ---------------------------------------------------------------------------

// A symbol, as the SDSU code sees it: the definition at 0x18 and the equivalence fields.
struct tagSYM {
    TupleType field_0;                  // 0x00 the symbol's type
    char field_4[4];                    // 0x04
    unsigned char field_8;              // 0x08
    char field_9[3];                    // 0x09
    tagSYM *field_c;                    // 0x0c
    char field_10[8];                   // 0x10
    Tuple *definition;                  // 0x18 the instruction that defines it
    char field_1c[4];                   // 0x1c
    unsigned long field_20;             // 0x20
    unsigned long field_24;             // 0x24 compared with a type's size in MscIsCopyConstructorForRVO
    long field_28;                      // 0x28
    char field_2c[8];                   // 0x2c
};

// The instruction-level summary of a function. Its ip flags stand at +0x50 of the call graph node;
// src/globopt/savant_b2.cpp has the same layout.
struct BottomUpInformation {
    int field_0;                        // 0x00 (0x50 in the node)
    int field_4;                        // 0x04 (0x54)
    int field_8;                        // 0x08 (0x58)
    int field_c;                        // 0x0c (0x5c)
    bool CanWriteRealValue();
    void set_ipNoUnknownKills(bool);
    void set_ipNoUnknownRefs(bool);
    void set_ipSafeGlobalNotKilled(bool);
    void set_ipSafeGlobalNotRefd(bool);
    void set_ipNoGlobalStateMods(bool);
    void set_ipNoGlobalStateRefs(bool);
    void set_ipHasOnlyCanCseIntrinsics(bool);
};

struct tagBV {
    char field_0[4];                    // 0x00
    unsigned char field_4;              // 0x04 the pool it was made in
};

struct tagCALLGRAPHNODE {
    char field_0[4];                    // 0x00
    void *field_4;                      // 0x04 the symbol it belongs to
    char field_8[0x48];                  // 0x08
    BottomUpInformation ip;             // 0x50
    char field_60[0xc];                 // 0x60
    tagBV *field_6c;                    // 0x6c
    tagBV *field_70;                    // 0x70
};

// A symbol as the symbol table code sees it. Packed: the flags dword at 0x3b is unaligned.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];                    // 0x00
    char *field_4;                      // 0x04 its name
    char field_8[0x18];                  // 0x08
    unsigned long field_20;             // 0x20
    char field_24[0x10];                // 0x24
    unsigned char kind;                 // 0x34
    char field_35;                      // 0x35
    unsigned char field_36;             // 0x36
    char field_37[4];                   // 0x37
    unsigned long field_3b;             // 0x3b
    char field_3f;                      // 0x3f
    char field_40[0x18];                // 0x40
    tagCALLGRAPHNODE *field_58;         // 0x58
    unsigned long field_5c;             // 0x5c
};
#pragma pack(pop)

struct tagSYMTAB {
    char field_0[0x18];                 // 0x00
};

// What the symbol table globals are wrapped in (the writer of this session's thread is checked).
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

enum tagSSR_TYPE { };
enum tagMEMPOOL { };
enum PutSymFlags { };

extern char g_10018730[];
extern tagSYMTAB Symtab0;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> MscInitializerDummyFuncSymbol;

// ---------------------------------------------------------------------------
// Callees, with the types of their public names.
// ---------------------------------------------------------------------------

tagSYM *__fastcall SymMakeTmpReg(TupleType type);
tagSYM *__fastcall SymMakeEquiv(tagSYM *a, tagSYM *b, TupleType type, unsigned long n, long off);
tagSYMBOL *__fastcall newsym(tagSSR_TYPE type, tagMEMPOOL pool);
tagCALLGRAPHNODE *__fastcall CgAllocNode();
unsigned long __fastcall newkey();
unsigned long __fastcall SSSetKey(tagSYMBOL *sym, unsigned long key);
char *__fastcall pstrdup(const char *s, tagMEMPOOL pool);
int __fastcall SSMarkIsInstantiate(tagSYMBOL *sym);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagSYMBOL *__fastcall putsym(tagSYMTAB *table, tagSYMBOL *sym, PutSymFlags flags);

// The mask kept in a local, returned by value: that keeps the original's `and eax, 6` (docs/codegen.md).
static __forceinline int RegOrMemMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// ---------------------------------------------------------------------------
// Functions
// ---------------------------------------------------------------------------

#pragma optimize("y", on)
// @ 0x1008cdc0 open 93% frame: the original's 8-aligned frame comes from the whole-program link; an align(8) local gives the same esp-relative layout with a 4-byte larger frame, and the SymMakeEquiv call reuses one argument slot because its 4th argument is dead in the original
Tuple *__fastcall SduReplicatePureTree(tagSYM *sym, Tuple **a, Tuple **b)
{
    Tuple *t = Tuple::Copy(sym->definition, 0);
    *a = t;
    *b = t;
    Tuple *src = t->src;
    while (src) {
        Tuple *next = src->next;
        if (RegOrMemMask(src) && src->sym->definition) {
            // The two out parameters are one 8-byte local, which is what makes the frame 8-aligned.
            __declspec(align(8)) Tuple *pair[2];
            Tuple *r = SduReplicatePureTree(src->sym, &pair[1], &pair[0]);
            if (src->type.bits != r->type.bits) {
                r->type.bits = src->type.bits;
                r->sym = SymMakeEquiv((*a)->sym, (tagSYM *)(src->type.bits & 0xfff), src->type,
                                      src->type.bits, 0);
            }
            Tuple::ReplaceAndUnlinkSrc(*b, src, r);
            Tuple::Free(src);
            Tuple::InsertListAfter(pair[0], *a, 0);
            *a = pair[1];
        }
        src = next;
    }
    Tuple *result = 0;
    for (Tuple *dst = (*b)->dst; dst; dst = dst->next) {
        if (RegOrMemMask(dst) && dst->sym->definition) {
            tagSYM *old = dst->sym;
            tagSYM *tmp = SymMakeTmpReg(dst->type);
            dst->sym = tmp;
            dst->reg = tmp;
            tmp->definition = *b;
            if (old->field_c == sym->field_c) {
                Tuple *copy = Tuple::Copy(dst, 0);
                result = copy;
                if (copy->type.bits != sym->field_0.bits) {
                    copy->type.bits = sym->field_0.bits;
                    copy->sym = SymMakeEquiv(copy->sym, (tagSYM *)(sym->field_0.bits & 0xfff), sym->field_0,
                                             sym->field_0.bits & 0xfff, 0);
                }
            }
        }
    }
    return result;
}
#pragma optimize("y", off)

// @ 0x10197b00 open 95% regalloc: the original saves esi/edi in the prologue and keeps the 0x525 block out of line; this build shrink-wraps the saves and inlines the block, and the walk keeps its result in ebx instead of [ebp-4]
int __fastcall MscIsCopyConstructorForRVO(Tuple *call, tagSYM *result, tagSYM **out)
{
    *out = 0;
    if (call->opcode == 0x525) {
        Tuple *dst = call->dst;
        if (dst->kind == 6) {
            Tuple *p = dst->src;
            if (p->kind != 2 || p->sym != result)
                return 0;
            Tuple *q = call->src;
            if (q->kind == 2) {
                tagSYM *sym = q->sym;
                if (sym->field_8 == 4 || sym->field_8 == 3) {
                    if (sym->field_28)
                        return 1;
                    tagSYM *s2 = sym->field_c;
                    if (s2->field_24 == (unsigned short)call->type.bits & 0xfff)
                        *out = s2;
                }
            }
            return 1;
        }
    }
    if (call->kind != 0xe)
        return 0;
    int found = 0;
    tagSYM *mem = 0;
    Tuple *src = call->src;
    if (!src)
        return found;
    do {
        if (((1 << src->kind) & 6) && src->sym->definition) {
            Tuple *def = src->sym->definition;
            if (def->opcode == 0x50d || def->opcode == 0x524) {
                Tuple *s = def->src;
                unsigned char k = s->kind;
                if (k == 2 && result == s->sym) {
                    found = 1;
                } else {
                    if (k != 3)
                        return found;
                    if (mem)
                        return found;
                    mem = s->sym;
                    if (mem->field_8 != 4 && mem->field_8 != 3)
                        return found;
                    if (mem->field_28)
                        return found;
                }
            }
        }
        src = src->next;
    } while (src);
    if (found && mem)
        *out = mem->field_c;
    return found;
}
