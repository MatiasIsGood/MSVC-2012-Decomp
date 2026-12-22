// build: /O2
// Global data-flow over one block: which dwords of the XMM registers are known to be zero.
//
// Every XMM register has four bits, one for each 32-bit part. For each instruction that writes an XMM
// register the function builds two sets, the parts the instruction defines (`kill`) and the parts that
// are zero afterwards (`gen`), and updates the running set: in = (in & ~kill) | gen. Along the way it
// rewrites instructions that the zero parts make simpler (LgoRemoveOrConvertToXor, LgoMakeFullRegMov,
// LgoCheckNConvertToPackedOperation) and narrows destinations.
//
// Compiled for speed, as the profile had it. The macros below keep the forty cases readable; each expands to
// the calls the original makes one after the other.
struct tagBLOCK;

struct tagSYM {                          // a register symbol is 100 bytes
    char pad_0[0xc];
    tagSYM *field_c;                     // the symbol of the whole register
    char pad_10[0x10];
    unsigned field_20;                   // register number
    char pad_24[0x40];
};

struct tagBV {
    union {
        unsigned *bits;
        unsigned __int64 *words;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned size : 24;                  // in bits
};

#pragma pack(push, 4)
struct SbvNode {
    unsigned base;                       // number of the first bit
    unsigned __int64 bits;
    SbvNode *next;
};
#pragma pack(pop)
#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    SbvNode *node;
    unsigned __int64 bits;
};
#pragma pack(pop)

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    // Out of line without __forceinline once a profile is replayed; the original has it inline.
    __forceinline TupleType(const TupleType &o) : bits(o.bits) {}
    static bool __fastcall EquivType(const TupleType &, const TupleType &);
};

class Tuple {
public:
    void *vtable;                                      // 0x00
    Tuple *next;                                       // 0x04
    unsigned opcode;                                   // 0x08
    unsigned char kind, flags, field_e, condition;     // 0x0c
    TupleType type;                                    // 0x10
    int field_14;                                      // 0x14
    Tuple *prev;                                       // 0x18
    tagBLOCK *block;                                   // 0x1c
    unsigned short line, field_22;                     // 0x20
    tagBV *regs;                                       // 0x24, of a register-set operand
    tagSYM *sym;                                       // 0x28
    int field_2c;                                      // 0x2c
    Tuple *src;                                        // 0x30
    Tuple *dst;                                        // 0x34

    unsigned long get_opcode();
    static Tuple *__fastcall MakePhysReg(unsigned long, TupleType);
    static Tuple *__fastcall ReplaceDst(Tuple *, Tuple *, Tuple *);
    static void __fastcall Remove(Tuple *, int);
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                        // +0x1c
    Tuple *last;                         // +0x20
};

struct Node {
    Node *next;
    Tuple *tuple;
};
struct tagBlkInfo {
    char pad_0[0xc];
    int hasXmmDef;                       // +0xc
    Node *tuples;                        // +0x10, what LgoAddTuples collects
};

struct GlobalState {
    char pad_0[0x364];
    unsigned char field_364;
    char pad_365[0x398 - 0x365];
    unsigned char flags_398;
};

extern __declspec(thread) Node *tls_ed28;              // free list of Node
extern __declspec(thread) tagSYM *tls_113f4;           // the register symbols, by register number
extern __declspec(thread) GlobalState *tls_850;
extern __declspec(thread) tagBV *tls_5c8[];            // free bit vectors, by pool

extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 BIT_clear_masks[];
extern const __int64 Opcode_dope[];
extern TupleType g_103fa2b0, g_103fa2b8, g_103fa2bc, g_103fa2c0;

char *__fastcall getmem(unsigned pool, unsigned size);
tagBV *__fastcall BvAllocPbv(enum tagMEMPOOL pool);
void __fastcall FbvSetBit(tagBV *, unsigned long);
unsigned char __fastcall FbvTestBit(tagBV *, unsigned long);
void __fastcall FbvSetAll(tagBV *, unsigned long);
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);
int __fastcall MscIsLoadingZero(Tuple *);
void __fastcall LgoRemoveOrConvertToXor(Tuple *, tagBV *, tagBV *);
void __fastcall LgoMakeFullRegMov(Tuple *);
int __fastcall LgoCheckNConvertToPackedOperation(Tuple *, tagBV *, tagBV *, tagBV *, Tuple **);
void __fastcall LgoAddTuples(tagBlkInfo *, Tuple *);

