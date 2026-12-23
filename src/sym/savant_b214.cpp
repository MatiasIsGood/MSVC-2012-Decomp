// Batch 214: RdrShortCircuit (reader.obj), MscAllocateSegments (misc.obj) and SymMakeEquiv (sym.obj),
// each written from its disassembly with the types it uses.

enum TyBaseType { TY_BASE_UNKNOWN = 0 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

// The 32-bit instruction type: bits 0..11 the size, 12..16 the base type.
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

struct tagSYM;
struct tagSYMBOL;
struct tagFUNC;
struct tagBLOCK;
struct tagREGION;

// The instruction list, as the functions of this batch read it.
class Tuple {
public:
    void *vtable;                                   // +0
    Tuple *next;                                    // +4
    int opcode;                                     // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;                            // +0xd
    unsigned char field_e;                          // +0xe
    unsigned char condition;                        // +0xf
    TupleType type;                                 // +0x10
    int field_14;                                   // +0x14
    union { Tuple *prev; Tuple *ud_link; };          // +0x18
    union { tagBLOCK *block; unsigned operandFlags; tagREGION *region; };  // +0x1c
    unsigned short line;                            // +0x20
    unsigned short field_22;                        // +0x22
    union { int field_24; tagSYM *sym; unsigned short rangeNumber; };  // +0x24
    union { int field_28; tagSYM *reg; };            // +0x28
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };  // +0x2c
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34

    static Tuple *__fastcall MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b,
                                        Tuple *c, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static void __fastcall InsertListAfter(Tuple *where, Tuple *list);
    static void __fastcall InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static void __fastcall InvertCBranch(Tuple *t);
    static void __fastcall ReplaceBranchTarget(Tuple *t, Tuple *target, int);
    static Tuple *__fastcall GetListTail(Tuple *t);
    static Tuple *__fastcall MakeLabel(tagSYMBOL *sym);
};

enum { KIND_LABEL = 0x1a };

// The reader's tuple stack frame, as RdrShortCircuit reads it.
struct tagTUPSTACK {
    tagTUPSTACK *next;                              // +0
    void *held;                                     // +4
    Tuple *top;                                     // +8
    unsigned short field_c;                         // +0xc
    unsigned short field_e;                         // +0xe
    Tuple *field_10;                                // +0x10
    tagTUPSTACK *prelist;                            // +0x14
    tagTUPSTACK *postlist;                           // +0x18
};

// A node of the front-end tree.
struct tagNODE {
    unsigned long opcode;                           // +0
    char field_4[4];
    Tuple *tuple;                                   // +8
};

// The back-end symbol, as these functions read it.
struct tagSYM {
    TupleType type;                                 // +0
    tagSYMBOL *symbol;                              // +4
    unsigned char kind;                             // +8
    char field_9[3];
    tagSYM *base;                                   // +0xc
    tagSYM *nextEquiv;                              // +0x10
    char field_14[4];
    Tuple *definition;                              // +0x18
    char field_1c[8];
    unsigned long number;                           // +0x24
    long size;                                      // +0x28
    long offset;                                    // +0x2c
    char field_30[4];
    unsigned char alignment;                        // +0x34
};

extern __declspec(thread) tagFUNC *tls_dcd0;
extern TupleType g_103ea4cc;
extern const unsigned char TupCCInverse[];

unsigned char __fastcall RdrGetCondCode(tagTUPSTACK **stack);
Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *stack, int a, TupleType type);
tagSYMBOL *__fastcall funcnewlabel(tagFUNC *func);
void __fastcall RdrInsertPrelist(tagTUPSTACK *stack);
void __fastcall RdrAppendPostList(tagTUPSTACK *stack);
__declspec(noreturn) void __fastcall assert(const unsigned short *expr, int line);

