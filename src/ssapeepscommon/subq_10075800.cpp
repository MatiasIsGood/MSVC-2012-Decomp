// SSA peephole: retargets an add-immediate onto the operand that feeds it.
// Reconstructed from the disassembly of 0x10075800 in ssapeepscommon.obj.

class Tuple;

struct TupleType {
    unsigned bits;                                  // 0x10: low 12 bits are the operand size
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

struct tagSYM {
    void *field_0;                                  // 0x00
    char pad_4[4];
    unsigned char kind;                            // 0x08
    char pad_9[3];
    unsigned field_c;                               // 0x0c
    char pad_10[0x10];
    unsigned number;                                // 0x20
    char pad_24[0x40];
};

struct SsaUse { tagSYM *sym; Tuple *use; };
struct SsaDefUses { unsigned count; unsigned capacity; SsaUse *list; };

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned opcode;                                // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    unsigned field_14;                              // 0x14
    union { Tuple *prev; Tuple *udLink; };           // 0x18
    unsigned operandFlags;                          // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union { int field_24; tagSYM *sym; };            // 0x24
    union {
        struct {
            union { int field_28; tagSYM *reg; };
            union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };
        };
        __int64 value;                              // 0x28
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    long offset;                                    // 0x38

    static Tuple *FindDstRegInterf(Tuple *, tagSYM *);
    static Tuple *MakeEa(unsigned, TupleType, tagSYM *, long, Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, int);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
    static void RemoveSrc(Tuple *, Tuple *);
    static Tuple *PrependSrc(Tuple *, Tuple *);
    static void AppendSrc(Tuple *, Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static void set_ssa_DefNo(Tuple *, unsigned);
};

struct ThreadState {
    char pad0[0x113f4];
    tagSYM *symTable;                               // 0x113f4: 0x64-byte register slots
    char pad1[0x114cc - 0x113f8];
    SsaDefUses *defUses;                            // 0x114cc
};

extern __declspec(thread) ThreadState tls_state;
extern __declspec(thread) int tls_index;
extern const unsigned long RegAttrib[];
extern const unsigned short g_1001ad30[];
__declspec(noreturn) void assert(const unsigned short *, int);

int __fastcall PpSsaDependencyDepth(Tuple *, int);
int __fastcall PpSsaOperandTupleIsLive(Tuple *, Tuple *);
int __fastcall ItfDefInRange(Tuple *, Tuple *, Tuple *);
int __fastcall ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *);
void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
unsigned __fastcall MapOpcode(unsigned);
__int64 __fastcall allshl(__int64, unsigned char);

static __forceinline bool IsTrackedOperand(Tuple *p)
{
    unsigned char k = p->kind;
    if (!((1u << k) & 6) && !((1u << k) & 0x60))
        return false;
    if (k == 1 && p->reg && p->reg->kind == 1 && (RegAttrib[p->reg->number] & 4))
        return false;
    return true;
}

static __forceinline bool IsPlainRegOperand(Tuple *p)
{
    if (p->kind != 1)
        return false;
    tagSYM *r = p->reg;
    if (!r)
        return false;
    if (r->kind != 1)
        return false;
    if (r->number == 5)
        return false;
    return true;
}

