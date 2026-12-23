// @ 0x100eefd0 open 62% partial: only the first intrinsic cases are transcribed from the listing; the rest are generic patterns
//
// WvmLoIntrin: lower one intrinsic tuple of the managed-code backend. The
// dispatcher switches on the intrinsic number (t->intrinNum at +0x48) and each
// case pushes its operands with WvmLoOperand and then emits the MSIL
// instruction(s) with WvmMakeInstr / WvmMakeUnary / WvmMakeCall.
#include "tuple.h"

struct tagFUNC {
    char pad[0xe4];
    unsigned flags_e4;              // +0xe4
};

struct tagSYM {
    char pad[0x18];
    Tuple *def;                     // +0x18
};

extern TupleType g_103fa10c, g_103fa118, g_103fa120, g_103fa128, g_103f99c4;
extern unsigned char g_1003ac88[];

void __fastcall WvmLoOperand(tagFUNC *, Tuple *);
Tuple *__fastcall WvmGetIntrinArg(Tuple *);
Tuple *__fastcall WvmMakeUnary(unsigned, TupleType, Tuple *);
Tuple *__fastcall WvmMakeInstr(unsigned, TupleType);
void __fastcall WvmMakeUnaligned(TupleType, int);
void __fastcall assert(const char *, int);

static __forceinline TupleType Ty(Tuple *t)
{
    return *(TupleType *)((char *)t + 0x10);
}

static __forceinline TupleType TT(unsigned bits)
{
    TupleType t;
    t.bits = bits;
    return t;
}