// reader.obj: the short-circuit of a boolean operator whose left operand is already a branch.
// @ 0x1008bca0 open 79% regalloc: the tuple stack stays in a register where the original reloads it, and the early branch-already-made path is ordered differently; layout: the profile moved it
void __fastcall RdrShortCircuit(tagTUPSTACK **stack, Tuple *t, tagNODE *node)
{
    tagTUPSTACK *s = *stack;
    if (s->field_c & 1) {
        if ((s->field_c & 2) ? node->opcode != 0x1c : node->opcode != 0x1b) {
            if (s->prelist)
                RdrInsertPrelist(s);
            return;
        }
        Tuple *branch = s->top;
        Tuple *target;
        if (branch->kind == 0x11) {
            target = t;
            if (!target)
                target = Tuple::MakeLabel(funcnewlabel(tls_dcd0));
        } else {
            Tuple *prev = branch;
            while ((prev = prev->prev)->kind == KIND_LABEL)
                ;
            Tuple *next = prev->next;
            prev->next = 0;
            next->prev = 0;
            if (t) {
                Tuple::InsertListAfter(t, next, 0);
                target = t;
            } else {
                target = next;
            }
        }
        if (branch->opcode != 0x546 || (*stack)->postlist)
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\reader.c", 0x273d);
        Tuple::InvertCBranch(branch);
        Tuple::ReplaceBranchTarget(branch, target, 0);
        Tuple::InsertListAfter(branch, (*stack)->field_10, 0);
        (*stack)->top = Tuple::GetListTail((*stack)->field_10);
        (*stack)->field_10 = target;
        (*stack)->field_c ^= 2;
        if ((*stack)->prelist)
            RdrInsertPrelist(*stack);
        return;
    }

    unsigned char cond = RdrGetCondCode(stack);
    Tuple *dst = RdrTopStackDst(*stack, 1, g_103ea4cc);
    if (!t)
        t = Tuple::MakeLabel(funcnewlabel(tls_dcd0));
    (*stack)->field_10 = t;
    if ((*stack)->prelist)
        RdrInsertPrelist(*stack);
    if ((*stack)->postlist)
        RdrAppendPostList(*stack);
    if (node->opcode == 0x1b) {
        cond = TupCCInverse[cond];
        (*stack)->field_c |= 2;
    } else {
        (*stack)->field_c &= ~2;
    }
    dst->operandFlags &= 0xfffc3fff;
    Tuple *branch = Tuple::MakeBranch(0x546, cond, (*stack)->field_10, dst,
                                      (Tuple *)dst->sym->definition, Tuple::InsertListAfter,
                                      (*stack)->top);
    (*stack)->top = branch;
    (*stack)->field_c |= 1;
    branch->condition ^= (branch->condition ^ ((dst->operandFlags & 1) << 5)) & 0x20;
    dst->operandFlags &= ~1;
    if (node->opcode == 0x1b)
        branch->condition ^= (branch->condition ^ (((~branch->condition >> 5) & 1) << 5)) & 0x20;
}

// ---- MscAllocateSegments - misc.obj ----
// The segments waiting for their symbols to be placed, and the flags the allocator reads.
struct tagSYMLIST {
    tagSYMLIST *next;                               // +0
    tagSYMBOL *symbol;                              // +4
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xc];
    tagSYMBOL *segment;                             // 0x0c
    char field_10[8];
    int field_18;                                  // 0x18: the segment's used size, or the symbol's offset
    int field_1c;                                  // 0x1c: the symbol's size
    unsigned flags;                                // 0x20
    char field_24[0x10];
    unsigned char field_34;                         // 0x34
    char field_35[6];
    unsigned long attributes;                      // 0x3b
    char field_3f[3];
    unsigned char field_42;                        // 0x42
    int field_43;                                  // 0x43: the segment's alignment
    tagSYMLIST *pending;                           // 0x47: the symbols waiting in this segment
    unsigned char field_4b;                        // 0x4b
    unsigned char kind;                            // 0x4c
};
#pragma pack(pop)
class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled {
public:
    T value;
};
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> ToBeAllocatedSegs;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> OptRef;

template <class T> T *MscListGetTail(T *list);
template <class T> T *MscMergeSort(T *list, int (__fastcall *compare)(T *, T *), T **out);
unsigned char __fastcall MscDeleteUnrefSsr(tagSYMBOL *sym);
int __fastcall MdmDataAlignment(tagSYMBOL *sym);
tagSYMBOL *__fastcall allocateSortedSsr(tagSYMBOL *sym);
unsigned char __fastcall MscShouldFillGapPartially(unsigned long offset, int align, int size, int fill);
int __fastcall MscCompareSymPriority(tagSYMLIST *a, tagSYMLIST *b);

