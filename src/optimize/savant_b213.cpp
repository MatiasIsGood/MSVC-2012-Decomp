// build: /GS
// Functions for batch 213: OptPopLengthConvert (optimize.obj), CoffTerm (coffemit.obj) and
// RdrOpEq (reader.obj), reconstructed from their disassembly. Each object sees its own layout
// of the shared records, so every function declares what it needs here.
#include "coffemit.h"
#include <stdio.h>

// ---------------------------------------------------------------------------
// Shared back-end records
// ---------------------------------------------------------------------------

struct tagSYM;

class Tuple;

enum tagMEMPOOL { POOL_0 = 0 };

enum TyBaseType { TY_BASE_CHAR = 1, TY_BASE_INT = 2 };
enum TyFEAlign { TY_FE_ALIGN_UNKNOWN = 0 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11 the size, 12..16 the base type

    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
    friend Tuple *OptPopLengthConvert(Tuple *, Tuple *, Tuple *);
};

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
        unsigned char mode;                         // 0x24 of an instruction: 2 a pure expression
    };
    union {
        __int64 value;                              // 0x28 of a constant: its value
        struct { int valueLo; int valueHi; };        // its two halves
        struct { tagSYM *reg; tagSYM *indirectSym; } f;
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    union {
        Tuple *condSetterList;                      // 0x3c of a branch: its condition setters
        unsigned char conditionCode;                // 0x3c of a kind 0x10 use: the condition code
    };

    static void __fastcall DetachInstrMemRefRegs(Tuple *t);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *__fastcall CopyList(Tuple *t);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static void __fastcall Free(Tuple *t);
    static void __fastcall InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                           void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
};

// The compiler's thread-local state from the start of the thread's block.
struct OptState {
    char field_0[0xf6e8];
    Tuple *statement;                               // 0xf6e8: the return or branch whose tree is optimised, else 0
};
extern __declspec(thread) OptState tls_0;

// ---------------------------------------------------------------------------
// OptPopLengthConvert (optimize.obj): shorten a conversion that feeds a binary
// operator, a shift or a compare.
// ---------------------------------------------------------------------------

Tuple *__fastcall OptTryBinPopCvt(Tuple *, Tuple *, TupleType, Tuple *);
Tuple *__fastcall OptLiftSrc(Tuple *, Tuple *);
Tuple *__fastcall OptInsertConvert(Tuple *, Tuple *, TupleType);
Tuple *__fastcall OptPopCvt(Tuple *, Tuple *, TupleType, Tuple *);
int __fastcall OptHoistOutSideEffect(Tuple *);

enum { OPAND = 0x531, OPOR = 0x532, OPXOR = 0x533, OPSHR = 0x537, OPCMP = 0x53d, OPCONVERT = 0x514 };

// @ 0x1004bbf0 open 87% regalloc: the size masks and the conversion type take other registers than the original's (it keeps the type in esi, conv at [ebp-4], the sizes at [ebp-8]/[ebp-0xc]); layout: the profile's 75-byte cold piece cannot be produced without it
Tuple *__fastcall OptPopLengthConvert(Tuple *t, Tuple *conv, Tuple *parent)
{
    Tuple *src = conv->src;
    TupleType srcType = src->type;
    unsigned tSize = t->type.bits & 0xfff;
    unsigned srcSize = srcType.bits & 0xfff;
    if (srcSize > tSize)
        return 0;
    if (!((1u << srcType.BaseType()) & 0x1e))
        return 0;
    if (!((1u << t->type.BaseType()) & 0x1e))
        return 0;
    switch (t->opcode) {
    case OPAND:
    case OPOR:
    case OPXOR:
        return OptTryBinPopCvt(t, conv, srcType, parent);
    case OPSHR:
        if ((srcType.BaseType() == 1) != (t->type.BaseType() == 1)) {
            if (srcType.BaseType() != 2 || srcSize == tSize)
                return 0;
        }
        if (conv != t->src)
            return 0;
        if (tSize > 4) {
            unsigned char kind = t->src->next->kind;
            if (kind != 7)
                return 0;
            if (t->src->next->value >= (__int64)(srcSize << 3)) {
                if (srcType.BaseType() == 2) {
                    Tuple *k = Tuple::MakeIntConst(srcType, 0);
                    OptHoistOutSideEffect(conv->src);
                    Tuple::ReplaceSrc(conv, conv->src, k);
                    return 0;
                }
            }
            if (t->src->next->value >= 0x20)
                return 0;
        }
        {
            Tuple *cvt = OptInsertConvert(t->src->next, t, srcType);
            unsigned mask = (1u << cvt->kind) & 0xffe;
            if (!mask) {
                Tuple::DetachInstrMemRefRegs(cvt);
                cvt->mode = 2;
            }
            return OptPopCvt(t, conv, srcType, parent);
        }
    case OPCMP: {
        unsigned char cc;
        if (parent) {
            cc = parent->conditionCode;
        } else {
            Tuple *statement = tls_0.statement;
            if (!statement)
                return 0;
            cc = statement->condition & 0x1f;
        }
        if (cc != 1 && cc != 2) {
            if (tSize <= srcSize) {
                if (tSize == srcSize)
                    return 0;
            } else if (t->type.BaseType() == 2 && srcType.BaseType() == 1) {
                return 0;
            }
            if (t->type.BaseType() == 2 && srcType.BaseType() == 1)
                srcType = TupleType(TY_BASE_INT, (unsigned short)srcSize, (TyFEAlign)tSize);
        }
        if (t->src->opcode == OPCONVERT && t->src->next->opcode == OPCONVERT) {
            Tuple *x = t->src == conv ? t->src->next : t->src;
            unsigned otherBits = x->src->type.bits;
            if ((src->type.BaseType() == 1) != ((otherBits & 0x1f000) == 0x1000)) {
                if (src->type.BaseType() == 2)
                    return 0;
                if ((src->type.bits & 0xfff) <= (otherBits & 0xfff))
                    return 0;
            }
        }
        Tuple *r = OptTryBinPopCvt(t, conv, srcType, parent);
        if (r && r != t) {
            OptLiftSrc(r, parent);
            return t;
        }
        return r;
    }
    }
    return 0;
}

