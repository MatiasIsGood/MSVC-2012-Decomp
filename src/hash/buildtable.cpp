// build: ltcg /O2 /Oy-
// hash.obj: builds the value hash table of a function. Every instruction's result is looked up (or entered) by
// opcode, type and operands; its destination is then rewritten to the symbol that stands for that value, and a
// temporary with a single use has the use rewritten as well.
extern "C" void *__cdecl memset(void *, int, unsigned);
inline void *__cdecl operator new(unsigned, void *p) { return p; }

class TupleType {
public:
    unsigned bits;                  // bits 0..11: size, bits 12..16: base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

struct tagSYM {
    char pad_0[0xa];
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *base;                   // +0xc: the symbol this one is a piece of
    char pad_10[8];
    void *field_18;                 // +0x18: set for a temporary with a single use
    struct tagHASHENTRY *entry;     // +0x1c
    unsigned id;                    // +0x20
    int size;                       // +0x24
    int offset;                     // +0x28
    char pad_2c[8];
    tagSYM *field_34;               // +0x34: list of the symbols of opcode 0x4fe
};

struct tagFUNC;
enum tagMEMPOOL { MEMPOOL_0 = 0 };

#pragma pack(push, 4)
class Tuple {
public:
    Tuple(unsigned char k) : kind(k) {}
    virtual int virtual_function_to_aid_debuggability();

    Tuple *next;                    // +4
    unsigned long opcode;           // +8
    unsigned char kind;             // +0xc
    unsigned char flags;            // +0xd
    unsigned char allocationFlags;  // +0xe
    unsigned char field_f;
    TupleType type;                 // +0x10
    int field_14;
    Tuple *prev;                    // +0x18
    unsigned operandFlags;          // +0x1c
    unsigned short line;            // +0x20
    unsigned short field_22;
    tagSYM *sym;                    // +0x24
    union {
        __int64 value;              // +0x28
        struct {
            int field_28;
            int field_2c;
        };
    };
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
    int field_38;
    unsigned char field_3c;
    unsigned char field_3d[0xb];
    unsigned short intrinNum;       // +0x48

    bool IsInstr() const { return (flags & 1) != 0; }
    unsigned IsLeaf() const { return (1 << kind) & 0xffe; }
    unsigned IsRegOrSym() const { return (1 << kind) & 6; }
    unsigned IsMemory() const { return (1 << kind) & 0x60; }

    void set_isGcPtrRef(unsigned char value);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char flag);
    static unsigned char __fastcall QuerySideEffectDst(Tuple *t);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **use);
    static Tuple *__fastcall FindMemRef(Tuple *instr, Tuple *leaf, Tuple **out);
    static void __fastcall ChangeSDSUtoSDMU(Tuple *t);
    static Tuple *__fastcall MakeHshSym(unsigned long opcode, const TupleType type, Tuple *a, Tuple *b);
    static Tuple *__fastcall MakeSym(unsigned long opcode, const TupleType type, tagSYM *sym);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, const TupleType type, Tuple *dst, Tuple *src,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *oldDst, Tuple *newDst);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);
    static Tuple *__fastcall ChangeLeafType(Tuple *leaf, TupleType type);
    static Tuple *__fastcall UseLeaf(Tuple *t);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static void __fastcall Free(Tuple *t);
    static void __fastcall UnlinkMemRefRegs(Tuple *instr, Tuple *leaf);
    static void __fastcall AppendSrcMemRefRegs(Tuple *instr, Tuple *leaf);
    static __int64 __fastcall FixIval(__int64 value, TupleType type);
};

#pragma pack(pop)

class SymTuple : public Tuple {
public:
    virtual int virtual_function_to_aid_debuggability();
    SymTuple() : Tuple(2) {}
};

struct tagHASHENTRY {
    tagHASHENTRY *next;             // +0
    unsigned long opcode;           // +4
    TupleType type;                 // +8
    Tuple *src;                     // +0xc
    tagSYM *sym;                    // +0x10
};

#pragma pack(push, 4)
struct tagSBV {
    unsigned base;                  // +0
    unsigned __int64 bits;          // +4
    tagSBV *next;                   // +0xc
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;
};

struct IndirMap {
    void AddIndir(Tuple *t);
};

struct tagBLOCKHEAD {
    char pad_0[0x1c];
    Tuple *first;                   // +0x1c
};