// @ 0x10075800 open 75% layout: profile-split block order, the deep EA-rewrite tail and one missing stack temp; the opcode dispatch, operand checks and SSA use walk match
int __fastcall PpSsaRetargetAddImmed(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    Tuple *dst = t->dst;
    __int64 delta = 0;
    tagSYM *symbol = 0;
    int outerEa = 0;
    Tuple *use;
    Tuple *p;

    switch (t->opcode) {
    case 3:
        if (src->next->kind != 7)
            return 0;
        delta = src->next->value;
        break;
    case 0x75:
        delta = -1;
        break;
    case 0xf7:
        delta = 1;
        break;
    case 0x114:
        if (src->kind != 5)
            return 0;
        delta = src->offset;
        symbol = src->sym;
        if (delta == 0 && !symbol)
            return 0;
        if (src->opcode == 0x4fe)
            src = src->src;
        else if (src->opcode == 0x501)
            src = src->dst;
        else
            return 0;
        outerEa = 1;
        break;
    default:
        if (src->next->kind != 7)
            return 0;
        delta = -src->next->value;
        break;
    }

    if (!IsTrackedOperand(dst))
        return 0;
    if (!dst->prev)
        return 0;
    if (!IsPlainRegOperand(dst))
        return 0;

    if (!IsTrackedOperand(src))
        return 0;
    if (!src->prev)
        return 0;
    if (src->kind != 1)
        return 0;
    tagSYM *srcReg = src->reg;
    if (!srcReg)
        return 0;
    if (srcReg->kind != 1)
        return 0;
    if (outerEa) {
        if (dst->reg->field_c == srcReg->field_c)
            return 0;
    } else if (dst->reg->field_c != srcReg->field_c) {
        assert(g_1001ad30, 0x183f);
    }

    
    if (tls_state.defUses[dst->field_14 >> 2].count != 1)
        return 0;
    if (!outerEa) {
        Tuple *flags = Tuple::FindDstRegInterf(t, (tagSYM *)((char *)tls_state.symTable + 0x89e4));
        if (tls_state.defUses[flags->field_14 >> 2].count != 0)
            return 0;
    }

    SsaUse rec = tls_state.defUses[dst->field_14 >> 2].list[0];
    use = rec.use;
    if (use->opcode == 3) {
        Tuple *flags = Tuple::FindDstRegInterf(use, (tagSYM *)((char *)tls_state.symTable + 0x89e4));
        if (tls_state.defUses[flags->field_14 >> 2].count != 0)
            return 0;
        p = use->src;
        if (*(void **)symbol != (void *)p)
            return 0;
        p = p->next;
        if (!IsTrackedOperand(p))
            return 0;
        if (!p->prev)
            return 0;
        if (!IsPlainRegOperand(p))
            return 0;
        if (p->reg->kind != 1)
            return 0;
    } else {
        Tuple *ea = use->src;
        if (use->opcode != 0x114)
            return 0;
        if (ea->kind != 5 || ea->opcode != 0x4ff)
            return 0;
        if (outerEa && t->src->opcode == 0x501 && (t->src->operandFlags & 0xf))
            p = ea->src;
        else if (rec.sym != (void *)ea->src)
            p = ea->src;
        else
            p = ea->dst;
        if (!IsTrackedOperand(p))
            return 0;
        if (!p->prev)
            return 0;
        if (!IsPlainRegOperand(p))
            return 0;
        if (p->reg->kind != 1)
            return 0;
    }

    if (((p->type.Size() ^ src->type.Size()) & 0xfff) != 0)
        return 0;
    if ((t->type.Size() & 0xfff) < (dst->type.Size() & 0xfff))
        return 0;
    if (!dst->field_2c)
        return 0;
    if (dst->field_2c != t->field_2c)
        return 0;

    if (outerEa) {
        if (ItfDefInRange(t, dst->prev, p))
            return 0;
        if (ItfDefInRange(t, dst->prev, src))
            return 0;
    } else {
        if (PpSsaOperandTupleIsLive(dst, p)) {
            Tuple *q = p->prev;
            if (tls_state.defUses[q->field_14 >> 2].count != 1)
                return 0;
            Tuple *e = q->prev;
            if (!e)
                return 0;
            if (!(e->flags & 1))
                return 0;
            if (e->field_2c != dst->field_2c)
                return 0;
        }
        if (ItfUseOrDefInRange(t, dst->prev, p))
            return 0;
    }

    {
        int dep1 = PpSsaDependencyDepth(src, 8);
        int dep2 = PpSsaDependencyDepth(p, 8);
        if (PpSsaOperandTupleIsLive(dst, src))
            dep1++;
        if (PpSsaOperandTupleIsLive(dst, p))
            dep2++;
        if (dep2 >= dep1)
            return 0;
    }

    SsaRemoveAllUses(t);
    SsaRemoveAllUses(use);

    if (use->opcode == 0x114) {
        // The use is an address computation: retarget it onto the add's operand.
        Tuple *ea = use->src;
        unsigned scale = ea->operandFlags & 0xf;

        if (!outerEa) {
            if (scale != 0 && p != ea->src) {
                unsigned ssa = dst->field_14 >> 2;
                Tuple::ReplaceDst(t, dst, p);
                Tuple *oldDst = t->dst;
                Tuple::RemoveDst(t, t->dst->next);
                Tuple::UnlinkSrc(t, src);
                Tuple *addr = Tuple::MakeEa(0x501, t->type, 0, (long)delta, oldDst, 0);
                addr->operandFlags ^= (addr->operandFlags ^ scale) & 0xf;
                if (t->opcode == 3 || t->opcode == 0x29e)
                    Tuple::RemoveSrc(t, t->src);
                Tuple::AppendSrc(t, addr);
                t->opcode = MapOpcode(0x114);
                Tuple *sum = Tuple::MakeEa(0x4ff, ea->type, ea->sym, ea->offset, oldDst, src);
                Tuple::ReplaceSrc(use, ea, sum);
                Tuple::set_ssa_DefNo(oldDst, ssa);
                oldDst->field_14 = (oldDst->field_14 & ~1u) | 2u;
                oldDst->prev = t;
                sum->src->prev = oldDst;
            } else {
                unsigned ssa = dst->field_14 >> 2;
                Tuple::ReplaceDst(t, dst, p);
                Tuple::UnlinkSrc(t, src);
                Tuple::PrependSrc(t, t->dst);
                if (scale != 0) {
                    __int64 shifted = allshl(delta, (unsigned char)scale);
                    switch (t->opcode) {
                    case 0xf7:
                        Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, shifted));
                        t->opcode = MapOpcode(3);
                        break;
                    case 3:
                        Tuple::ReplaceSrc(t, t->src->next, Tuple::MakeIntConst(t->type, shifted));
                        break;
                    case 0x75:
                        Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, -shifted));
                        t->opcode = MapOpcode(0x29e);
                        break;
                    default:
                        assert(g_1001ad30, 0x190b);
                        Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, -shifted));
                        t->opcode = MapOpcode(0x29e);
                        break;
                    }
                    Tuple *flags =
                        Tuple::FindDstRegInterf(t, (tagSYM *)((char *)tls_state.symTable + 0x89e4));
                    flags->reg = (tagSYM *)((char *)tls_state.symTable + 0x89e4);
                }
                Tuple *sum = Tuple::MakeEa(0x4ff, use->src->type, use->src->sym, use->src->offset, dst,
                                           Tuple::Copy(src, 0));
                sum->operandFlags ^= (sum->operandFlags ^ (ssa << 2)) & 0xf;
                Tuple::ReplaceSrc(use, use->src, sum);
                Tuple::set_ssa_DefNo(p, ssa);
                p->field_14 = (p->field_14 & ~1u) | 2u;
                p->prev = t;
                sum->src->prev = p;
            }
        } else if (t->src->opcode == 0x4fe && ea->dst == (Tuple *)rec.sym->field_0) {
            Tuple *shifted = Tuple::MakeEa(0x4fe, t->src->type, 0,
                                           (long)allshl(delta, (unsigned char)scale), p, 0);
            shifted->operandFlags &= 0xfffffff0;
            Tuple *copy = Tuple::Copy(src, 0);
            Tuple::ReplaceSrc(t, t->src, shifted);
            Tuple *sum = Tuple::MakeEa(0x4ff, ea->type, ea->sym, ea->offset, dst, copy);
            sum->operandFlags ^= (sum->operandFlags ^ scale) & 0xf;
            Tuple::ReplaceSrc(use, ea, sum);
            Tuple::set_ssa_DefNo(sum->src, 0);
            sum->src->field_14 &= ~3u;
            sum->src->prev = dst;
        } else {
            Tuple *addr;
            unsigned v;
            if (scale != 0) {
                addr = Tuple::MakeEa(0x501, t->src->type, symbol, (long)delta, p, 0);
                addr->operandFlags ^= (addr->operandFlags ^ scale) & 0xf;
                v = 0;
            } else {
                addr = Tuple::MakeEa(0x4fe, t->src->type, symbol, (long)delta, p, 0);
                v = t->src->operandFlags & 0xf;
            }
            Tuple *copy = Tuple::Copy(src, 0);
            Tuple::ReplaceSrc(t, t->src, addr);
            Tuple *sum = Tuple::MakeEa(0x4ff, ea->type, ea->sym, ea->offset, dst, copy);
            sum->operandFlags ^= (sum->operandFlags ^ v) & 0xf;
            Tuple::ReplaceSrc(use, ea, sum);
            Tuple::set_ssa_DefNo(sum->src, 0);
            sum->src->field_14 &= ~3u;
            sum->src->prev = dst;
        }
    } else {
        unsigned ssa = dst->field_14 >> 2;
        Tuple *oldDst = t->dst;
        Tuple::ReplaceDst(t, oldDst, p);
        Tuple::UnlinkSrc(t, src);
        Tuple::UnlinkSrc(use, p);
        Tuple::PrependSrc(t, p);
        Tuple::ReplaceSrc(use, use->src, oldDst);
        Tuple::PrependSrc(use, src);
        Tuple::set_ssa_DefNo(oldDst, ssa);
        oldDst->field_14 = (oldDst->field_14 & ~1u) | 2u;
        oldDst->prev = t;
        use->src->next->prev = oldDst;
    }

    SsaAddAllUses(t);
    SsaAddAllUses(use);
    *out = t;
    return 1;
}
