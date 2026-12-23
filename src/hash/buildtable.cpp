// build: ltcg /O2 /Oy-
// hash.obj: builds the value hash table of a function. Every instruction's result is looked up (or entered) by
// opcode, type and operands; its destination is then rewritten to the symbol that stands for that value, and a
// temporary with a single use has the use rewritten as well.
#include "valuehash.h"

// The original's callers count on the registers that these four leave alone (hash.cpp, operand.cpp and
// builder_symbols.cpp have the matching texts).
__declspec(noinline) Tuple *HshOperand(Tuple *t)
{
    if (!t)
        return 0;
    if (t->kind <= 2) {
        if (t->operandFlags & 0x80)
            return 0;
    } else if (t->kind > 8)
        return 0;
    return t;
}
__declspec(noinline) unsigned HshGetLeafVal(Tuple *t)
{
    if (!t)
        return 0;
    unsigned char kind = t->kind;
    if (kind <= 3)
        return t->sym->id;
    if (kind == 4)
        return t->sym->offset;
    if (kind <= 6)
        return t->sym->id;
    if (kind == 7)
        return (unsigned char)t->offset;
    if (kind == 8)
        return (unsigned)t->sym;
    return (unsigned)t->sym;
}
struct FiberOption {
    int value;
};
extern FiberOption GenFiber;
__declspec(noinline) int MscCanCSEIntrin(unsigned short op, Tuple *)
{
    switch (op) {
    case 0x140:
        return !GenFiber.value;
    case 0x17b:
        return 0;
    default:
        return 0;
    }
}
struct Options {
    char field_0[0x3c0];
    int vex;
};
extern const unsigned long Vex_Opcodes[];
extern Options *g_module;
__declspec(noinline) unsigned long MapOpcode(unsigned long opcode)
{
    if (g_module->vex && opcode - 1 <= 0x4f3)
        return Vex_Opcodes[opcode];
    return opcode;
}