struct tagFLOWGRAPH {
    tagBLOCKHEAD *entry;
};

struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;            // +8
    char pad_c[0x3c];
    int lineBase;                   // +0x48
};

struct IntrinsicAttrs {
    unsigned __int64 flags;
    char pad_8[16];
};
extern const IntrinsicAttrs Intrin_attrs[];

extern const unsigned __int64 BIT_masks[];
extern const unsigned short g_100168a0[];
extern TupleType g_103e79d0;        // the type of the made-up integer constants
extern TupleType g_103e79d4;        // no type

extern __declspec(thread) int tls_dcbc;              // line being worked on
extern __declspec(thread) int tls_dcb0;              // the same, counted from the function's first line
extern __declspec(thread) Tuple *tls_7ac;            // free symbol operands
extern __declspec(thread) tagHASHENTRY *tls_e0f0[];  // the buckets
extern __declspec(thread) int tls_e284;              // entries in the table
extern __declspec(thread) int tls_e288;              // symbols on the list below
extern __declspec(thread) tagSYM *tls_e28c;          // symbols of opcode 0x4fe
extern __declspec(thread) tagBV *tls_e2b0;           // the hash symbols
extern __declspec(thread) Tuple *tls_e2b4[];         // the source operands of the key being made
extern __declspec(thread) tagBV *tls_eabc;
extern __declspec(thread) tagBV *tls_eac0;           // symbols converted from a single-use temporary
extern __declspec(thread) IndirMap *tls_eac4;

char *__fastcall getmem(unsigned int pool, unsigned int size);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
void __declspec(noreturn) __fastcall assert(const unsigned short *text, int line);
Tuple *__fastcall HshOperand(Tuple *t);
unsigned long __fastcall HshGetLeafVal(Tuple *t);
unsigned long __fastcall HshGetKey(unsigned long opcode, const TupleType type);
void __cdecl HshMakeSrcList(unsigned long count, ...);
tagHASHENTRY *__fastcall HshFindEntry(unsigned int hash, unsigned long opcode, TupleType type);
tagHASHENTRY *__fastcall HshInsertEntry(unsigned int hash, unsigned long opcode, TupleType type);
tagSYM *__fastcall HshEnterAssertion(unsigned long opcode, const TupleType type, Tuple *a, Tuple *b);
tagSYM *__cdecl HshEnterSrcList(unsigned long opcode, const TupleType type, int count, ...);
tagSYM *__fastcall HshEnterArgList(Tuple *t);
tagSYM *__fastcall HshEnterAssign(Tuple *t, unsigned char flag);
void __fastcall HshFixDst(tagFUNC *func, Tuple *leaf, Tuple *t);
void __fastcall HshCompareAssertion(Tuple *t);
void __fastcall HshMarkAsConvertedFromSDSU(Tuple *t);
void __fastcall HshBuildKillLists();
tagSYM *__fastcall SymMakeHashVar(TupleType type);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long a, long b);
void __fastcall SymFree(tagSYM *sym);
void __fastcall GCSetPtrRefTuple(Tuple *t);
unsigned long __fastcall MapOpcode(unsigned long opcode);
int __fastcall MscWantToCSEIntrin(Tuple *t);
int __fastcall MscCanCSEIntrin(unsigned short intrin, Tuple *t);

static __forceinline void SetCurrentLine(tagFUNC *func, Tuple *t)
{
    tls_dcbc = t->line;
    if (t->line)
        tls_dcb0 = t->line + func->lineBase;
}

static __forceinline tagSBV *SbvFindOrAddNode(tagBV *bv, unsigned bit)
{
    unsigned base = bit & ~0x3f;
    tagSBV **link = &bv->head;
    tagSBV *node;
    while ((node = *link) != 0 && node->base < base)
        link = &node->next;
    if (!node || node->base != base) {
        node = SbvAlloc(bv);
        node->base = base;
        node->next = *link;
        *link = node;
    }
    return node;
}

static __forceinline void SbvSetBitInline(tagBV *bv, unsigned bit)
{
    SbvFindOrAddNode(bv, bit)->bits |= BIT_masks[bit & 0x3f];
}

static __forceinline bool SbvTestAndSetBitInline(tagBV *bv, unsigned bit)
{
    tagSBV *node = SbvFindOrAddNode(bv, bit);
    unsigned __int64 old = node->bits;
    unsigned __int64 mask = BIT_masks[bit & 0x3f];
    node->bits = old | mask;
    return (old & mask) != 0;
}

