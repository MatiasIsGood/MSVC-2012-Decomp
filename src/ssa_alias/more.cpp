// More SSA peepholes, late rewrites and hash-table helpers.

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple;
struct tagBLOCK { int field_0; int field_4; Tuple *field_8; };
struct tagFUNC {
    int field_0;
    int field_4;
    Tuple **head;
    Tuple *first;
    int opcode;
};
enum tagMEMPOOL { MP_0 = 0, MP_2 = 2, MP_0x1a = 0x1a, MP_0x1b = 0x1b };
enum SSA_CONTEXT { SSA_CONTEXT_ONE = 1, SSA_CONTEXT_TWO = 2 };

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    union { Tuple *prev; int field_18; };
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    char tail[0x64];                                // 0x38..0x9b, including field_3d at 0x3d
    int field_9c;                                   // 0x9c

    void set_ssa_DefNo(unsigned value);
    static Tuple *PrependDst(Tuple *t, Tuple *a);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *ReplaceAndUnlinkDst(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *MakeUnary(unsigned opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakePhi(TupleType type);
    static Tuple *AppendSrc(Tuple *t, Tuple *a);
    static Tuple *AppendDst(Tuple *t, Tuple *a);
    static void Free(Tuple *t);
};

struct tagOPTRENAME {
    int state;                                      // 0x00; 3 means killed
    void *field_4;                                  // 0x04; a bit vector with field_b8
    int field_8;                                    // 0x08
    int field_c;                                    // 0x0c
    int field_10;                                   // 0x10
};

void __fastcall SsaOptPushDef(Tuple *t, SSA_CONTEXT ctx, Tuple *a, int hash);
Tuple *__fastcall SsaRewriteAliasedDef(Tuple *t, Tuple **out);
Tuple *__fastcall SsaRewriteAliasedUse(Tuple *t, Tuple *a, Tuple *b);
Tuple *__fastcall SsaRewriteAndStoreForward(Tuple *t, Tuple *a, Tuple *b, int arg, Tuple **out);
tagOPTRENAME *__fastcall SsaOptCheckAssociateDef(tagOPTRENAME *ren, Tuple *t, Tuple *a, tagBLOCK *block, int arg);
int __fastcall SsaOptHshLeaf(Tuple *t);
tagOPTRENAME *__fastcall SsaOptTos(int hash, Tuple *t);
unsigned long __fastcall MapOpcode(unsigned long op);
int __fastcall SsaDetermineIndirBucket(Tuple *t);
int __fastcall SsaOptLookupIndir(Tuple *t, int bucket);
char *__fastcall getmem(unsigned pool, unsigned size);
int __fastcall FbvTestBit(void *bv, void *bit);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaBuildIndirBvs(tagFUNC *func);
bool __fastcall SsaIsIndirRangeChecked(Tuple *t, tagBLOCK *block, unsigned value, bool flag);
void __fastcall SsaAllocateForwardVects();
void __fastcall SsaFillForwardVects(tagFUNC *func);
void __fastcall InsertAfter(Tuple *where, Tuple *t);

extern __declspec(thread) int tls_114b8;
extern __declspec(thread) void *tls_114bc;
extern __declspec(thread) int tls_114dc;
extern __declspec(thread) int tls_114e0;
extern __declspec(thread) void *tls_114cc;

// Return the phi's new definition after rewriting each incoming value.
// @ 0x10158720 forced frame align pad
Tuple *__fastcall SsaRewritePhiLval(Tuple *t, Tuple *a, Tuple *c, int d, Tuple **out)
{
    Tuple::PrependDst(t, c);
    SsaOptPushDef(t, SSA_CONTEXT_TWO, c, d);
    Tuple *p = t->src;
    while (p) {
        Tuple *next = p->next;
        Tuple *def = SsaRewriteAliasedDef(p->prev, out);
        SsaRewriteAliasedUse(t, p, def);
        p = next;
    }
    return c;
}

// Rewire an rvalue's use to a definition, using the profile's cold path when it has an associate.
// @ 0x1008f1a0 open other: the original has a cold block for the associate-def call and hoists the TLS flag read; the build keeps both in the main path
void __fastcall SsaOptWireRvalUse(Tuple *t, Tuple *t2, int arg, tagBLOCK *block, tagOPTRENAME *ren)
{
    if (tls_114b8)
        ren = SsaOptCheckAssociateDef(ren, t, t2, block, arg);
    if (ren) {
        void *bv = (void *)((char *)ren->field_4 + 0xb8);
        if (FbvTestBit((void *)t2->field_9c, bv)) {
            if (t->field_18 != ren->field_8) {
                t->field_18 = ren->field_8;
                ++ren->field_10;
            }
        }
    }
}

struct RangeEntry {
    RangeEntry *next;                               // 0x00
    Tuple *tuple;                                   // 0x04
    int field_8;                                    // 0x08
    int field_c;                                    // 0x0c
    unsigned char field_10;                         // 0x10
};

// Hash the leaves of the indirect range list, then decide for each whether it is range checked.
// @ 0x1017b7f0 open schedule: the original walks the list twice with the TLS base kept in edi, the build reloads it between the walks
void __fastcall SsaOptRangeCheck(tagFUNC *func)
{
    RangeEntry *p = (RangeEntry *)tls_114bc;
    while (p) {
        p->field_c = SsaOptHshLeaf(p->tuple);
        p = p->next;
    }
    SsaBuildIndirBvs(func);
    p = (RangeEntry *)tls_114bc;
    while (p) {
        bool checked = SsaIsIndirRangeChecked(p->tuple, (tagBLOCK *)p->field_8,
                                              p->field_c, p->field_10 != 0);
        unsigned char mask = ((unsigned char)checked ^ p->tuple->tail[5]) & 1;
        p->tuple->tail[5] ^= mask;
        p = p->next;
    }
}

struct IndirEntry {
    int field_0;
    int id;
    Tuple *tuple;
};
extern __declspec(thread) IndirEntry **tls_1148c;
extern __declspec(thread) int tls_1149c;

// Look up an indirect tuple, inserting a fresh entry with a new serial number when absent.
// @ 0x1017bc10 forced shrinkwrap off
int __fastcall SsaOptHshIndir(Tuple *t)
{
    int bucket = SsaDetermineIndirBucket(t);
    int found = SsaOptLookupIndir(t, bucket);
    if (found)
        return found;
    IndirEntry *e = (IndirEntry *)getmem(0x17, 0xc);
    e->tuple = t;
    e->field_0 = (int)tls_1148c[bucket];
    ++tls_1149c;
    e->id = tls_1149c;
    tls_1148c[bucket] = e;
    return tls_1149c;
}

// Drop phi definitions that have no real uses, unlinking their source and destination lists.
// @ 0x1008edb0 open other: the original drives the walk from a handle in func->field_8 with several shared block ends, the build uses an ordinary pointer walk
void __fastcall SsaRemoveDeadPhis(tagFUNC *func)
{
    Tuple *q = *func->head;
    while (q) {
        bool remove = false;
        if (func->opcode == 0x529 && q == func->first) {
            q = *(Tuple **)q;
            if (!q)
                break;
            if (((Tuple *)q->block)->next == (Tuple *)q->field_24)
                remove = true;
        }
        if (!remove && q->field_24 & 1) {
            q->condition = (unsigned char)q->field_24;
            q = q->next;
            continue;
        }
        if (q->src)
            q->src->next = q->next;
        if (q->prev)
            ((Tuple *)q->prev)->src = q->src;
        q->src = 0;
        q->prev = 0;
        SsaRemoveAllUses(q);
        Tuple::Free(q);
        q = q->next;
    }
}

// Rewrite an aliased use, changing the leaf type and opcode of the instruction that reads it.
// @ 0x1008d6f0 forced reg _copy$1 ebx; reg _t$1 edi; frame align pad
Tuple *__fastcall SsaRewriteAliasedUse(Tuple *t, Tuple *b, Tuple *c)
{
    TupleType type;
    Tuple *copy = Tuple::Copy(c, MP_0);
    copy->set_ssa_DefNo(0);
    copy->field_14 &= ~3;
    copy->prev = c;
    if (t->opcode != 0x529) {
        type = b->type;
        Tuple::ChangeLeafType(copy, type);
    }
    if (t->opcode == 0x512)
        t->opcode = MapOpcode(0x510);
    return Tuple::ReplaceSrc(t, b, copy);
}

// Blocks are held in a list with a sentinel head: next is the first field, the walk flag is at 0x18.
struct FwdBlock {
    FwdBlock *next;                                 // 0x00
    char pad[0x14];                                 // 0x04..0x17
    int field_18;                                   // 0x18
};
void __fastcall SsaComputeForwardVectSizes(FwdBlock *first);

// Allocate the forward-edge vectors and fill them, clearing the low flag on each block on the way.
// @ 0x10168f10 open frame: the original reserves a stack slot with push ecx and calls SsaFillForwardVects without tail-merging; the build does neither
void __fastcall SsaComputeForwardEdges(tagFUNC *func)
{
    int count = tls_114dc + 2;
    tls_114e0 = count;
    tls_114cc = getmem(0x1a, (tls_114dc + 2) * 12);
    FwdBlock *p = (FwdBlock *)func->head;
    while (p) {
        p->field_18 &= ~1;
        p = p->next;
    }
    SsaComputeForwardVectSizes(((FwdBlock *)func->head)->next);
    SsaAllocateForwardVects();
    p = (FwdBlock *)func->head;
    while (p) {
        p->field_18 &= ~1;
        p = p->next;
    }
    SsaFillForwardVects(func);
}

// Rewrite a non-phi lvalue: first try the forward store, then push a definition and build a new unary.
// @ 0x101acf80 open frame: the original spills all four arguments to a frame with push ebp, the build keeps two in registers
Tuple *__fastcall SsaRewriteNonPhiLval(Tuple *t, Tuple *a, Tuple *b, int d, Tuple **out)
{
    Tuple *stored = SsaRewriteAndStoreForward(t, a, b, d, out);
    if (stored)
        return stored;
    SsaOptPushDef(t, SSA_CONTEXT_TWO, b, d);
    Tuple::ReplaceAndUnlinkDst(t, a, b);
    Tuple *copy = Tuple::Copy(b, MP_0);
    copy->set_ssa_DefNo(0);
    copy->field_14 &= ~3;
    copy->prev = b;
    TupleType type = a->type;
    Tuple *unary = Tuple::MakeUnary(0x510, type, a, copy, InsertAfter, t);
    a->src = unary;
    return b;
}
