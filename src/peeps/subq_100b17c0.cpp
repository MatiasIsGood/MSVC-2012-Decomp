// build: ltcg
// Extra compare peephole: folds a compare of a register against a constant into
// the condition code of the instruction that set the flags, then rewrites the
// branch (or other flag user) that consumed them.
#include <stddef.h>

struct tagSYM;
struct tagBLOCK;
struct tagREGION;
struct tagFUNC;

class Tuple;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

// The SSA use record of one definition, at tls_114cc: 12 bytes per definition.
struct SsaDefUses {
    unsigned count;                 // 0x00
    void *list;                     // 0x04
    unsigned field_8;               // 0x08
};

struct tagSYM {
    int field_0;                    // 0x00
    int field_4;                    // 0x04
    union {
        int field_8;
        struct {
            unsigned char opcode;   // 0x08
            unsigned char field_9;
            unsigned char field_a;
            unsigned char field_b;
        };
    };
    union {
        tagSYM *field_c;            // 0x0c
        unsigned char byte_c;
    };
    int field_10;                   // 0x10
    int field_14;                   // 0x14
    Tuple *def;                     // 0x18 the instruction that defines this symbol
    int field_1c;                   // 0x1c
    int number;                     // 0x20 register number
    int field_24;                   // 0x24
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    int field_30;                   // 0x30
    int field_34;                   // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c
    int field_40;                   // 0x40
    int field_44;                   // 0x44
};

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14 SSA definition number, low bits are flags
    union {
        Tuple *prev;                // 0x18
        Tuple *ud_link;
    };
    union {
        tagBLOCK *block;            // 0x1c
        unsigned operandFlags;
        tagREGION *region;
    };
    unsigned short line;            // 0x20
    union {
        unsigned short field_22;
        unsigned short symbolTag;
    };
    union {
        int field_24;
        tagSYM *sym;                // 0x24
        unsigned short rangeNumber;
    };
    union {
        int field_28;
        tagSYM *reg;                // 0x28
    };
    union {
        int field_2c;
        tagSYM *indirectSym;        // 0x2c
        Tuple *parameters;
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c
    int field_40;                   // 0x40
    int field_44;                   // 0x44

    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall RemoveDst(Tuple *t, Tuple *dst);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    void set_ssa_DefNo(unsigned value);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *a);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a,
                                        Tuple *b, Tuple *c, void (__fastcall *fn)(Tuple *, Tuple *),
                                        Tuple *extra);
    static Tuple *__fastcall MakeExcept(unsigned long code, TupleType type);
    static Tuple *__fastcall FindDef(Tuple *t, Tuple *leaf, Tuple **out);
    static Tuple *__fastcall FindDefSym(Tuple *t, tagSYM *sym, Tuple **out);
    static Tuple *__fastcall FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *__fastcall FindDstSym(Tuple *t, tagSYM *sym);
    static Tuple *__fastcall FindSrcRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *__fastcall FindDstRegInterf(Tuple *t, tagSYM *sym);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static int __fastcall HasBranchLabel(Tuple *t);
    static void __fastcall InvertCBranchCondCode(Tuple *t);
};

int __fastcall LoTupMayTrashCC(Tuple *t);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
unsigned long __fastcall MapOpcode(unsigned long op);
unsigned char __fastcall CCPTupCondcode(Tuple *t);
void __fastcall CCPChangeCC(Tuple *t, unsigned char cc);
int __fastcall PpIsTwoDTwoU(Tuple *t);
Tuple *__fastcall PpTestFold(Tuple *t, Tuple *next);
void __fastcall PogoTupCondToUncondBranch(Tuple *t, int flag);
void __fastcall FgRemoveBranch(Tuple *t);
void __fastcall PogoFixCBranch(Tuple *t, unsigned char cc);
void __fastcall PpSsaTupRemove(Tuple *t);
void __fastcall PpSsaTupReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);

extern int tls_index;
extern int FWvmSafe;
extern const unsigned long RegAttrib[];
extern const unsigned char TupCCInverse[];
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) unsigned char *tls_113f4;
extern __declspec(thread) char *tls_114cc;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_dd28;
extern __declspec(thread) char *tls_850;

// The flags register symbol, and the register-symbol set it belongs to.
static __forceinline tagSYM *FlagsSym()
{
    return (tagSYM *)(tls_113f4 + 0x89e4);
}