static __forceinline Tuple *NewSymTuple(const TupleType type, tagSYM *sym)
{
    Tuple *p = tls_7ac;
    if (p) {
        tls_7ac = p->next;
        memset(p, 0, 0x2c);
    } else {
        p = (Tuple *)getmem(0, 0x2c);
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    SymTuple *t = ::new (p) SymTuple;
    t->sym = sym;
    t->opcode = 0x4fc;
    t->type = type;
    return t;
}

// The source operands of the key as a list of their own.
static __forceinline Tuple *HshUseSrcList()
{
    Tuple *head = tls_e2b4[0];
    if (head->IsLeaf()) {
        if (head->operandFlags & 0x40)
            head = Tuple::Copy(head, MEMPOOL_0);
        head->operandFlags |= 0x40;
    }
    Tuple *tail = head;
    for (int i = 1; tls_e2b4[i]; ++i) {
        Tuple *leaf = Tuple::UseLeaf(tls_e2b4[i]);
        tail->next = leaf;
        tail = leaf;
    }
    return head;
}

static __forceinline tagHASHENTRY *HshInsertEntryInline(unsigned int hash, unsigned long opcode, TupleType type)
{
    tagHASHENTRY *entry = (tagHASHENTRY *)getmem(0xd, sizeof(tagHASHENTRY));
    tagSYM *sym = SymMakeHashVar(opcode == 0x53d ? g_103e79d4 : type);
    SbvSetBitInline(tls_e2b0, sym->id);
    entry->sym = sym;
    sym->entry = entry;
    entry->opcode = opcode;
    entry->type = type;
    entry->src = HshUseSrcList();
    entry->next = tls_e0f0[hash];
    tls_e0f0[hash] = entry;
    ++tls_e284;
    if (opcode == 0x4fe) {
        sym->field_34 = tls_e28c;
        tls_e28c = sym;
        ++tls_e288;
    }
    return entry;
}

static __forceinline unsigned long HshGetKeyInline(unsigned long opcode, const TupleType type)
{
    unsigned long sum = (type.bits & 0xfff) + opcode;
    for (int i = 0; tls_e2b4[i]; ++i)
        sum += HshGetLeafVal(tls_e2b4[i]);
    return sum % 101;
}

// The symbol that stands for the value of `opcode` applied to a and b.
static __forceinline tagSYM *HshEnterInline(unsigned long opcode, const TupleType type, Tuple *a, Tuple *b)
{
    if (opcode >= 0x53f) {
        if (opcode <= 0x544)
            return HshEnterAssertion(opcode, type, a, b);
    }
    HshMakeSrcList(2, a, b);
    unsigned long hash = HshGetKeyInline(opcode, type);
    tagHASHENTRY *entry = HshFindEntry(hash, opcode, type);
    if (!entry)
        entry = HshInsertEntryInline(hash, opcode, type);
    entry->sym->entry = entry;
    return entry->sym;
}

// Gives the address of a memory operand a hash symbol of its own.
static __forceinline void HshAddress(Tuple *mem)
{
    TupleType type = mem->type;
    Tuple *offset = Tuple::MakeIntConst(g_103e79d0, (unsigned)mem->field_28);
    HshMakeSrcList(2, mem->src, offset);
    unsigned long hash = HshGetKey(0x4fe, type);
    tagHASHENTRY *entry = HshFindEntry(hash, 0x4fe, type);
    if (!entry)
        entry = HshInsertEntry(hash, 0x4fe, type);
    entry->sym->entry = entry;
    tagSYM *sym = entry->sym;
    if (!(offset->operandFlags & 0x40))
        Tuple::Free(offset);
    mem->sym = sym;
    tls_eac4->AddIndir(mem);
}

static __forceinline bool SymRangesOverlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

static __forceinline bool SymOverlaps(tagSYM *a, tagSYM *b)
{
    return a == b || (a->base == b->base && SymRangesOverlap(a, b));
}

// The first operand after `t` that reads `sym`; *instr is the instruction it belongs to, if any.
static __forceinline Tuple *HshFindLaterUse(Tuple *t, tagSYM *sym, Tuple **instr)
{
    for (Tuple *u = t->next; u; u = u->next) {
        if (u->IsInstr()) {
            for (Tuple *o = u->src; o; o = o->next) {
                if (o->IsRegOrSym() && SymOverlaps(o->sym, sym)) {
                    *instr = u;
                    return o;
                }
            }
        } else if (u->IsLeaf() && u->IsRegOrSym() && SymOverlaps(u->sym, sym)) {
            *instr = 0;
            return u;
        }
    }
    *instr = 0;
    return 0;
}

static __forceinline void HshReplaceDst(Tuple *t, Tuple *old, Tuple *leaf)
{
    Tuple *fresh = Tuple::UseLeaf(leaf);
    fresh->next = old->next;
    old->next = fresh;

    Tuple *prev = 0;
    for (Tuple *p = t->dst; p && p != old; p = p->next)
        prev = p;
    if (prev)
        prev->next = old->next;
    else
        t->dst = old->next;
    old->next = 0;
    if (old->IsLeaf())
        old->operandFlags &= ~0x40;
    if (old->IsMemory())
        Tuple::UnlinkMemRefRegs(t, old);
    if (fresh->IsMemory() && !(fresh->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, fresh);
    GCSetPtrRefTuple(t);
    Tuple::Free(old);
}

// Puts a use of `leaf` in place of the source operand `old` of `instr`.
static __forceinline Tuple *HshReplaceSrc(Tuple *instr, Tuple *old, Tuple *leaf)
{
    TupleType type = old->type;
    Tuple *fresh = leaf;
    bool gcPtr = false;
    if (old->kind == 6 && leaf->kind == 6 && (old->flags & 0x80))
        gcPtr = true;
    if (leaf->IsLeaf())
        fresh = Tuple::UseLeaf(leaf);

    fresh->next = old->next;
    old->next = fresh;
    if (old->IsLeaf() && (old->operandFlags & 0x80)) {
        Tuple *out;
        Tuple *mem = Tuple::FindMemRef(instr, old, &out);
        if (mem->src == old)
            mem->src = fresh;
        else
            mem->dst = fresh;
        old->operandFlags &= ~0x80;
        fresh->operandFlags |= 0x80;
    }

    Tuple *prev = 0;
    for (Tuple *p = instr->src; p && p != old; p = p->next)
        prev = p;
    if (prev)
        prev->next = old->next;
    else
        instr->src = old->next;
    old->next = 0;
    if (old->IsLeaf())
        old->operandFlags &= ~0x40;
    if (old->IsMemory())
        Tuple::UnlinkMemRefRegs(instr, old);
    if (fresh->IsLeaf() && fresh->IsMemory() && !(fresh->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(instr, fresh);
    if (gcPtr)
        fresh->set_isGcPtrRef(1);
    Tuple::Free(old);

    if (type.bits != g_103e79d4.bits) {
        switch (fresh->kind) {
        case 1:
        case 2:
            fresh->sym = SymMakeEquiv(fresh->sym, type, 0, 0);
            break;
        case 3:
        case 4:
        case 6:
            break;
        case 7:
            fresh->value = Tuple::FixIval(fresh->value, type);
            break;
        default:
            __assume(0);
        }
        fresh->type = type;
    }
    return fresh;
}

static __forceinline void HshMarkAsConvertedInline(Tuple *t)
{
    if (t->kind != 2)
        assert(g_100168a0, 0xe8);
    if (SbvTestAndSetBitInline(tls_eac0, t->sym->id))
        SbvSetBitInline(tls_eabc, t->sym->id);
}

// @ 0x100a4b80 open 84% regalloc: whole body with its cold blocks; the original aligns the frame to 8 (ours does not), keeps the instruction in edi and the TLS base in a stack slot (ours ebx and esi), has the profile-driven block order, shares the MakeSym/HshFixDst tail of the intrinsic and 0x10 cases and compares the two ends of the assertion opcode range separately
void __fastcall HshBuildTable(tagFUNC *func)
{
    for (Tuple *t = func->graph->entry->first; t; t = t->next) {
        SetCurrentLine(func, t);

        if (t->IsInstr()) {
            // the memory operands of the sources, then of the destinations
            int lists = 0;
            for (Tuple *o = t->src;; o = o->next) {
                if (!o) {
                    if (lists++ != 0)
                        break;
                    o = t->dst;
                    if (!o)
                        break;
                }
                if (o->IsMemory())
                    HshAddress(o);
            }
        }

        switch (t->kind) {
        case 0xc: {
            unsigned long opcode = t->opcode;
            if (opcode == 0x50d)
                break;
            if (opcode == 0x510) {
                // a copy into a single-use temporary: hash the source and let the use read the hash symbol
                if (t->dst->IsRegOrSym() && t->dst->sym->field_18) {
                    Tuple *use;
                    Tuple *user = Tuple::FindUse(t, &use);
                    Tuple *value = Tuple::MakeHshSym(0x51a, t->type, HshOperand(t->src), 0);
                    tagSYM *dstSym = t->dst->sym;
                    Tuple::ReplaceDst(t, t->dst, value);
                    TupleType useType = use->type;
                    Tuple *fresh = Tuple::ReplaceSrc(user, use, value);
                    Tuple::ChangeLeafType(fresh, useType);
                    SymFree(dstSym->base);
                    HshMarkAsConvertedFromSDSU(fresh);
                }
                break;
            }
            if (opcode == 0x53d) {
                HshCompareAssertion(t);
                break;
            }
            // x - constant becomes x + -constant
            if (opcode == 0x52d && t->type.BaseType() == 1 && t->src->next->kind == 7) {
                t->src->next->value = -t->src->next->value;
                opcode = 0x52c;
                t->opcode = MapOpcode(opcode);
            }
            if (Tuple::QuerySideEffectHelper(t, 1))
                break;

            TupleType type = t->type;
            Tuple *a = HshOperand(t->src);
            Tuple *b = a ? HshOperand(t->src->next) : 0;
            Tuple *leaf = NewSymTuple(type, HshEnterInline(opcode, type, a, b));
            Tuple *dst = t->dst;
            if (dst->IsRegOrSym() && dst->sym->field_18) {
                tagSYM *base = dst->sym->base;
                Tuple *instr;
                Tuple *use = HshFindLaterUse(t, dst->sym, &instr);
                HshReplaceDst(t, dst, leaf);
                leaf = HshReplaceSrc(instr, use, leaf);
                SymFree(base);
                HshMarkAsConvertedInline(leaf);
            } else {
                SetCurrentLine(func, t);
                Tuple::MakeUnary(0x510, t->type, dst, leaf, Tuple::InsertAfter, t);
                Tuple::ReplaceDst(t, dst, leaf);
            }
            if (t->flags & 0x80)
                leaf->sym->field_a |= 0x40;
            break;
        }

        case 0x12:
            // an intrinsic that can be shared is entered with its arguments; the others are treated as calls
            if (((Intrin_attrs[t->intrinNum].flags & 0x40) || MscCanCSEIntrin(t->intrinNum, t)) &&
                MscWantToCSEIntrin(t) && t->dst && !Tuple::QuerySideEffectDst(t->dst)) {
                tagSYM *sym = HshEnterArgList(t);
                HshFixDst(func, Tuple::MakeSym(0x4fc, t->type, sym), t);
                break;
            }
            // fall through
        case 0xd:
        case 0xe:
        case 0x15:
            if (t->dst && t->dst->IsRegOrSym() && t->dst->sym->field_18) {
                Tuple *use;
                Tuple::FindUse(t, &use);
                if (use->operandFlags & 0x80) {
                    Tuple::ChangeSDSUtoSDMU(t);
                    if (t->kind == 0xe)
                        t->dst->sym->field_b |= 4;
                }
            }
            break;

        case 0x10: {
            Tuple *def = (Tuple *)t->src->sym->field_18;
            Tuple *a = HshOperand(def->src);
            Tuple *b = HshOperand(def->src->next);
            Tuple *c = HshOperand(t->src->next);
            Tuple *d = HshOperand(c->next);
            tagSYM *sym = HshEnterSrcList(0x552, t->type, 6, a, b, c, d,
                                          Tuple::MakeIntConst(g_103e79d0, (int)t->field_3c),
                                          Tuple::MakeIntConst(g_103e79d0, def->type.bits));
            HshFixDst(func, Tuple::MakeSym(0x4fc, t->type, sym), t);
            break;
        }
        }
    }

    for (Tuple *t = func->graph->entry->first; t; t = t->next) {
        if (t->opcode == 0x510)
            HshEnterAssign(t, 1);
    }
    HshBuildKillLists();
    tls_dcbc = 0;
}