enum tagMEMPOOL { POOL_9 = 9 };

extern "C" unsigned char _BitScanForward(unsigned long *, unsigned long);
#pragma intrinsic(_BitScanForward)


// The bit-vector helpers are macros, not inline functions: c2force's counts line names a branch by its line in the
// function, and docs/forced/1006d150.txt holds those names.
#define NEWFBV(v) tagBV *v = BvAllocPbv(POOL_9); v->size = 0x40; v->bits = (unsigned *)getmem(9, 8); v->pool = 9;
#define FreeFbv(v) { tagBV *bv_ = (v); bv_->nextFree = tls_5c8[bv_->pool]; tls_5c8[bv_->pool] = bv_; }
#define ZeroFbv(v) { unsigned __int64 *p_ = (v)->words; for (unsigned n_ = ((v)->size + 0x3f) >> 6; n_; --n_) *p_++ = 0; }
#define CopyFbv(to, from) { unsigned n_ = ((from)->size + 0x3f) >> 6; unsigned __int64 *d_ = (to)->words, *s_ = (from)->words; do { *d_++ = *s_++; } while (--n_); }
#define MinusFbv(to, from) { unsigned n_ = ((from)->size + 0x3f) >> 6; unsigned __int64 *d_ = (to)->words, *s_ = (from)->words; for (; n_; --n_) *d_++ &= ~*s_++; }
#define OrFbv(to, from) { unsigned n_ = ((from)->size + 0x3f) >> 6; unsigned __int64 *d_ = (to)->words, *s_ = (from)->words; do { *d_++ |= *s_++; } while (--n_); }
#define SetBitInline(bv, n) (bv)->words[(n) >> 6] |= BIT_masks[(n) & 0x3f]
#define SBVNEXT(r, pos) { r = (unsigned long)-1; int go_ = 1; \
    if (pos.bits == 0) { go_ = 0; if (pos.node) { pos.node = pos.node->next; if (pos.node) { pos.bits = pos.node->bits; go_ = 1; } } } \
    if (go_) { unsigned long index_; unsigned half_, shift_; \
        if ((unsigned)pos.bits) { shift_ = 0; half_ = (unsigned)pos.bits; } else { shift_ = 0x20; half_ = (unsigned)(pos.bits >> 32); } \
        if (_BitScanForward(&index_, half_)) { r = pos.node->base + (index_ + shift_); pos.bits &= BIT_clear_masks[r & 0x3f]; } } }

// The __assume, as an assertion becomes in a release build, keeps the four reads of the number apart (docs/codegen.md).
static __forceinline tagSYM *SymOf(Tuple *t) { __assume(t != 0); return t->sym; }
#define REGNO(x) (SymOf(x)->field_20)
// An operand that is one of the XMM or YMM registers.
#define IS_XMM(x) ((x)->kind == 1 && ((REGNO(x) >= 0x70 && REGNO(x) <= 0x7f) || \
                                      (REGNO(x) >= 0x90 && REGNO(x) <= 0x15f)))
// Its number among the XMM registers.
#define XMM_INDEX(s) (MscGetCorrespondingXMMRegister((s), 0)->field_c->field_20 - tls_113f4[0x90].field_c->field_20)

#define KILL(n) FbvSetBit(kill, (n))
#define GEN(n) FbvSetBit(gen, (n))
#define Z(n) FbvTestBit(in, (n))
#define D (d * 4)
#define S1 (s1 * 4)
#define S2 (s2 * 4)
#define S3 (s3 * 4)
#define KILL4() (KILL(D + 3), KILL(D + 2), KILL(D + 1), KILL(D))
#define SIZE(x) ((unsigned short)(x)->type.bits & 0xfff)
#define TO_XOR() LgoRemoveOrConvertToXor(t, in, gen)
#define NARROW_DST(to, ty) Tuple::ReplaceDst(t, (to), Tuple::MakePhysReg(MscGetCorrespondingXMMRegister((to)->sym, 0)->field_20, ty))
#define SMALL_VECTOR() (TupleType::EquivType(t->type, g_103fa2b0) || ((t->type.bits & 0x1f000) == 0xd000 && SIZE(t) <= 0x10))

