// build: /O2 /Oy /Zc:wchar_t-
// FactCanonSort (factor.obj): weighs a pure expression tree bottom up and sorts the operands of its commutative
// operators by that weight, larger first. OptPureExpr runs it on the tree it returns, FactVar before its own sorts.
// The profile had it compiled for speed (each 1 << kind loads its 1 with a full move); its 8-aligned frame needs /Oy,
// and frame:align=on besides (docs/codegen.md, "The frame"). /Zc:wchar_t- types the assert's file name as
// `const unsigned short *`, as the public name of assert has it.
extern "C" void *__cdecl memset(void *, int, unsigned);
inline void *__cdecl operator new(unsigned, void *p) { return p; }
inline void __cdecl operator delete(void *, void *) {}
char *getmem(unsigned, unsigned);

class TupleType {
public:
    unsigned bits;              // bits 0..11: the size in bytes; bits 12..16: the base type (2 and 4: unsigned)
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM;

class Tuple {
public:
    void *vtable;
    Tuple *next;                // +0x04
    unsigned long opcode;       // +0x08
    unsigned char kind;         // +0x0c
    unsigned char flags;
    unsigned char allocationFlags;  // +0x0e: bit 0 once the tuple is allocated
    unsigned char condition;
    TupleType type;             // +0x10
    int field_14;
    unsigned weight;            // +0x18 (Tuple::prev): the sort weight while the tree is weighed
    unsigned operandFlags;      // +0x1c
    unsigned short line;
    unsigned short field_22;
    union {
        tagSYM *sym;            // +0x24 of a symbol leaf
        unsigned char mode;     // +0x24 of an instruction: 2 a pure expression
    };
    int field_28;
    int field_2c;
    Tuple *src;                 // +0x30: the operands; of a memory leaf, its base
    Tuple *dst;                 // +0x34: the results; of a memory leaf, its index

    Tuple *get_src();
    Tuple *get_dst();
    tagSYM *get_sym();
    unsigned long get_opcode();
    unsigned char get_kind();
    static Tuple *MakeIntConst(TupleType type, __int64 value);
};

// Tuple's accessors (tupleGetSet.obj, src/tupleGetSet/operands.cpp); the build inlines them.
Tuple *Tuple::get_src() { return src; }
Tuple *Tuple::get_dst() { return dst; }
tagSYM *Tuple::get_sym() { return sym; }
unsigned long Tuple::get_opcode() { return opcode; }
unsigned char Tuple::get_kind() { return kind; }

// The symbol behind a register or temporary operand.
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;          // +0x18: the single tuple that defines it, when it has one
};

unsigned __fastcall OptHashNode(Tuple *t);
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
extern TupleType g_103e7354;                // an integer type, set at startup
extern __declspec(thread) Tuple *tls_7bc;   // recycled tuples of 0x30 bytes

// Tuple kinds: 1 and 2 are symbol leaves, 5 and 6 memory leaves, 7 and 8 constants; 1..11 are leaves, the rest
// instructions (14 a call, 0x12 an intrinsic).
#define IS_SYM_LEAF(t) ((1 << (t)->get_kind()) & 6)
#define IS_MEM_LEAF(t) ((1 << (t)->get_kind()) & 0x60)
#define IS_LEAF(t) ((1 << (t)->get_kind()) & 0xffe)
#define IS_CONST(t) ((1 << (t)->get_kind()) & 0x180)

#define DEFINITION(t) ((t)->get_sym()->definition)
#define HAS_DEF(t) ((t) && IS_SYM_LEAF(t) && DEFINITION(t))

// The weight: bits 24..31 the Sethi-Ullman number, 16..23 the node count, 0..15 the hash (OptHashNode).
#define WEIGHT_COUNT(t) (((t)->weight >> 16) & 0xff)
#define WEIGHT_SU(t) ((t)->weight >> 24)

// The callees below are the ones the profile inlined into FactCanonSort. They stay calls in this build; their bodies
// are here so that c2force can inline them (see the marker).

// tuple.obj's Tuple::MakeIntConst (0x100ae7a0). The first 0x24 bytes of a tuple, as its constructors see them, stand
// in a class of their own: the view of Tuple above is larger than the 0x30 bytes of an integer constant.
class TupleHead {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    char field_14[0x10];
    TupleHead(unsigned char k) : kind(k) {}
};
class IntConstTuple : public TupleHead {
    virtual int virtual_function_to_aid_debuggability();
public:
    int field_24;
    __int64 ival;               // +0x28
    IntConstTuple() : TupleHead(7) {}
};

Tuple *Tuple::MakeIntConst(TupleType type, __int64 value)
{
    Tuple *p = tls_7bc;
    if (p) {
        tls_7bc = p->next;
        memset(p, 0, sizeof(IntConstTuple));
    } else {
        p = (Tuple *)getmem(0, sizeof(IntConstTuple));
    }
    p->allocationFlags |= 1;
    IntConstTuple *t = ::new(p) IntConstTuple;
    t->opcode = 0x4f7;
    t->type = type;
    int shift = (8 - (type.bits & 0xfff)) * 8;
    unsigned base = (type.bits >> 12) & 0x1f;
    if (base == 2 || base == 4)
        t->ival = value & (~0ULL >> shift);
    else
        t->ival = (value << shift) >> shift;
    return (Tuple *)t;
}

// optimize.obj's OptCmpHashVal (0x100aabb0): larger weights first. Spelled with three returns it compiles alone to
// the same instructions as src/optimize/cmphash.cpp's spelling; only this one, inlined, leaves the single unsigned
// compare of the original's merge.
int OptCmpHashVal(Tuple *a, Tuple *b)
{
    unsigned x = a->weight, y = b->weight;
    if (x < y)
        return 1;
    if (x == y)
        return 0;
    return -1;
}