// The helpers below are the texts of the functions of the same name (Tuple::FindUse, Tuple::ReplaceAndUnlinkSrc, ...),
// which the original has inlined here. The accessors promise a pointer that is not null; the repeated reads of the
// original (kind and next are read again after a branch) stay apart that way.
static __forceinline unsigned char KindOf(Tuple *t)
{
    __assume(t != 0);
    return t->kind;
}
static __forceinline unsigned char CountOf(Tuple *t)
{
    __assume(t != 0);
    return t->field_3c;
}
static __forceinline Tuple *NextOf(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}
// The mask in a local, returned by value, keeps the full-width `and` of the original.
static __forceinline unsigned IsLeaf(Tuple *t)
{
    unsigned mask = (1u << KindOf(t)) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline unsigned IsMemory(Tuple *t)
{
    unsigned mask = (1u << KindOf(t)) & 0x60;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline unsigned IsRegOrSym(Tuple *t)
{
    unsigned mask = (1u << KindOf(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline unsigned short LineOf(Tuple *t)
{
    __assume(t != 0);
    return t->line;
}
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tls_0.state.tupleLine = LineOf(t);
    if (LineOf(t))
        tls_0.state.line = LineOf(t) + func->firstLine;
}

static __forceinline unsigned GetKey(unsigned long opcode, TupleType type)
{
    unsigned sum = opcode + (type.bits & 0xfff);
    for (int i = 0; State()->sources[i]; ++i)
        sum += HshGetLeafVal(State()->sources[i]);
    return sum % 101;
}

static __forceinline tagSBV *FindOrAddNode(tagBV *bv, unsigned bit)
{
    unsigned firstBit = bit & ~0x3f;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= firstBit) {
            if (node->firstBit == firstBit)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->firstBit = firstBit;
    node->next = *link;
    *link = node;
    return node;
}
static __forceinline void SetBit(tagBV *bv, unsigned bit)
{
    FindOrAddNode(bv, bit)->bits |= BIT_masks[bit & 0x3f];
}
static __forceinline bool TestAndSetBit(tagBV *bv, unsigned bit)
{
    tagSBV *node = FindOrAddNode(bv, bit);
    unsigned __int64 old = node->bits;
    unsigned __int64 mask = BIT_masks[bit & 0x3f];
    node->bits |= mask;
    if (old & mask)
        return true;
    return false;
}

static __forceinline Tuple *UseLeaf(Tuple *leaf)
{
    if (IsLeaf(leaf)) {
        if (leaf->operandFlags & 0x40)
            leaf = Tuple::Copy(leaf, MEMPOOL_0);
        leaf->operandFlags |= 0x40;
    }
    return leaf;
}
static __forceinline Tuple *UseSrcList()
{
    Tuple *head = UseLeaf(tls_0.state.sources[0]);
    Tuple *tail = head;
    for (int i = 1; State()->sources[i]; ++i) {
        Tuple *leaf = Tuple::UseLeaf(State()->sources[i]);
        tail->next = leaf;
        tail = leaf;
    }
    return head;
}
static __forceinline tagHASHENTRY *InsertEntry(unsigned slot, unsigned long opcode, TupleType type)
{
    tagHASHENTRY *entry = (tagHASHENTRY *)getmem(0xd, sizeof(tagHASHENTRY));
    tagSYM *sym = SymMakeHashVar(opcode == 0x53d ? g_103e79d4 : type);
    SetBit(tls_0.state.hashSymbols, sym->id);
    entry->sym = sym;
    sym->entry = entry;
    entry->opcode = opcode;
    entry->type = type;
    entry->src = UseSrcList();
    entry->next = tls_0.state.buckets[slot];
    tls_0.state.buckets[slot] = entry;
    ++tls_0.state.entries;
    if (opcode == 0x4fe) {
        sym->nextAddress = tls_0.state.firstAddress;
        tls_0.state.firstAddress = sym;
        ++tls_0.state.addresses;
    }
    return entry;
}
static __forceinline tagSYM *EnterLocal(unsigned long opcode, TupleType type)
{
    unsigned slot = GetKey(opcode, type);
    tagHASHENTRY *entry = HshFindEntry(slot, opcode, type);
    if (!entry)
        entry = InsertEntry(slot, opcode, type);
    entry->sym->entry = entry;
    return entry->sym;
}
// The symbol that stands for the value of `opcode` applied to a and b.
static __forceinline tagSYM *Enter(unsigned long opcode, TupleType type, Tuple *a, Tuple *b)
{
    if (opcode >= 0x53f && opcode <= 0x544)
        return HshEnterAssertion(opcode, type, a, b);
    HshMakeSrcList(2, a, b);
    return EnterLocal(opcode, type);
}

// Gives the address of a memory operand a hash symbol of its own.
static __forceinline void EnterAddress(Tuple *mem)
{
    TupleType type = mem->type;
    Tuple *offset = Tuple::MakeIntConst(g_103e79d0, (unsigned)mem->offset);
    HshMakeSrcList(2, mem->src, offset);
    unsigned slot = HshGetKey(0x4fe, type);
    tagHASHENTRY *entry = HshFindEntry(slot, 0x4fe, type);
    if (!entry)
        entry = HshInsertEntry(slot, 0x4fe, type);
    entry->sym->entry = entry;
    tagSYM *sym = entry->sym;
    if (!(offset->operandFlags & 0x40))
        Tuple::Free(offset);
    mem->sym = sym;
    tls_0.state.indirMap->AddIndir(mem);
}

static __forceinline Tuple *MakeSym(TupleType type, tagSYM *sym)
{
    Tuple *p = tls_0.state.freeSymTuples;
    if (p) {
        tls_0.state.freeSymTuples = p->next;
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

static __forceinline bool RangesOverlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->base == b->base && (a->offset < b->size + b->offset && b->offset < a->size + a->offset));
}
static __forceinline Tuple *FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next) {
        if (IsRegOrSym(leaf) && RangesOverlap(leaf->sym, sym))
            break;
    }
    return leaf;
}
// The next instruction that reads the symbol t writes; *use is the operand.
static __forceinline Tuple *FindUse(Tuple *t, Tuple **use)
{
    tagSYM *sym = t->dst->sym;
    Tuple *u;
    for (u = t->next; u; u = u->next) {
        if (u->IsInstr()) {
            Tuple *src = FindSrcSym(u, sym);
            if (src) {
                if (use)
                    *use = src;
                break;
            }
        } else if (IsLeaf(u) && IsRegOrSym(u) && RangesOverlap(u->sym, sym)) {
            if (use)
                *use = u;
            u = 0;
            break;
        }
    }
    return u;
}

static __forceinline Tuple *ReplaceAndUnlinkDst(Tuple *t, Tuple *old, Tuple *replacement)
{
    Tuple *leaf = Tuple::UseLeaf(replacement);
    leaf->next = old->next;
    old->next = leaf;
    Tuple *prev = 0;
    for (Tuple *p = t->dst; p && p != old; p = p->next)
        prev = p;
    if (prev)
        prev->next = leaf;
    else
        t->dst = leaf;
    old->next = 0;
    if (IsLeaf(old))
        old->operandFlags &= ~0x40;
    if (IsMemory(old))
        Tuple::UnlinkMemRefRegs(t, old);
    if (IsMemory(leaf) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    GCSetPtrRefTuple(t);
    return leaf;
}
static __forceinline Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf)
{
    Tuple *result = ReplaceAndUnlinkDst(t, old, leaf);
    Tuple::Free(old);
    return result;
}

static __forceinline void ReplaceMemRefReg(Tuple *t, Tuple *from, Tuple *to)
{
    Tuple *parent;
    Tuple *ref = Tuple::FindMemRef(t, from, &parent);
    if (ref->src == from)
        ref->src = to;
    else
        ref->dst = to;
    from->operandFlags &= ~0x80;
    to->operandFlags |= 0x80;
}
static __forceinline Tuple *ReplaceAndUnlinkSrc(Tuple *t, Tuple *old, Tuple *leaf)
{
    int gcPtr = 0;
    if (old->kind == 6 && leaf->kind == 6 && (old->flags & 0x80))
        gcPtr = 1;
    if (IsLeaf(leaf))
        leaf = Tuple::UseLeaf(leaf);
    leaf->next = old->next;
    old->next = leaf;
    if (IsLeaf(old) && (old->operandFlags & 0x80))
        ReplaceMemRefReg(t, old, leaf);

    Tuple *prev = 0;
    for (Tuple *p = t->src; p && p != old; p = p->next)
        prev = p;
    if (prev)
        prev->next = old->next;
    else
        t->src = old->next;
    old->next = 0;
    if (IsLeaf(old))
        old->operandFlags &= ~0x40;
    if (IsMemory(old))
        Tuple::UnlinkMemRefRegs(t, old);
    if (IsLeaf(leaf) && IsMemory(leaf) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    if (gcPtr)
        leaf->set_isGcPtrRef(1);
    return leaf;
}
static __forceinline Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf)
{
    Tuple *result = ReplaceAndUnlinkSrc(t, old, leaf);
    Tuple::Free(old);
    return result;
}
static __forceinline void ChangeLeafType(Tuple *leaf, TupleType type)
{
    switch (leaf->kind) {
    case 1:
    case 2:
        leaf->sym = SymMakeEquiv(leaf->sym, type, 0, 0);
        break;
    case 3:
    case 4:
    case 6:
        break;
    case 7:
        leaf->value = Tuple::FixIval(leaf->value, type);
        break;
    default:
        __assume(0);
    }
    leaf->type = type;
}
static __forceinline void MarkAsConverted(Tuple *t)
{
    if (t->kind != 2)
        assert(g_100168a0, 0xe8);
    if (TestAndSetBit(tls_0.state.converted, t->sym->id))
        SetBit(tls_0.state.usedTwice, t->sym->id);
}
static __forceinline void FixDst(tagFUNC *func, Tuple *leaf, Tuple *t)
{
    Tuple *dst = t->dst;
    if (IsRegOrSym(dst) && dst->sym->definition) {
        tagSYM *base = dst->sym->base;
        Tuple *use;
        Tuple *instr = FindUse(t, &use);
        ReplaceDst(t, dst, leaf);
        TupleType type = use->type;
        leaf = ReplaceSrc(instr, use, leaf);
        if (type.bits != g_103e79d4.bits)
            ChangeLeafType(leaf, type);
        SymFree(base);
        MarkAsConverted(leaf);
    } else {
        SetLine(func, t);
        Tuple::MakeUnary(0x510, t->type, dst, leaf, Tuple::InsertAfter, t);
        Tuple::ReplaceDst(t, dst, leaf);
    }
    if (t->flags & 0x80)
        leaf->sym->field_a |= 0x40;
}

// @ 0x100a4b80 open 86%
void HshBuildTable(tagFUNC *func)
{
    for (Tuple *t = func->graph->entry->first; t; t = t->next) {
        SetLine(func, t);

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
                if (IsMemory(o))
                    EnterAddress(o);
            }
        }

        switch (t->kind) {
        case 0xc: {
            unsigned long opcode = t->opcode;
            if (opcode == 0x50d)
                break;
            if (opcode == 0x510) {
                // a copy into a temporary with one use: hash the source and let the use read the hash symbol
                if (IsRegOrSym(t->dst) && t->dst->sym->definition) {
                    Tuple *use;
                    Tuple *user = Tuple::FindUse(t, &use);
                    Tuple *value = Tuple::MakeHshSym(0x51a, t->type, HshOperand(t->src), 0);
                    tagSYM *sym = t->dst->sym;
                    Tuple::ReplaceDst(t, t->dst, value);
                    TupleType type = use->type;
                    Tuple *leaf = Tuple::ReplaceSrc(user, use, value);
                    Tuple::ChangeLeafType(leaf, type);
                    SymFree(sym->base);
                    HshMarkAsConvertedFromSDSU(leaf);
                }
                break;
            }
            if (opcode == 0x53d) {
                HshCompareAssertion(t);
                break;
            }
            // x - constant becomes x + -constant
            if (opcode == 0x52d && t->type.BaseType() == 1 && KindOf(NextOf(t->src)) == 7) {
                Tuple *constant = NextOf(t->src);
                constant->value = -constant->value;
                t->opcode = MapOpcode(0x52c);
                opcode = 0x52c;
            }
            if (Tuple::QuerySideEffectHelper(t, 1))
                break;

            TupleType type = t->type;
            Tuple *a = HshOperand(t->src);
            Tuple *b = a ? HshOperand(t->src->next) : 0;
            FixDst(func, MakeSym(type, Enter(opcode, type, a, b)), t);
            break;
        }

        case 0x12:
            // an intrinsic that can be shared is entered with its arguments; the others are treated as calls
            if (((Intrin_attrs[t->intrinNum].flags & 0x40) || MscCanCSEIntrin(t->intrinNum, t)) &&
                MscWantToCSEIntrin(t) && t->dst && !Tuple::QuerySideEffectDst(t->dst)) {
                Tuple *leaf = Tuple::MakeSym(0x4fc, t->type, HshEnterArgList(t));
                HshFixDst(func, leaf, t);
                break;
            }
            // fall through
        case 0xd:
        case 0xe:
        case 0x15:
            if (t->dst && IsRegOrSym(t->dst) && t->dst->sym->definition) {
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
            Tuple *def = t->src->sym->definition;
            Tuple *a = HshOperand(def->src);
            Tuple *b = HshOperand(def->src->next);
            Tuple *c = HshOperand(t->src->next);
            Tuple *d = HshOperand(c->next);
            tagSYM *sym = HshEnterSrcList(0x552, t->type, 6, a, b, c, d,
                                          Tuple::MakeIntConst(g_103e79d0, (int)CountOf(t)),
                                          Tuple::MakeIntConst(g_103e79d0, def->type.bits));
            Tuple *leaf = Tuple::MakeSym(0x4fc, t->type, sym);
            HshFixDst(func, leaf, t);
            break;
        }
        }
    }

    for (Tuple *t = func->graph->entry->first; t; t = t->next) {
        if (t->opcode == 0x510)
            HshEnterAssign(t, 1);
    }
    HshBuildKillLists();
    tls_0.state.tupleLine = 0;
}