// misc.obj: place the pending symbols of every segment in ToBeAllocatedSegs, segment by segment.
// @ 0x10122980 open 87% regalloc: the frame is 0x34 against 0x44 (values kept in registers where the original spills them)
tagSYMLIST *__fastcall MscAllocateSegments(tagSYMLIST *list)
{
    tagSYMLIST *tail = MscListGetTail(list);
    for (tagSYMLIST *entry = ToBeAllocatedSegs.value; entry; entry = entry->next) {
        tagSYMBOL *segment = entry->symbol;
        if (!segment->pending)
            continue;
        unsigned char deleted = 0;
        if (Ltcg.value && OptRef.value) {
            tagSYMLIST *p = segment->pending;
            while (p && !deleted) {
                tagSYMLIST *next = p->next;
                deleted = MscDeleteUnrefSsr(p->symbol);
                p = next;
            }
        }
        if (deleted)
            continue;
        tagSYMLIST *head;
        unsigned char kind = segment->kind;
        int reverse;
        if (kind == 1)
            reverse = 1;
        else if (kind <= 2)
            reverse = 0;
        else if (kind == 0x10)
            reverse = 1;
        else if (kind <= 4)
            reverse = 1;
        else if (kind == 0xe)
            reverse = 1;
        else if (kind <= 0x21)
            reverse = 0;
        else if (kind <= 0x24)
            reverse = 1;
        else
            reverse = 0;
        if (reverse) {
            head = 0;
            for (tagSYMLIST *p = segment->pending; p; ) {
                tagSYMLIST *next = p->next;
                p->next = head;
                head = p;
                p = next;
            }
        } else {
            head = MscMergeSort(segment->pending, MscCompareSymPriority, (tagSYMLIST **)0);
        }
        int m18 = -1, m28 = -1, m1c = -1, m0c = -1;
        while (head) {
            tagSYMBOL *sym = head->symbol;
            int align = MdmDataAlignment(sym);
            int mask = align - 1;
            int m2c;
            for (;;) {
                int off = segment->field_18;
                if (off & mask) {
                    m18 = -1;
                    m28 = -1;
                    int better = 0;
                    if (m0c != -1) {
                        int gap = off & mask;
                        if (gap && !(off & ((gap - 1) & mask)) && m0c <= gap)
                            better = 1;
                    }
                    m2c = m0c != -1 && !better;
                    if (m1c != -1 && ((align - off) & mask) < m1c)
                        break;
                    if (m2c && !MscShouldFillGapPartially(off, m1c, m1c, m0c))
                        break;
                    tagSYMLIST *p = head->next;
                    tagSYMLIST *before = head;
                    while (p) {
                        tagSYMBOL *sym2 = p->symbol;
                        int align2 = MdmDataAlignment(sym2);
                        int size2 = sym2->field_1c;
                        int need = size2 > align2 ? size2 : align2;
                        int fill;
                        if (m18 >= need)
                            m18 = size2 > align2 ? size2 : align2;
                        if (m28 >= align2)
                            m28 = align2;
                        if (m2c) {
                            fill = MscShouldFillGapPartially(off, align, size2, align2);
                        } else {
                            int x = (align - off) & mask;
                            int y = (align - size2 - off) & mask;
                            fill = !(off & (align2 - 1)) && y < x;
                        }
                        if (fill)
                            break;
                        before = p;
                        p = p->next;
                    }
                    if (p) {
                        before->next = p->next;
                        tagSYMBOL *alloc = allocateSortedSsr(p->symbol);
                        if (alloc && (alloc->flags & 0x480)) {
                            if (list)
                                tail->next = p;
                            else
                                list = p;
                            tail = p;
                        }
                        p->next = 0;
                        continue;
                    }
                    m1c = m18;
                    m0c = m28;
                }
                break;
            }
            tagSYMLIST *next = head->next;
            int skip = 0;
            int fillflag = 0;
            if (sym->flags & 0x20)
                fillflag = segment->field_4b == 7 && !(sym->flags & 0x200);
            tagSYMBOL *alloc = allocateSortedSsr(sym);
            if (fillflag && !alloc) {
                skip = 1;
            } else if (alloc && (alloc->flags & 0x480)) {
                if (list)
                    tail->next = head;
                else
                    list = head;
                tail = head;
            }
            head->next = 0;
            head = next;
            if (!head && !skip)
                segment->pending = 0;
        }
    }
    ToBeAllocatedSegs.value = 0;
    return list;
}