#define BODY_7() \
    KILL(D + 1); KILL(D); GEN(D + 3); GEN(D + 2); \
    if (IS_XMM(src1) && Z(S1 + 3) && Z(S1 + 2)) { GEN(D + 3); GEN(D + 2); GEN(D + 1); }
#define BODY_18() \
    GEN(D + 3); GEN(D + 2); KILL(D + 1); KILL(D); \
    NARROW_DST(dst, g_103fa2c0); \
    if (s1zero) TO_XOR();

// @ 0x1006d150 open 91% frame: the whole body, 3,336 instructions against the original's 3,353, first difference at +3. The original has the double-aligned frame (and esp,-8, locals from esp), which no option or source of one compile gives a function without 8-byte floating locals: the whole link's call graph hints it. Forced in c2 (c2force frame:align=on) the prologue is the original's up to the frame size, 0x64 against 0x5c. The rest is the profile's: with a guessed one replayed (counts) and the frame forced, the code splits into hot and cold parts as the original does and the 42 switch cases differ in 158 instructions with registers and stack slots left out, 714 with them (554 with 56 registers forced); the lines are in docs/forced/1006d150.txt. Left: more register picks, block order, and where D + 1..3 is kept or computed again. The flag test and the type test before KILL4 are two branches, each with its own copy. Remove is called with ecx only and get_opcode keeps ecx and edx: the whole link's too.
void __fastcall LgoEvaluateZero(tagBLOCK *blk, tagBlkInfo *info, tagBV *in)
{
    NEWFBV(gen)
    NEWFBV(kill)
    NEWFBV(tmp)

    if (info->tuples) {
        Node *n = info->tuples;
        Node **link;
        do {
            link = &n->next;
            n = *link;
        } while (n);
        *link = tls_ed28;
        tls_ed28 = info->tuples;
        info->tuples = 0;
    }

    Tuple *last = blk->last;
    Tuple *next;
    for (Tuple *t = blk->first->next; t != last; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;
        Tuple *dstNext;
        for (Tuple *dst = t->dst; dst; dst = dstNext) {
            dstNext = dst->next;
            ZeroFbv(gen);
            ZeroFbv(kill);
            ZeroFbv(tmp);
            if (IS_XMM(dst)) {
                unsigned d = XMM_INDEX(dst->sym);
                unsigned s1 = (unsigned)-1, s2 = (unsigned)-1, s3;
                int s2zero = 0, s1zero = 0;
                Tuple *src1 = t->src, *src2, *src3;
                if (src1) {
                    s1zero = MscIsLoadingZero(src1);
                    if (IS_XMM(src1)) {
                        s1 = XMM_INDEX(src1->sym);
                        src2 = t->src->next;
                        if (src2) {
                            s2zero = MscIsLoadingZero(src2);
                            if (IS_XMM(src2))
                                s2 = XMM_INDEX(src2->sym);
                            src3 = t->src->next->next;
                            if (src3) {
                                MscIsLoadingZero(src3);
                                if (IS_XMM(src3))
                                    s3 = XMM_INDEX(src3->sym);
                            }
                        }
                    }
                }
                info->hasXmmDef = 1;
                switch (t->opcode) {
                case 0x4: case 0x8: case 0x131: case 0x136: case 0x16e: case 0x1a0: case 0x1ee: case 0x241:
                case 0x243: case 0x245: case 0x29f: case 0x2d6: case 0x2da: case 0x2e6: case 0x2e8: case 0x30d:
                case 0x31e: case 0x322: case 0x34b: case 0x356: case 0x3bd: case 0x3dc:
                    KILL4();
                    if (Z(S1 + 3) && Z(S1 + 2) && IS_XMM(src2) && Z(S2 + 3) && Z(S2 + 2)) { GEN(D + 3); GEN(D + 2); }
                    if (Z(S1 + 1) && Z(S1) && IS_XMM(src2) && Z(S2 + 1) && Z(S2)) { GEN(D + 1); GEN(D); }
                    break;
                case 0x5: case 0x9: case 0xc: case 0xe: case 0x132: case 0x137: case 0x165: case 0x16f: case 0x19e:
                case 0x19f: case 0x1a1: case 0x1a2: case 0x1a3: case 0x1a4: case 0x1a5: case 0x1a6: case 0x1a7:
                case 0x1a9: case 0x1ab: case 0x1ca: case 0x1cb: case 0x1cc: case 0x1cd: case 0x1d0: case 0x1d1:
                case 0x1d2: case 0x1d6: case 0x1ec: case 0x1ed: case 0x1ef: case 0x1f0: case 0x1f1: case 0x1f2:
                case 0x1f3: case 0x23a: case 0x23b: case 0x23c: case 0x242: case 0x244: case 0x246: case 0x24c:
                case 0x24d: case 0x257: case 0x258: case 0x259: case 0x25a: case 0x25b: case 0x25c: case 0x25d:
                case 0x25e: case 0x26c: case 0x2a0: case 0x2d7: case 0x2db: case 0x2e3: case 0x2e5: case 0x2e7:
                case 0x2e9: case 0x30e: case 0x315: case 0x31f: case 0x323: case 0x348: case 0x34c: case 0x354:
                case 0x355: case 0x357: case 0x358: case 0x359: case 0x35a: case 0x35b: case 0x35d: case 0x35e:
                case 0x35f: case 0x360: case 0x361: case 0x362: case 0x387: case 0x388: case 0x389: case 0x38a:
                case 0x38b: case 0x38c: case 0x38d: case 0x38e: case 0x38f: case 0x390: case 0x391: case 0x392:
                case 0x3a3: case 0x3a4: case 0x3a5: case 0x3a6: case 0x3a8: case 0x3ae: case 0x3af: case 0x3b0:
                case 0x3bb: case 0x3bc: case 0x3be: case 0x3bf: case 0x3c0: case 0x3c1: case 0x3c2: case 0x3dd:
                    KILL4();
                    if (Z(S1) && IS_XMM(src2) && Z(S2)) GEN(D);
                    if (Z(S1 + 1) && IS_XMM(src2) && Z(S2 + 1)) GEN(D + 1);
                    if (Z(S1 + 2) && IS_XMM(src2) && Z(S2 + 2)) GEN(D + 2);
                    if (Z(S1 + 3) && IS_XMM(src2) && Z(S2 + 3)) GEN(D + 3);
                    break;
                case 0x6: case 0x35: case 0x39: case 0x3d: case 0x41: case 0x45: case 0x49: case 0x4d: case 0x52:
                case 0x79: case 0x133: case 0x138: case 0x144: case 0x166: case 0x270: case 0x2a1:
                    KILL(D + 1); KILL(D);
                    break;
                case 0x7: case 0x36: case 0x3a: case 0x3e: case 0x42: case 0x46: case 0x4a: case 0x4e: case 0x53:
                case 0x7a: case 0x134: case 0x139: case 0x167: case 0x271: case 0x2a2:
                    KILL(D);
                    break;
                case 0xb: case 0xd: case 0x164: case 0x1d3: case 0x2e2: case 0x2e4: case 0x347: case 0x3a7:
                    KILL4();
                    if ((Z(S1 + 3) && Z(S1 + 2)) || (IS_XMM(src2) && Z(S2 + 3) && Z(S2 + 2))) { GEN(D + 3); GEN(D + 2); }
                    if ((Z(S1 + 1) && Z(S1)) || (IS_XMM(src2) && Z(S2 + 1) && Z(S2))) { GEN(D + 1); GEN(D); }
                    break;
                case 0x5a: case 0x62: case 0x2f3: case 0x2fb: case 0x474:
                    KILL4();
                    if (IS_XMM(src1) && Z(S1 + 1)) { GEN(D + 3); GEN(D + 2); }
                    break;
                case 0x5b: case 0x61: case 0x6c: case 0x10d: case 0x13d: case 0x142: case 0x143: case 0x15f:
                case 0x23e: case 0x23f: case 0x240: case 0x249: case 0x26f: case 0x295: case 0x2f4: case 0x2fa:
                case 0x305: case 0x317: case 0x327: case 0x32a: case 0x32b: case 0x339: case 0x345: case 0x34d:
                case 0x34e: case 0x34f: case 0x3d0: case 0x3d8:
                    KILL4();
                    if (IS_XMM(src1)) {
                        if (Z(S1 + 3)) GEN(D + 3);
                        if (Z(S1 + 2)) GEN(D + 2);
                        if (Z(S1 + 1)) GEN(D + 1);
                        if (Z(S1)) GEN(D);
                    }
                    // falls through
                case 0x13c: case 0x15e: case 0x26e: case 0x294: case 0x326: case 0x344: case 0x3cf: case 0x3d7:
                    KILL4();
                    if (IS_XMM(src1)) {
                        if (Z(S1 + 3) && Z(S1 + 2)) { GEN(D + 3); GEN(D + 2); }
                        if (Z(S1 + 1) && Z(S1)) { GEN(D + 1); GEN(D); }
                    }
                    if (s1zero && SIZE(dst) <= 0x10)
                        TO_XOR();
                    break;
                case 0x5c: case 0x5e: case 0x6a:
                    BODY_7();
                    break;
                case 0x68: case 0x296: case 0x417: case 0x41a:
                    KILL(D + 1); KILL(D);
                    // falls through
                case 0x65: case 0x202: case 0x219: case 0x297: case 0x414: case 0x418: case 0x419: case 0x41b:
                    KILL(D);
                    if (tls_850->flags_398 & 0x40) { KILL4(); } else if ((dst->type.bits & 0x1f000) != 0x5000) {
                        KILL4();
                    } else if (!LgoCheckNConvertToPackedOperation(t, in, gen, kill, &dstNext) && s1 != d) {
                        if (!tls_850->field_364 || !IS_XMM(src1)) {
                            LgoAddTuples(info, t);
                            if (SIZE(dst) == 8) {
                                GEN(D + 3); GEN(D + 2);
                            } else {
                                GEN(D + 3); GEN(D + 2); GEN(D + 1);
                            }
                        } else {
                            KILL4();
                            if (SIZE(dst) == 8) {
                                if (Z(S1 + 3)) GEN(D + 3);
                                if (Z(S1 + 2)) GEN(D + 2);
                            } else {
                                if (Z(S1 + 3)) GEN(D + 3);
                                if (Z(S1 + 2)) GEN(D + 2);
                                if (Z(S1 + 1)) GEN(D + 1);
                            }
                        }
                    }
                    break;
                case 0x66: case 0x415:
                    KILL(D + 1); KILL(D);
                    // falls through
                case 0x67: case 0x416:
                    KILL(D);
                    if (tls_850->flags_398 & 0x40) { KILL4(); } else if ((dst->type.bits & 0x1f000) != 0x5000)
                        KILL4();
                    else
                        LgoCheckNConvertToPackedOperation(t, in, gen, kill, &dstNext);
                    break;
                case 0x13e: case 0x328:
                    if (SIZE(src1) == 4) {
                        GEN(D + 3); GEN(D + 2); GEN(D + 1); KILL(D);
                        NARROW_DST(dst, g_103fa2c0);
                        if (s1zero) TO_XOR();
                    } else if (s1 == d && Z(S1 + 3) && Z(S1 + 2) && !dstNext) {
                        Tuple::Remove(t, 0);
                    } else {
                        BODY_18();
                    }
                    break;
                case 0x13f: case 0x25f: case 0x260: case 0x261: case 0x262: case 0x263: case 0x264: case 0x265:
                case 0x266: case 0x267: case 0x268: case 0x269: case 0x26a: case 0x329: case 0x394: case 0x395:
                case 0x396: case 0x397: case 0x398: case 0x399: case 0x39a: case 0x39b: case 0x39c: case 0x39d:
                case 0x39e: case 0x39f:
                    KILL4();
                    if (SIZE(dst) < 0x20) {
                        if (s1zero || (IS_XMM(src1) && Z(S1 + 1) && Z(S1)))
                            TO_XOR();
                    }
                    break;
                case 0x145: case 0x146: case 0x147:
                    KILL(D + 3); KILL(D + 2);
                    break;
                case 0x148: case 0x149: case 0x332: case 0x334:
                    KILL(D + 1); KILL(D);
                    if (s1zero) { GEN(D + 1); GEN(D); }
                    break;
                case 0x151: case 0x33c:
                    if (s1 == d && Z(S1 + 3) && Z(S1 + 2) && !dstNext) {
                        Tuple::Remove(t, 0);
                    } else {
                        BODY_18();
                    }
                    break;
                case 0x152:
                    BODY_18();
                    break;
                case 0x154: case 0x33e:
                    KILL(D + 1); KILL(D);
                    if (IS_XMM(src1)) {
                        if (Z(S1 + 1)) GEN(D + 1);
                        if (Z(S1)) GEN(D);
                        if (Z(D + 3) && Z(D + 2) && Z(S1 + 3) && Z(S1 + 2))
                            LgoMakeFullRegMov(t);
                    } else {
                        GEN(D + 3); GEN(D + 2);
                        if (SIZE(t->dst) < 0x10)
                            NARROW_DST(t->dst, g_103fa2bc);
                    }
                    if (s1zero) TO_XOR();
                    break;
                case 0x156: case 0x157: case 0x340: case 0x341:
                    KILL4();
                    if (SIZE(dst) < 0x20) {
                        if (s1zero || (IS_XMM(src1) && Z(S1 + 3) && Z(S1 + 2) && Z(S1 + 1) && Z(S1)))
                            TO_XOR();
                    }
                    break;
                case 0x159: case 0x342:
                    KILL(D);
                    if (IS_XMM(src1)) {
                        if (Z(S1)) GEN(D);
                        if (Z(D + 3) && Z(D + 2) && Z(D + 1) && Z(S1 + 3) && Z(S1 + 2) && Z(S1 + 1))
                            LgoMakeFullRegMov(t);
                    } else {
                        GEN(D + 3); GEN(D + 2); GEN(D + 1);
                        if (SIZE(t->dst) < 0x10)
                            NARROW_DST(t->dst, g_103fa2b8);
                    }
                    if (s1zero) TO_XOR();
                    break;
                case 0x1ff: case 0x2b6: case 0x2b7: case 0x3cc: case 0x3e8: case 0x3e9:
                    KILL4();
                    if (s1 == s2 && s1 == d)
                        TO_XOR();
                    break;
                case 0x2d8: case 0x30b: case 0x320: case 0x324: case 0x349: case 0x3d1: case 0x3de: case 0x3ee:
                case 0x3f2: case 0x3f6: case 0x3fa: case 0x3fe: case 0x402: case 0x406: case 0x40a:
                    KILL(D + 3); KILL(D + 2);
                    if (Z(S1 + 3)) GEN(D + 3);
                    if (Z(S1 + 2)) GEN(D + 2);
                    KILL(D + 1); KILL(D);
                    break;
                case 0x2d9: case 0x30c: case 0x321: case 0x325: case 0x34a: case 0x3d2: case 0x3df: case 0x3ef:
                case 0x3f3: case 0x3f7: case 0x3fb: case 0x3ff: case 0x403: case 0x407: case 0x40b:
                    KILL(D + 3); KILL(D + 2); KILL(D + 1);
                    if (Z(S1 + 3)) GEN(D + 3);
                    if (Z(S1 + 2)) GEN(D + 2);
                    if (Z(S1 + 1)) GEN(D + 1);
                    KILL(D);
                    break;
                case 0x2f5: case 0x2f7: case 0x303: case 0x475:
                    if (SIZE(t->src) < 0x20) {
                        BODY_7();
                    } else {
                        KILL4();
                    }
                    break;
                case 0x32c:
                    KILL(D + 3); KILL(D + 2);
                    if (Z(S1 + 3)) GEN(D + 3);
                    if (Z(S1 + 2)) GEN(D + 2);
                    KILL(D + 1); KILL(D);
                    break;
                case 0x32e: case 0x330: case 0x331:
                    KILL(D + 1); KILL(D);
                    if (Z(S1 + 1)) GEN(D + 1);
                    if (Z(S1)) GEN(D);
                    KILL(D + 3); KILL(D + 2);
                    break;
                case 0x333: case 0x335: case 0x33f:
                    KILL4();
                    if (Z(S1 + 3)) GEN(D + 3);
                    if (Z(S1 + 2)) GEN(D + 2);
                    if (IS_XMM(src2)) {
                        if (Z(S2 + 1)) GEN(D + 1);
                        if (Z(S2)) GEN(D);
                        if (Z(S1 + 3) && Z(S1 + 2) && Z(S2 + 3) && Z(S2 + 2)) {
                            LgoMakeFullRegMov(t);
                            GEN(D + 3); GEN(D + 2);
                        }
                    }
                    if (s2zero) { GEN(D + 1); GEN(D); }
                    break;
                case 0x343:
                    KILL4();
                    if (Z(S1 + 3)) GEN(D + 3);
                    if (Z(S1 + 2)) GEN(D + 2);
                    if (Z(S1 + 1)) GEN(D + 1);
                    if (Z(S2)) GEN(D);
                    if (Z(S1 + 3) && Z(S1 + 2) && Z(S1 + 1) && Z(S2 + 3) && Z(S2 + 2) && Z(S2 + 1)) {
                        LgoMakeFullRegMov(t);
                        GEN(D + 3); GEN(D + 2); GEN(D + 1);
                    }
                    break;
                case 0x3ea:
                    FbvSetAll(gen, 0x40);
                    break;
                case 0x41e: case 0x422: case 0x424: case 0x426: case 0x42a: case 0x42e: case 0x43c: case 0x43d:
                case 0x43e: case 0x43f: case 0x440: case 0x441: case 0x446: case 0x447:
                    KILL4();
                    if (Z(S1) && IS_XMM(src2) && Z(S2) && IS_XMM(src3) && Z(S3)) GEN(D);
                    if (Z(S1 + 1) && IS_XMM(src2) && Z(S2 + 1) && IS_XMM(src3) && Z(S3 + 1)) GEN(D + 1);
                    if (Z(S1 + 2) && IS_XMM(src2) && Z(S2 + 2) && IS_XMM(src3) && Z(S3 + 2)) GEN(D + 2);
                    if (Z(S1 + 3) && IS_XMM(src2) && Z(S2 + 3) && IS_XMM(src3) && Z(S3 + 3)) GEN(D + 3);
                    break;
                case 0x41f: case 0x423: case 0x425: case 0x427: case 0x42b: case 0x42f: case 0x442: case 0x443:
                case 0x444: case 0x445:
                    KILL4();
                    if (Z(S1 + 3) && Z(S1 + 2) && IS_XMM(src2) && Z(S2 + 3) && Z(S2 + 2) &&
                        IS_XMM(src3) && Z(S3 + 3) && Z(S3 + 2)) { GEN(D + 3); GEN(D + 2); }
                    if (Z(S1 + 1) && Z(S1) && IS_XMM(src2) && Z(S2 + 1) && Z(S2) &&
                        IS_XMM(src3) && Z(S3 + 1) && Z(S3)) { GEN(D + 1); GEN(D); }
                    break;
                case 0x420: case 0x428: case 0x42c: case 0x430:
                    KILL(D);
                    GEN(D + 3); GEN(D + 2); GEN(D + 1);
                    if (Z(S1) && IS_XMM(src2) && Z(S2) && IS_XMM(src3) && Z(S3)) GEN(D);
                    break;
                case 0x421: case 0x429: case 0x42d: case 0x431:
                    KILL(D + 1); KILL(D);
                    GEN(D + 3); GEN(D + 2);
                    if (Z(S1 + 1) && Z(S1) && IS_XMM(src2) && Z(S2 + 1) && Z(S2) &&
                        IS_XMM(src3) && Z(S3 + 1) && Z(S3)) { GEN(D + 1); GEN(D); }
                    break;
                case 0x432: case 0x433: case 0x434: case 0x435: case 0x436: case 0x437: case 0x438: case 0x439:
                case 0x43a: case 0x43b:
                    KILL4();
                    break;
                case 0x448: case 0x449: case 0x44a: case 0x44c: case 0x44d: case 0x44e: case 0x450: case 0x451:
                case 0x452: case 0x454: case 0x455: case 0x456: case 0x45c: case 0x45d: case 0x45f: case 0x462:
                case 0x463: case 0x468: case 0x469:
                    if (IS_XMM(src1)) {
                        if (Z(S1 + 3)) GEN(D + 3);
                        if (Z(S1 + 2)) GEN(D + 2);
                        if (Z(S1 + 1)) GEN(D + 1);
                        if (Z(S1)) GEN(D);
                    }
                    // falls through
                case 0x44b: case 0x44f: case 0x453: case 0x457: case 0x45e: case 0x460: case 0x461: case 0x464:
                case 0x466: case 0x467: case 0x46a:
                    KILL4();
                    if (IS_XMM(src1)) {
                        if (Z(S1 + 3) && Z(S1 + 2)) { GEN(D + 3); GEN(D + 2); }
                        if (Z(S1 + 1) && Z(S1)) { GEN(D + 1); GEN(D); }
                    }
                    break;
                case 0x458: case 0x459:
                    KILL4();
                    if (IS_XMM(src1)) {
                        if (Z(S1 + 3)) GEN(D + 3);
                        if (Z(S1 + 2)) GEN(D + 2);
                        if (Z(S1 + 1)) GEN(D + 1);
                        if (Z(S1)) GEN(D);
                    }
                    break;
                case 0x45a:
                    KILL(D);
                    if (IS_XMM(src1) && Z(S1)) GEN(D);
                    break;
                case 0x45b:
                    KILL(D + 1); KILL(D);
                    if (IS_XMM(src1)) {
                        if (Z(S1 + 1)) GEN(D + 1);
                        if (Z(S1)) GEN(D);
                    }
                    break;
                default:
                    if (t->get_opcode() && t->get_opcode() < 0x4f5 && (Opcode_dope[t->opcode] & 0x8000000000i64)) {
                        if (Opcode_dope[t->opcode] & 0x10000000) {
                            if (SMALL_VECTOR()) {
                                KILL4();
                                if (IS_XMM(src3)) {
                                    if (Z(S1 + 3) && Z(S1 + 2) && Z(S2 + 3) && Z(S2 + 2) && Z(S3 + 3) && Z(S3 + 2)) {
                                        GEN(D + 3); GEN(D + 2);
                                    }
                                    if (Z(S1 + 1) && Z(S1) && Z(S2 + 1) && Z(S2) && Z(S3 + 1) && Z(S3)) {
                                        GEN(D + 1); GEN(D);
                                    }
                                }
                            } else {
                                KILL4();
                                if (IS_XMM(src3)) {
                                    if (Z(S1) && Z(S2) && Z(S3)) GEN(D);
                                    if (Z(S1 + 1) && Z(S2 + 1) && Z(S3 + 1)) GEN(D + 1);
                                    if (Z(S1 + 2) && Z(S2 + 2) && Z(S3 + 2)) GEN(D + 2);
                                    if (Z(S1 + 3) && Z(S2 + 3) && Z(S3 + 3)) GEN(D + 3);
                                }
                            }
                        } else if (SMALL_VECTOR()) {
                            KILL(D + 1); KILL(D);
                        } else {
                            KILL(D);
                        }
                    } else {
                        KILL4();
                    }
                    break;
                }
            } else if (dst->kind == 0xa) {
                tagSBVNEXTPOS pos;
                for (unsigned long r = SbvNextEx(dst->regs, &pos); r != (unsigned long)-1; ) {
                    if ((r >= 0x70 && r <= 0x7f) || (r >= 0x90 && r <= 0x15f)) {
                        unsigned x = XMM_INDEX(&tls_113f4[r]) * 4;
                        SetBitInline(kill, x + 3);
                        SetBitInline(kill, x + 2);
                        SetBitInline(kill, x + 1);
                        SetBitInline(kill, x);
                        info->hasXmmDef = 1;
                    }
                SBVNEXT(r, pos)
}
            }
            CopyFbv(tmp, in);
            MinusFbv(tmp, kill);
            OrFbv(tmp, gen);
            CopyFbv(in, tmp);
        }
    }

    FreeFbv(tmp);
    FreeFbv(gen);
    FreeFbv(kill);
}