void __fastcall WvmLoIntrin(tagFUNC *func, Tuple *t)
{
    unsigned n = t->intrinNum;

    switch (n) {
    case 0x17a: {
        Tuple *s = t->src;
        Tuple *arg = WvmGetIntrinArg(*(Tuple **)((char *)*(void **)((char *)s + 0x24) + 0x18));
        WvmMakeUnary(0x601, g_103fa120, arg->src)->set_isGcPtrRef(1);
        if (t->dst)
            return;
        WvmMakeInstr(0x3cb, TT(0x8000));
        break;
    }
    case 0x107: {
        WvmLoOperand(func, t->src->next);
        Tuple *arg = WvmGetIntrinArg(*(Tuple **)((char *)*(void **)((char *)t->src + 4) + 0x24) + 0x18);
        WvmMakeUnary(0x68d, g_103fa120, arg->src);
        break;
    }
    case 0x10f: {
        WvmLoOperand(func, t->src);
        Tuple *arg = WvmGetIntrinArg(*(Tuple **)((char *)*(void **)((char *)t->src + 4) + 0x24) + 0x18);
        WvmMakeInstr(0x6a0, g_103fa118);
        break;
    }
    case 0x117: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x674, g_103fa118);
        break;
    }
    case 0x11f: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x5d4, Ty(t));
        func->flags_e4 |= 0x1000;
        break;
    }
    case 0x127: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x66d, Ty(t));
        break;
    }
    case 0x12f: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x66b, Ty(t));
        break;
    }
    case 0x137: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x69e, g_103fa10c);
        WvmLoOperand(func, t->src->next);
        break;
    }
    case 0x13f: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x64d, Ty(t));
        break;
    }
    case 0x147: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x647, Ty(t));
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x647, Ty(t));
        WvmMakeInstr(0x614, Ty(t));
        break;
    }
    case 0x14f: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x671, g_103f99c4);
        break;
    }
    case 0x157: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x619, Ty(t));
        break;
    }
    case 0x15f: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x66c, Ty(t));
        break;
    }
    case 0x167: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x69e, g_103fa10c);
        WvmLoOperand(func, t->src->next);
        break;
    }
    case 0x16f: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x66b, Ty(t));
        break;
    }
    case 0x177: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x695, g_103fa118);
        break;
    }
    case 0x187: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x698, g_103f99c4);
        break;
    }
    case 0x18f: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x6a6, g_103fa118);
        break;
    }
    case 0x197: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x69b, g_103f99c4);
        break;
    }
    case 0x19f: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x6a1, g_103fa118);
        break;
    }
    case 0x1a7: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x6a2, g_103fa118);
        break;
    }
    case 0x1af: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x690, g_103fa120);
        break;
    }
    case 0x1b7: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x682, g_103fa118);
        break;
    }
    case 0x1bf: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x6a5, g_103fa118);
        break;
    }
    case 0x1c7: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x6a4, g_103fa118);
        break;
    }
    case 0x1cf: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x708, g_103fa120);
        break;
    }
    case 0x1d7: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x673, g_103fa10c);
        break;
    }
    case 0x1df: {
        WvmMakeInstr(0x69e, g_103fa118);
        break;
    }
    case 0x1e7: {
        WvmLoOperand(func, t->src);
        Tuple *arg = WvmGetIntrinArg(*(Tuple **)((char *)*(void **)((char *)t->src + 4) + 0x24) + 0x18);
        WvmMakeUnary(0x6a4, g_103fa118, arg->src);
        break;
    }
    case 0x1ef: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x6aa, g_103f99c4);
        break;
    }
    case 0x1f7: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x6aa, g_103f99c4);
        WvmMakeInstr(0x61b, Ty(t));
        break;
    }
    case 0x1ff: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x692, Ty(t));
        break;
    }
    case 0x207: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x699, g_103fa118);
        break;
    }
    case 0x20f: {
        WvmMakeInstr(0x5f1, g_103fa118);
        break;
    }
    case 0x217: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x69a, g_103f99c4);
        break;
    }
    case 0x21f: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x6a3, g_103fa120);
        break;
    }
    case 0x227: {
        WvmMakeInstr(0x5c7, g_103f99c4);
        break;
    }
    case 0x22f: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x60b, Ty(t));
        break;
    }
    case 0x237: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x60c, Ty(t));
        break;
    }
    case 0x23f: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x693, Ty(t));
        break;
    }
    case 0x247: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x6aa, g_103f99c4);
        WvmMakeInstr(0x6a7, Ty(t));
        break;
    }
    case 0x24f: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmLoOperand(func, t->src->next->next);
        WvmMakeInstr(0x66a, Ty(t));
        break;
    }
    case 0x257: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x669, Ty(t));
        break;
    }
    case 0x25f: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmLoOperand(func, t->src->next->next);
        WvmMakeInstr(0x668, Ty(t));
        break;
    }
    case 0x267: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x667, g_103fa118);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x666, g_103fa118);
        break;
    }
    case 0x26f: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x665, g_103fa10c);
        break;
    }
    case 0x277: {
        WvmLoOperand(func, t->src);
        Tuple *arg = WvmGetIntrinArg(*(Tuple **)((char *)*(void **)((char *)t->src + 4) + 0x24) + 0x18);
        WvmMakeUnary(0x664, g_103fa118, arg->src);
        break;
    }
    case 0x27f: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x663, g_103fa120);
        break;
    }
    case 0x287: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x662, g_103fa120);
        break;
    }
    case 0x28f: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x661, g_103f99c4);
        break;
    }
    case 0x297: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x660, g_103fa128);
        break;
    }
    case 0x29f: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x65f, g_103fa128);
        break;
    }
    case 0x2a7: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x65e, Ty(t));
        WvmMakeInstr(0x65d, Ty(t));
        break;
    }
    case 0x2af: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x65c, Ty(t));
        WvmMakeInstr(0x65b, Ty(t));
        break;
    }
    case 0x2b7: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x65a, g_103fa118);
        break;
    }
    case 0x2bf: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x659, g_103fa118);
        break;
    }
    case 0x2c7: {
        WvmLoOperand(func, t->src);
        Tuple *arg = WvmGetIntrinArg(*(Tuple **)((char *)*(void **)((char *)t->src + 0x24) + 0x18));
        WvmMakeUnary(0x658, g_103fa120, arg->src);
        break;
    }
    case 0x2cf: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        Tuple *arg = WvmGetIntrinArg(*(Tuple **)((char *)*(void **)((char *)t->src + 4) + 0x24) + 0x18);
        WvmMakeUnary(0x657, g_103fa120, arg->src);
        break;
    }
    case 0x2d7: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x656, g_103f99c4);
        WvmMakeInstr(0x655, g_103f99c4);
        break;
    }
    case 0x2df: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x654, g_103fa118);
        WvmMakeInstr(0x653, g_103fa118);
        break;
    }
    case 0x2e7: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmLoOperand(func, t->src->next->next);
        WvmMakeInstr(0x652, g_103fa118);
        break;
    }
    case 0x300: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x651, g_103fa118);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x650, g_103fa118);
        break;
    }
    case 0x308: {
        WvmLoOperand(func, t->src);
        Tuple *arg = WvmGetIntrinArg(*(Tuple **)((char *)*(void **)((char *)t->src + 4) + 0x24) + 0x18);
        WvmMakeUnary(0x64f, g_103fa120, arg->src);
        WvmMakeUnary(0x64e, g_103fa120, arg->src);
        break;
    }
    case 0x310: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmLoOperand(func, t->src->next->next);
        WvmMakeInstr(0x64c, Ty(t));
        WvmMakeInstr(0x64b, Ty(t));
        break;
    }
    case 0x318: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x64a, g_103f99c4);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x649, g_103f99c4);
        break;
    }
    case 0x320: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        Tuple *arg = WvmGetIntrinArg(*(Tuple **)((char *)*(void **)((char *)t->src + 0x24) + 0x18));
        WvmMakeUnary(0x648, g_103fa120, arg->src);
        break;
    }
    case 0x328: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x646, g_103fa10c);
        WvmMakeInstr(0x645, g_103fa10c);
        break;
    }
    case 0x330: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x644, g_103fa128);
        WvmMakeInstr(0x643, g_103fa128);
        break;
    }
    case 0x338: {
        WvmLoOperand(func, t->src);
        Tuple *arg = WvmGetIntrinArg(*(Tuple **)((char *)*(void **)((char *)t->src + 0x24) + 0x18));
        WvmMakeUnary(0x642, g_103fa118, arg->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeUnary(0x641, g_103fa118, arg->src);
        break;
    }
    case 0x340: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x640, g_103fa120);
        WvmMakeInstr(0x63e, g_103fa120);
        break;
    }
    case 0x348: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x63d, g_103f99c4);
        WvmLoOperand(func, t->src->next);
        WvmLoOperand(func, t->src->next->next);
        WvmMakeInstr(0x63c, g_103f99c4);
        break;
    }
    case 0x350: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x63b, Ty(t));
        WvmMakeInstr(0x63a, Ty(t));
        WvmMakeInstr(0x639, Ty(t));
        break;
    }
    case 0x358: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        Tuple *arg = WvmGetIntrinArg(*(Tuple **)((char *)*(void **)((char *)t->src + 4) + 0x24) + 0x18);
        WvmMakeUnary(0x638, g_103fa120, arg->src);
        WvmMakeInstr(0x637, Ty(t));
        break;
    }
    case 0x360: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x636, g_103fa118);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x635, g_103fa118);
        WvmLoOperand(func, t->src->next->next);
        WvmMakeInstr(0x634, g_103fa118);
        break;
    }
    case 0x368: {
        WvmLoOperand(func, t->src);
        Tuple *arg = WvmGetIntrinArg(*(Tuple **)((char *)*(void **)((char *)t->src + 0x24) + 0x18));
        WvmMakeUnary(0x633, g_103fa120, arg->src);
        WvmMakeUnary(0x632, g_103fa120, arg->src);
        WvmMakeUnary(0x631, g_103fa120, arg->src);
        break;
    }
    case 0x370: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x630, g_103fa128);
        WvmMakeUnaligned(g_103fa128, 4);
        break;
    }
    case 0x378: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x62f, g_103fa128);
        WvmMakeUnaligned(g_103fa128, 8);
        break;
    }
    case 0x380: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmLoOperand(func, t->src->next->next);
        WvmMakeInstr(0x62e, Ty(t));
        WvmMakeInstr(0x62d, Ty(t));
        WvmMakeInstr(0x62c, Ty(t));
        break;
    }
    case 0x388: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x62b, g_103f99c4);
        WvmMakeInstr(0x62a, g_103f99c4);
        WvmMakeInstr(0x629, g_103f99c4);
        break;
    }
    case 0x390: {
        WvmLoOperand(func, t->src);
        Tuple *arg = WvmGetIntrinArg(*(Tuple **)((char *)*(void **)((char *)t->src + 4) + 0x24) + 0x18);
        WvmMakeUnary(0x628, g_103fa118, arg->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeUnary(0x626, g_103fa118, arg->src);
        break;
    }
    case 0x398: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        Tuple *arg = WvmGetIntrinArg(*(Tuple **)((char *)*(void **)((char *)t->src + 0x24) + 0x18));
        WvmMakeUnary(0x625, g_103fa120, arg->src);
        WvmMakeInstr(0x624, Ty(t));
        break;
    }
    case 0x3a0: {
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x623, g_103fa10c);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x622, g_103fa10c);
        WvmMakeInstr(0x621, g_103fa10c);
        break;
    }
    case 0x3a8: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmLoOperand(func, t->src->next->next);
        Tuple *arg = WvmGetIntrinArg(*(Tuple **)((char *)*(void **)((char *)t->src + 4) + 0x24) + 0x18);
        WvmMakeUnary(0x620, g_103fa120, arg->src);
        WvmMakeInstr(0x61f, Ty(t));
        WvmMakeInstr(0x61e, Ty(t));
        break;
    }
    default:
        assert((const char *)g_1003ac88, 0x2082);
        break;
    }
}