// ---- SymMakeEquiv - sym.obj ----

tagSYM *__fastcall SymFindEquiv(tagSYM *sym, TupleType type, unsigned long a, long b, tagSYM **out);
tagSYM *__fastcall SymNewEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
void __fastcall SymNewBaseEquiv(tagSYM *base, tagSYM *old, tagSYM *last);
void __fastcall SymInsertEquivAt(tagSYM *root, tagSYM *after, tagSYM *sym);
void __fastcall SSSetBESym(tagSYMBOL *sym, tagSYM *beSym);
void __fastcall ItfChangePasSymEquivBase(tagSYM *oldSym, tagSYM *newSym);
unsigned char __fastcall MscRestrictAlign(TupleType type, unsigned char alignment);
void __fastcall SymChangeAlignment(tagSYM *sym, unsigned char align);
int __fastcall InDPStubProcessing();

// sym.obj: the equivalence-class symbol for a symbol of `type` and `size` at `offset` past its own offset.
// @ 0x10148340 open 56% other: the gap-fill and equivalence-promotion blocks are only approximate; frame: the original's 8-aligned frame needs /Oy
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset)
{
    tagSYM *base = sym->base;
    long total = sym->offset + offset;
    TupleType ty;
    if (type.bits & 0xfff)
        ty.bits = type.bits & 0xfff;
    else
        ty.bits = size;
    tagSYM *out;
    tagSYM *found = SymFindEquiv(sym, type, ty.bits, total, &out);
    if (found)
        return found;

    tagSYM *nw = SymNewEquiv(sym, type, ty.bits, total);
    tagSYM *x = sym;
    int xoff = x->offset;
    int ebx = 0;
    int esi = 4;
    if (xoff > nw->offset || x->size + xoff < nw->size + nw->offset) {
        if (x->base->symbol) {
            esi = nw->size - xoff + nw->offset;
            unsigned char kind = nw->kind;
            int checked = kind == 3 || kind == 4 || kind == 5 || kind == 6;
            if (!checked && InDPStubProcessing())
                checked = 1;
            if (checked) {
                unsigned bt = type.BaseType();
                if (bt == 0xc || bt == 0xd || bt == 0xe) {
                    unsigned n = esi - 1;
                    if ((type.bits & 0xfff) <= 0x10 && n <= 0xf && (int)esi > 0 && !(esi & n))
                        x->size = esi;
                }
            } else if (x->size == 0) {
                x->size = esi;
                esi = 4;
            } else {
                // The symbol has no size of its own: take the one the new symbol needs.
                if (x->type.BaseType() != 6 && x->type.BaseType() != 7) {
                    SymInsertEquivAt(x, out, nw);
                    TupleType t2((TyBaseType)6, (unsigned short)esi, (TyFEAlign)ebx);
                    nw = SymNewEquiv(x, t2, esi, (long)out);
                }
                ItfChangePasSymEquivBase(x, nw);
                nw->symbol = x->symbol;
                SSSetBESym(x->symbol, 0);
                SSSetBESym(nw->symbol, nw);
                x->symbol = 0;
                SymNewBaseEquiv(nw, x, out);
                return nw;
            }
        }
    }
    if (nw->kind == 3 && nw->size > x->size && !nw->offset) {
        SymNewBaseEquiv(nw, x, out);
        unsigned a = nw->type.bits & 0xfff;
        if (a) {
            ebx = 0;
            for (unsigned v = a * 2 - 1; v; v >>= 1)
                ebx++;
        } else {
            ebx = 0;
            for (unsigned v = (unsigned)esi; v; v >>= 1)
                ebx++;
        }
        ebx++;
        SymChangeAlignment(nw, MscRestrictAlign(nw->type, (unsigned char)ebx));
        return nw;
    }
    nw->base = x;
    nw->nextEquiv = out->nextEquiv;
    out->nextEquiv = nw;
    return nw;
}





