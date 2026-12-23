// Functions of lur.obj, mdmisc.obj and lowerw.obj that share the compiler's thread state.
#include "tuple.h"
#include <intrin.h>

#pragma intrinsic(_BitScanForward)

enum SR_Action { SR_None = 0, SR_Add = 1, SR_Rotate = 2 };

struct RenameEntry;

// A symbol. Only the fields these functions read are named.
#pragma pack(push, 1)
struct tagSYM {
    TupleType field_0;              // 0
    tagSYM *field_4;                // 4
    unsigned char kind;             // 8
    unsigned char field_9;          // 9
    unsigned char field_a;          // a
    unsigned char field_b;          // b
    tagSYM *field_c;                // c
    int field_10;                   // 0x10
    int field_14;                   // 0x14
    int field_18;                   // 0x18
    int field_1c;                   // 0x1c
    unsigned field_20;              // 0x20
    int field_24;                   // 0x24
    Tuple *field_28;                // 0x28
    int field_2c;                   // 0x2c
    char field_30[0xb];             // 0x30
    unsigned field_3b;              // 0x3b
    unsigned char field_3f;         // 0x3f
    char field_40[8];               // 0x40
};
#pragma pack(pop)

// An entry of the induction-variable hash.
struct IvHashEntry {
    Tuple *iv;                      // 0
    unsigned index;                 // 4
    int action;                     // 8
    tagSYM *sym;                    // c
    IvHashEntry *next;              // 0x10
};

// An entry of the induction-variable rename hash.
struct RenameEntry {
    tagSYM *sym;                    // 0
    tagSYM *result;                 // 4
    RenameEntry *next;              // 8
    int action;                     // c
};

// The compiler's thread-local state, as far as these functions reach into it.
struct LurTls {
    char pad_0[0xf0dc];
    IvHashEntry *ivHash[0x40];       // 0xf0dc
    RenameEntry *renameHash[0x40];   // 0xf1dc
    char pad_f2dc[0x113f4 - 0xf2dc];
    char *regTemps;                 // 0x113f4
    char pad_113f8[0x114dc - 0x113f8];
    unsigned ssaDefNo;              // 0x114dc
};
extern __declspec(thread) LurTls tls_0;

tagSYM *__fastcall LurFindInIvRenameHash(tagSYM *sym, SR_Action action);
tagSYM *__fastcall SymMakeTmpVar(TupleType type);
void __fastcall SymPromoteTmpvar(tagSYM *sym, int n);
char *__fastcall getmem(unsigned pool, unsigned size);

// The kind mask of a tuple: 6 for the kinds that have a symbol, else 0.
static __forceinline int KindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Set one bit field of a tuple's operand flags.
static __forceinline void SetOperandFlag(Tuple *t, unsigned mask, int value)
{
    unsigned flag = ((unsigned)value << 6) & mask;
    t->operandFlags = (t->operandFlags & ~mask) | flag;
}