// A leaf that names a physical register.
static __forceinline int IsPhysReg(Tuple *leaf)
{
    return leaf->kind == 1 && leaf->reg != 0 && leaf->reg->opcode == 1
        && (RegAttrib[leaf->reg->number] & 4) != 0;
}

// The leaf is a register or memory operand the allocator may look at.
static __forceinline int IsRegOrMemLeaf(Tuple *leaf)
{
    return ((1 << leaf->kind) & 6) != 0 || ((1 << leaf->kind) & 0x60) != 0;
}

// The SSA use count of the definition the tuple carries is at most one.
static __forceinline int SsaUseCountAtMostOne(Tuple *t)
{
    return ((SsaDefUses *)tls_114cc)[t->field_14 >> 2].count <= 1;
}

// A leaf usable by the register interference checks: a register or memory
// operand, not a physical register, with a definition and a single use.
static __forceinline int UsableLeaf(Tuple *leaf)
{
    if (!IsRegOrMemLeaf(leaf))
        return 0;
    if (IsPhysReg(leaf))
        return 0;
    if (leaf->prev == 0)
        return 0;
    return SsaUseCountAtMostOne(leaf);
}

// @ 0x100b17c0 open 84% layout: profile-split block order and 619 cold bytes; the whole body is reconstructed
Tuple *__fastcall PpExtraCompare(Tuple *t, tagSYM **pend, int a, int b, int *out)
{
    Tuple *next = t->next;
    Tuple *tsrc;
    Tuple *def;
    Tuple *defdst = 0;
    Tuple *sdst = 0;
    Tuple *cmpval = 0;
    Tuple *flagsrc = 0;
    Tuple *src2 = 0;
    Tuple *src30 = 0;
    Tuple *src34 = 0;
    Tuple *keepSrc = 0;
    Tuple *constTup = 0;
    int haveTemp = 0;
    int intConst = 0;
    unsigned char cc = 0;

    *out = 0;
    if (tls_dcf4 == 0 || FWvmSafe != 0)
        return next;

    tsrc = t->src;
    if (((1 << tsrc->kind) & 6) == 0)
        return next;
    if (LoTupMayTrashCC(t) != 0)
        return next;

    // Classify the constant the compare tests: zero, or a power of two.
    if (tsrc->next->kind == 7) {
        __int64 v = *(__int64 *)((char *)tsrc->next + 0x28);
        intConst = 1;
        if (v > 0) {
            if ((v & (v - 1)) == 0)
                cc = 1;
        } else if (v == 0) {
            constTup = (Tuple *)1;
        }
    }
    if (b != 0 && (intConst == 0 || cc != 0))
        return next;

    // Walk back to the instruction that set the flags, or defined the source.
    def = t->prev;
    for (;;) {
        int k = def->kind;
        if (k == 0x1a || k == 0x19)
            break;
        if (k == 0x14) {
            if (def->opcode == 0x58f)
                break;
        } else if (k == 0x15) {
            if (def->opcode == 0x555)
                break;
        }
        if ((def->flags & 1) == 0) {
            def = def->prev;
            continue;
        }
        if (LoTupMayTrashCC(def) != 0)
            return next;
        defdst = Tuple::FindDstRegInterf(def, FlagsSym());
        if (defdst != 0)
            break;
        int stop = 0;
        if (!haveTemp) {
            sdst = Tuple::FindDstSym(def, tsrc->sym);
            if (sdst != 0) {
                if (def->opcode == 0x13b
                    && (Tuple::CmpLeafs(sdst, tsrc) == 0 || Tuple::CmpLeafs(def->src, tsrc) == 0)) {
                    haveTemp = 1;
                    cmpval = def->src;
                } else {
                    stop = 1;
                }
            }
        }
        if (!stop) {
            if (tls_dcf4 == 0 || FWvmSafe != 0) {
                stop = 1;
            } else {
                src30 = 0;
                src34 = 0;
                src2 = cmpval != 0 ? cmpval : tsrc;
                if (src2->kind == 6) {
                    src30 = src2->src;
                    src34 = src2->dst;
                }
                flagsrc = def->dst;
                int partial = 0;
                while (flagsrc != 0) {
                    if (ItfPartialInterf(flagsrc, src2) != 0) { partial = 1; break; }
                    if (src30 != 0 && ItfPartialInterf(flagsrc, src30) != 0) { partial = 1; break; }
                    if (src34 != 0 && ItfPartialInterf(flagsrc, src34) != 0) { partial = 1; break; }
                    flagsrc = flagsrc->next;
                }
                if (partial)
                    stop = 1;
                else if (Tuple::FindSrcRegInterf(def, FlagsSym()) != 0)
                    stop = 1;
            }
        }
        if (stop)
            break;
        def = def->prev;
    }

    // The opcode of the flag-setting instruction decides the fold.
    unsigned long op = (unsigned long)def->opcode;
    if (op >= 0x13
        && (op <= 0x15 || op == 0x126 || op == 0x4eb || op == 0x4ee || op == 0x51b))
        return next;

    int noConst = 0;                // go on at the "no constant" path
    int op160 = 0;                  // go on at the 0x160 case
    if (op == 0x121 || op == 0x4ea || op == 0x4ed) {
        if (b != 0)
            return next;
        cc = 0;
        noConst = 1;
    } else if (!intConst) {
        return next;
    } else if (*(__int64 *)((char *)t->src->next + 0x28) != 0 && cc == 0) {
        return next;
    }
    if (!noConst) {
        if (defdst != 0) {
            // A flag definition was found: the compare folds only on a mov.
            if (cc == 0)
                noConst = 1;
            else if (def->opcode != 0xa || Tuple::CmpLeafs(tsrc->next, def->src->next) != 0)
                return next;
            else if (b != 0)
                return 0;
        } else if (op < 0x276 || op > 0x285) {
            if (b != 0)
                op160 = 1;
            else
                return next;
        } else if (cc == 0) {
            noConst = 1;
        } else {
            return next;
        }
    }

    if (op160) {
        if (op != 0x160)
            return next;
        if (constTup == 0)
            return next;
        Tuple *leaf = def->src;
        cmpval = leaf;
        if (!IsRegOrMemLeaf(leaf))
            return next;
        if (IsPhysReg(leaf))
            return next;
        if (leaf->prev == 0)
            return next;
        Tuple *p = leaf->prev;
        if (p == 0)
            return next;
        if ((p->field_14 & 3) != 2)
            return next;
        haveTemp = 1;
        keepSrc = p->prev;
        if (!UsableLeaf(keepSrc->dst))
            return next;
        if (keepSrc->opcode < 0x276 || keepSrc->opcode > 0x285)
            return next;
        def = keepSrc;
        if (cc != 0)
            return next;
        noConst = 1;
    }

    if (noConst) {
        if (haveTemp) {
            unsigned long o2 = (unsigned long)def->opcode;
            Tuple *other = (o2 == 0x121 || o2 == 0x4ea || o2 == 0x4ed) ? def->dst->next : def->dst;
            if (Tuple::CmpLeafs(cmpval, other) != 0)
                return next;
        } else {
            unsigned long o2 = (unsigned long)def->opcode;
            int direct = o2 == 0x126 || o2 == 0x2b2 || o2 == 0x4eb || o2 == 0x4ee;
            sdst = direct ? def->dst : Tuple::FindDstSym(def, tsrc->sym);
            if (Tuple::CmpLeafs(sdst, tsrc) != 0 && !direct)
                return next;
        }
    }

    // Find the branch that consumes the flags.
    Tuple *br = t->next;
    while (br->kind != 0x1a) {
        if ((br->flags & 1) != 0 && Tuple::FindSrcSym(br, t->dst->sym) != 0)
            break;
        br = br->next;
    }
    if (br->kind == 0x1a)
        return next;
    if (br->opcode == 0x10a || br->opcode == 0x10b)
        return next;
    if (cc != 0) {
        // A power-of-two compare: only a two-way branch can be folded.
        if (br->opcode != 0xff)
            return next;
        unsigned char brcc = br->condition & 0x1f;
        if (brcc != 1 && brcc != 2)
            return next;
        if (b != 0)
            return next;
        *out = 1;
        Tuple::InvertCBranchCondCode(br);
        if (tls_1073c != 0)
            PogoFixCBranch(br, TupCCInverse[br->condition & 0x1f]);
    }
    flagsrc = Tuple::FindSrcRegInterf(br, FlagsSym());
    cc = CCPTupCondcode(br);

    // Dispatch on the opcode of the flag-setting instruction.  act: 0 return,
    // 1 apply, 2 apply after the condition code was already changed.
    int act = 0;
    int wantDefault = 0;
    int wantChecked = 0;
    int doCC12 = 0;
    int do217 = 0;
    if (op > 0x203) {
        if (op <= 0x28a) {
            if (op == 0x28a || op == 0x21a)
                wantChecked = 1;
            else if (op < 0x215)
                wantDefault = 1;
            else if (op <= 0x216)
                return next;
            else
                do217 = 1;
        } else if (op == 0x28b) {
            return next;
        } else if (op == 0x2a4 || op == 0x2b5) {
            act = 1;
        } else if (op == 0x4ea || op == 0x4ed) {
            doCC12 = 1;
        } else {
            wantDefault = 1;
        }
    } else if (op == 0x203) {
        return next;
    } else if (op > 0xf6) {
        if (op < 0x10a)
            wantDefault = 1;
        else if (op <= 0x10b)
            return next;
        else if (op == 0x121)
            doCC12 = 1;
        else if (op == 0x16d)
            act = 1;
        else if (op == 0x163 || op == 0x200)
            return next;
        else
            wantDefault = 1;
    } else if (op >= 0xf3) {
        return next;
    } else if (op == 0xa) {
        if (cc == 0)
            return next;
        *out = 1;
        CCPChangeCC(br, cc);
        act = 2;
    } else if (op <= 0xe || op == 0x11) {
        wantDefault = 1;
    } else if (op <= 0x10 || (op >= 0x12 && op <= 0x15) || op == 0x18 || op == 0x76) {
        return next;
    } else {
        wantDefault = 1;
    }

    // 0x275..0x285: the compare is against a register or memory operand.
    if (do217 && op > 0x285) {
        if (op == 0x288)
            wantChecked = 1;
        else if (op == 0x289)
            return next;
        else
            wantDefault = 1;
        do217 = 0;
    }

    if (doCC12) {
        if (cc != 1 && cc != 2)
            return next;
        if (a == 0 || b != 0)
            return next;
        Tuple *found = Tuple::FindDef(def, def->src->next->next, 0);
        if (found->opcode != 0x13b)
            return next;
        keepSrc = flagsrc->sym->def;
        if (Tuple::CmpLeafs(keepSrc->src->next, found->src) != 0)
            return next;
        if (keepSrc->src->next->kind == 2 && (keepSrc->src->next->sym->field_9 & 2) != 0)
            return next;
        Tuple *d = Tuple::FindDefSym(keepSrc, keepSrc->src->sym, 0);
        if (Tuple::CmpLeafs(def->dst->next, d->src) != 0)
            return next;
        act = 1;
    }

    if (do217) {
        if (a == 0)
            return next;
        if (b == 0) {
            Tuple *leaf = def->src;
            if (((1 << leaf->kind) & 6) == 0)
                return next;
            constTup = leaf;
            if (haveTemp)
                return next;
            if (leaf->sym->def == 0)
                return next;
        } else {
            if (haveTemp && (keepSrc == 0 || !UsableLeaf(keepSrc->dst)))
                return next;
            if (!UsableLeaf(def->dst))
                return next;
            Tuple *leaf2 = def->src;
            constTup = leaf2;
            if (!UsableLeaf(leaf2))
                return next;
        }
        // The compare is against a register or memory operand.
        Tuple *leaf = def->dst;
        if (((1 << leaf->kind) & 6) == 0)
            return next;
        tagSYM *s = leaf->sym;
        if (s->opcode != 3)
            return next;
        if (s->def != 0)
            return next;
        if (b == 0 && (s->field_c->field_40 != 1 || s->field_c->field_44 != 1))
            return next;
        if (cc != 1 && cc != 2)
            return next;
        unsigned char inv = CCPTupCondcode(def);
        if (cc == 1)
            inv = TupCCInverse[inv];
        Tuple *blk;
        if (b == 0) {
            blk = constTup->sym->def;
            if (def->src->next != 0)
                return next;
            *out = 1;
            Tuple::Remove(def, 0);
        } else {
            Tuple *p = def->src->prev;
            if (p == 0)
                return next;
            if ((p->field_14 & 3) != 2)
                return next;
            blk = p->prev;
            if (def->src->next != 0)
                return next;
            *out = 1;
        }
        defdst = Tuple::FindDstRegInterf(blk, FlagsSym());
        sdst = 0;
        cc = inv;
        act = 1;
    }

    if (wantChecked) {
        Tuple *leaf = t->src->next;
        if (leaf->kind != 7)
            return next;
        if (leaf->field_28 <= 0 || leaf->field_28 >= 0x20)
            return next;
        if (leaf->field_28 != 1 && *(unsigned short *)(tls_850 + 0x35c) != 1)
            return next;
        wantDefault = 1;
    }

    if (wantDefault) {
        // The flags live in a register that has to be a subrange of the
        // destination register, or the branch is decided already.
        if (b != 0)
            return next;
        tagSYM *fr = flagsrc->reg;
        if (fr->number >= 0x162) {
            if (fr->number <= 0x163)
                return next;
            if (fr->number == 0x164) {
                cc = (unsigned char)((cc != 3) + 0xb);
                act = 1;
            }
        }
        if (act == 0) {
            int decided;
            if (fr == (tagSYM *)(tls_113f4 + 0x8d68))
                decided = 1;
            else if (fr->field_28 < *(int *)(tls_113f4 + 0x8d8c) + *(int *)(tls_113f4 + 0x8d90))
                decided = 0;
            else if (*(int *)(tls_113f4 + 0x8d90) < fr->field_24 + fr->field_28)
                decided = 1;
            else
                decided = 0;
            if (!decided) {
                tagSYM *dreg = defdst->reg;
                if (dreg->field_28 > fr->field_28)
                    return next;
                if (dreg->field_24 + dreg->field_28 < fr->field_24 + fr->field_28)
                    return next;
                act = 1;
            } else if (cc == 7) {
                // The flag user is not a branch at all: drop it.
                if (br->kind != 0x11)
                    return next;
                if (!Tuple::HasBranchLabel(br))
                    return next;
                if (br == next)
                    next = br->next;
                if (tls_1073c != 0)
                    PogoTupCondToUncondBranch(br, 0);
                *pend = 0;
                FgRemoveBranch(br);
                return next;
            } else if (cc == 8) {
                cc = 2;
                act = 1;
            } else if (cc == 9) {
                cc = 1;
                act = 1;
            } else {
                // Turn the conditional branch into an unconditional one.
                if (br->kind != 0x11)
                    return next;
                if (!Tuple::HasBranchLabel(br))
                    return next;
                Tuple *target = *(Tuple **)((char *)br->src->sym + 0x37);
                if (tls_1073c != 0)
                    PogoTupCondToUncondBranch(br, 1);
                FgRemoveBranch(br);
                Tuple::MakeBranch(0x103, 0, target, 0, 0, Tuple::InsertBefore, br->next);
                *pend = 0;
                return next;
            }
        }
    }

    if (act == 0)
        return next;
    if (act != 2) {
        if (cc == 0)
            return next;
        *out = 1;
        CCPChangeCC(br, cc);
    }

    if (b != 0) {
        // SSA form: rewrite the source of the flag user and drop the compare.
        Tuple *copy = Tuple::Copy(defdst, MEMPOOL_DEFAULT);
        copy->field_14 &= ~3;
        copy->set_ssa_DefNo(0);
        copy->prev = defdst;
        PpSsaTupReplaceSrc(br, flagsrc, copy);
        if (tls_dd28 != 0)
            defdst->sym->def = def;
        PpSsaTupRemove(t);
    } else {
        defdst->sym = flagsrc->sym;
        *pend = flagsrc->sym;
        if (tls_dd28 != 0)
            defdst->sym->def = def;
        Tuple::Remove(t, 0);
    }

    if (!haveTemp && a != 0 && b == 0 && sdst != 0 && PpIsTwoDTwoU(sdst) != 0) {
        int done = 0;
        if (sdst->kind == 1 && sdst->reg != 0 && sdst->reg->opcode == 1) {
            sdst->sym = sdst->reg;
            done = 1;
        }
        if (!done) {
            if (def->opcode == 0xa && sdst->next == defdst && defdst->next == 0) {
                Tuple::RemoveDst(def, sdst);
            } else if (((1 << sdst->kind) & 6) != 0 && sdst->sym->def != 0) {
                Tuple *e = Tuple::MakeExcept(0x577, sdst->type);
                Tuple::AppendSrc(e, sdst);
                Tuple::InsertAfter(def, e);
                e->flags |= 0x10;
            }
        }
    }

    if (def->opcode != 0xa)
        return next;
    if (def->dst != defdst)
        return next;
    if (defdst->next != 0)
        return next;
    if (b != 0)
        return next;
    def->opcode = (int)MapOpcode(0x2a4);
    if (tls_1073c == 1)
        return next;
    return PpTestFold(def, next);
}



