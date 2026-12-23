// @ 0x10182590 open 87% regalloc: the original keeps align in BL and volat in EDI across the size loop, while ours spills align and hoists the constants 8/4 into EDI; the profile also moves most of the 0x577 struct-copy case to the cold area
// Lowering of the MSIL exception instructions (?WvmLoExcept@@YIXPAUtagFUNC@@PAVTuple@@@Z), lowerw.obj.
#include "accessors.h"

struct tagFUNC;
struct tagSYMBOL;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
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
    unsigned field_1c;                              // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union { int field_24; tagSYM *sym; };            // 0x24
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    unsigned char field_3c;                         // 0x3c (align byte)
};

struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char kind;                             // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *owner;                                  // 0x0c
    tagSYM *next;                                   // 0x10
    int field_14;                                   // 0x14
    Tuple *def;                                     // 0x18
    int field_1c;                                   // 0x1c
    int number;                                     // 0x20
    int field_24[3];                                // 0x24
    unsigned char align;                            // 0x30
};

extern "C" TupleType g_103f99c4, g_103fa118, g_103fa10c, g_103fa128, g_103fa12c, g_103fa130;

CHECKED_READ(src)
CHECKED_READ(kind)
CHECKED_READ(field_1c)
CHECKED_READ(field_3c)
CHECKED_READ(sym)
CHECKED_READ(def)

Tuple *__fastcall WvmMakeReturn(unsigned long, TupleType);
Tuple *__fastcall WvmMakeInstr(unsigned long, TupleType);
Tuple *__fastcall WvmMakeUnary(unsigned long, TupleType, Tuple *);
void __fastcall WvmMakeStackAdjust(int);
void __fastcall WvmLoOperand(tagFUNC *, Tuple *);
void __fastcall WvmLoIntrin(tagFUNC *, Tuple *);
unsigned char __fastcall WvmLoIndirAddr(tagFUNC *, Tuple *, int);
void __fastcall WvmMakeIndirLoadStore(TupleType, unsigned char, unsigned char, int);
void __fastcall WvmLoSymbolAddr(Tuple *);
unsigned char __fastcall WvmSymRequiresIndir(tagSYM *);

void __fastcall WvmLoExcept(tagFUNC *f, Tuple *t)
{
    switch (t->opcode) {
    case 0x580:
        if (t->src == 0) {
            WvmMakeReturn(0x6ad, g_103f99c4);
            return;
        }
        // fall through
    case 0x574:
        WvmMakeInstr(0x676, g_103f99c4);
        return;
    case 0x577: {
        if (Read_src(t) == 0)
            return;
        unsigned base = Read_src(t)->type.BaseType();
        if (!((base == 6 || base == 7) &&
              (Read_kind(Read_src(t)) == 6 ||
               (Read_kind(Read_src(t)) == 2 &&
                WvmSymRequiresIndir(Read_sym(Read_src(t))))))) {
            WvmLoOperand(f, Read_src(t));
            return;
        }
        unsigned char align;
        Tuple *s = Read_src(t);
        unsigned volat = (s->field_1c >> 8) & 1;
        unsigned size = (unsigned short)s->type.bits & 0xfff;
        if (s->kind == 2) {
            WvmLoSymbolAddr(s);
            align = Read_sym(Read_src(t))->align;
        } else {
            Tuple *ix = Read_src(s);
            if (ix != 0 && ((1u << Read_kind(ix)) & 6) &&
                Read_def(Read_sym(Read_src(s))) != 0 && Read_kind(Read_def(Read_sym(Read_src(s)))) == 0x12) {
                WvmLoIntrin(f, Read_def(Read_sym(Read_src(s))));
                align = Read_field_3c(Read_src(t));
            } else {
                align = WvmLoIndirAddr(f, Read_src(t), 1);
            }
        }
        for (; size >= 8; size -= 8) {
            if (size > 8)
                WvmMakeInstr(0x670, g_103f99c4);
            WvmMakeIndirLoadStore(g_103fa128, align, volat, 1);
            if (size > 8) {
                WvmMakeInstr(0x671, g_103f99c4);
                WvmMakeInstr(0x600, g_103fa10c);
                WvmMakeInstr(0x60e, g_103fa10c);
            }
        }
        if (size >= 4) {
            if (size > 4)
                WvmMakeInstr(0x670, g_103f99c4);
            WvmMakeIndirLoadStore(g_103fa10c, align, volat, 1);
            if (size > 4) {
                WvmMakeInstr(0x671, g_103f99c4);
                WvmMakeInstr(0x5fc, g_103fa10c);
                WvmMakeInstr(0x60e, g_103fa10c);
            }
            size -= 4;
        }
        if (size >= 2) {
            if (size & 1)
                WvmMakeInstr(0x670, g_103f99c4);
            WvmMakeIndirLoadStore(g_103fa12c, align, volat, 1);
            if (size & 1) {
                WvmMakeInstr(0x671, g_103f99c4);
                WvmMakeInstr(0x5fa, g_103fa10c);
                WvmMakeInstr(0x60e, g_103fa10c);
            }
            size -= 2;
        }
        if (size != 0)
            WvmMakeIndirLoadStore(g_103fa130, align, volat, 1);
        return;
    }
    case 0x584:
        WvmLoOperand(f, t->src);
        WvmMakeInstr(0x675, t->src->type);
        return;
    case 0x585:
        if (t->src != 0)
            WvmMakeUnary(0x6a2, g_103fa118, t->src);
        return;
    case 0x588:
    default:
        WvmMakeStackAdjust((int)f);
        if (t->dst == 0) {
            WvmMakeInstr(0x671, g_103f99c4);
            return;
        }
        WvmLoOperand(f, t->src);
        WvmMakeReturn(0x6ac, g_103f99c4);
        return;
    }
}