// The dummy element a merge links behind. For tuples it is a fresh integer constant, made again for each merge
// (MscMergeSort<Tuple>, 0x1016ede0); the instances for other lists keep a T on the stack (merge<tagWRAPLST>,
// src/unwindmd/wrap_lists.cpp).
inline Tuple *MscDummy(Tuple *) { return Tuple::MakeIntConst(g_103e7354, 0); }

// The merge of two sorted runs, as src/unwindmd/wrap_lists.cpp has it: stable, a tie takes the left run's element.
template<class T>
T *merge(T *left, T *right, int (*compare)(T *, T *), T **last)
{
    T *head = MscDummy(left);
    T *tail = head;
    while (left) {
        if (!right)
            break;
        if (compare(left, right) <= 0) {
            tail->next = left;
            tail = left;
            left = left->next;
        } else {
            tail->next = right;
            tail = right;
            right = right->next;
        }
    }
    if (right)
        tail->next = right;
    else
        tail->next = left;
    while (tail->next)
        tail = tail->next;
    *last = tail;
    return head->next;
}

// MscMergeSort (0x1016ede0 for tuples): a bottom-up merge sort of a linked list, runs of 1, 2, 4, ... elements merged
// in pairs until one run is left. Stable.
template<class T>
T *MscMergeSort(T *list, int (*compare)(T *, T *), T **last)
{
    T *head = MscDummy(list);
    T *left = 0, *right = 0, *tail = 0;
    head->next = list;
    for (int k = 1; left != head->next && right != head->next; k *= 2) {
        T *prev = head;
        T *p = head->next;
        while (p) {
            T *q = left = p;
            for (int i = 1; q->next && i < k; i++)
                q = q->next;
            right = q->next;
            if (!right) {
                prev->next = left;
                tail = q;
                break;
            }
            q->next = 0;
            q = right;
            for (int i = 1; q->next && i < k; i++)
                q = q->next;
            p = q->next;
            q->next = 0;
            prev->next = merge(left, right, compare, &tail);
            prev = tail;
        }
    }
    if (last)
        *last = tail;
    return head->next;
}

// optimize.obj's OptNodeComplexity (no kept copy in this DLL; src/optimize/leftweight.cpp, OptLeftWeightTree's file,
// has the same body): the Sethi-Ullman number, the node count and the hash.
static unsigned OptNodeComplexity(Tuple *t)
{
    unsigned su, count;
    if (IS_LEAF(t)) {
        su = 0;
        count = !IS_CONST(t);
    } else {
        Tuple *s = t->get_src(), *next;
        if (s) {
            count = WEIGHT_COUNT(s) + 1;
            su = WEIGHT_SU(s);
            for (s = s->next; s; s = next) {
                next = s->next;
                count += WEIGHT_COUNT(s);
                if (WEIGHT_SU(s) > su)
                    su = WEIGHT_SU(s) + 1;
                else if (WEIGHT_SU(s) == su)
                    su++;
            }
        } else {
            su = 0;
            count = 0;
        }
        if (t->get_kind() == 0xe)
            su += 7;
        else if (t->get_kind() == 0x12)
            su += 5;
    }
    return (su << 24) | ((unsigned char)count << 16) | (OptHashNode(t) & 0xffff);
}

// @ 0x100ac2c0 open 26% inline: the profile inlined MscMergeSort<Tuple> (with merge, Tuple::MakeIntConst and the
// comparator) and OptNodeComplexity at both calls (forced, with frame align on: 1289 bytes against the original's
// 1533 + 264 cold, 70%); frame: the original's 8-aligned frame, which this build gives only with frame align on;
// cse: the original recomputes 1 << kind for every kind test and tests it with and; speed: the hot leaf count is a
// set-on-condition there, the carry form here; layout: the merge sort's loops are not rotated there, and the
// profile's block order and cold area; regalloc
void FactCanonSort(Tuple *t)
{
    if (IS_LEAF(t))
        return;
    for (Tuple *s = t->get_src(); s; s = s->next) {
        if (IS_SYM_LEAF(s) && DEFINITION(s)) {
            // A temporary stands for its defining node when that node belongs to the pure tree (weighed already),
            // and weighs nothing otherwise.
            if (DEFINITION(s)->mode == 2)
                s->weight = DEFINITION(s)->weight;
            else
                s->weight = 0;
        } else if (IS_MEM_LEAF(s) && (HAS_DEF(s->get_src()) || HAS_DEF(s->get_dst()))) {
            // Memory through temporaries: the weights of the base's and the index's definitions, or'ed.
            s->weight = 0;
            if (HAS_DEF(s->get_src()))
                s->weight = DEFINITION(s->get_src())->weight;
            if (HAS_DEF(s->get_dst()))
                s->weight |= DEFINITION(s->get_dst())->weight;
        } else if (!IS_LEAF(s)) {
            FactCanonSort(s);
        } else {
            s->weight = OptNodeComplexity(s);
        }
    }
    for (Tuple *d = t->get_dst(); d; d = d->next)
        if (IS_MEM_LEAF(d) && HAS_DEF(d->get_src()))
            d->weight = DEFINITION(d->get_src())->weight;
    switch (t->get_opcode()) {
    case 0x52c: case 0x52e: case 0x531: case 0x532: case 0x533: case 0x53f: case 0x540: {
        // The commutative operators (Tuple::IsOpcodeCommutative's set).
        bool had = t->get_src() != 0;
        t->src = MscMergeSort(t->get_src(), OptCmpHashVal, (Tuple **)0);
        if (had != (t->src != 0))
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\factor.c", 0x375);
        break;
    }
    }
    t->weight = OptNodeComplexity(t);
}
