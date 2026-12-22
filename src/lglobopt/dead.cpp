// Dead-store elimination: find instructions whose destination is never read and remove them,
// then re-scan for stores that have to be replaced by a probe so their targets still get defined.
#include "accessors.h"

CHECKED_READ(kind)

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *vtable;               // 0
    Tuple *next;                // 4
    int opcode;                 // 8
    unsigned char kind;         // 0xc
    unsigned char flags;        // 0xd
    unsigned char field_e;      // 0xe
    unsigned char condition;    // 0xf
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    void *block;                // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;    // 0x22
    union { int field_24; void *sym; };   // 0x24
    union { int field_28; void *reg; };   // 0x28
    int field_2c;               // 0x2c
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34

    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char flag);
    static Tuple *MakeInstr(unsigned long op, TupleType type,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeReg(unsigned long reg, TupleType type, void *a, void *b);
    static Tuple *MakeRegSet(struct tagBV *bv);
    static void AppendDst(Tuple *t, Tuple *dst);
    static void AppendSrc(Tuple *t, Tuple *src);
    static void InsertBefore(Tuple *where, Tuple *t);
};

struct tagBV;
struct tagFUNCBODY { char pad[0x1c]; Tuple *first; };
struct tagFUNC { char pad[8]; tagFUNCBODY **body; };

struct tagTUPLIST { tagTUPLIST *next; tagTUPLIST *field_4; };
struct tagSYMLIST { tagSYMLIST *next; tagSYMLIST *field_4; };

template<class T> T *__fastcall MscListNew(int size, T **freeList);
template<class T> void __fastcall MscListUnlink(T *node, T **head);
template tagSYMLIST *__fastcall MscListNew<tagSYMLIST>(int, tagSYMLIST**);
template void __fastcall MscListUnlink<tagTUPLIST>(tagTUPLIST*, tagTUPLIST**);

int __fastcall LmdIsSpecialInstr(Tuple *t);
int __fastcall LgoCanDeleteTup(Tuple *t);
void __fastcall LgoMarkTreeVisited(Tuple *t, tagTUPLIST **head);
tagBV *__fastcall BvAllocPbv(int pool);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void freemem(int pool);
extern int NoCodeGenPass;
extern __declspec(thread) int tls_0;                 // base of the compiler's thread state

enum { POOL_TUPLELIST = 8 };

// The opcodes that a store must keep even when its result looks unused.
static __forceinline bool keepOpcode(unsigned long op)
{
    return op == 0x574 || op == 0x58f || op == 0x583 || op == 0x571 || op == 0x56f || op == 0x573;
}

// Insert an instruction that defines every register, so a dead store still has a use.
static void insertProbe(Tuple *at)
{
    Tuple *instr = Tuple::MakeInstr(0x3eb, TupleType(), Tuple::InsertBefore, at);
    Tuple *reg = Tuple::MakeReg(0x4fb, TupleType(), 0, 0);
    Tuple::AppendDst(instr, reg);
    tagBV *bv = BvAllocPbv(POOL_TUPLELIST);
    *(unsigned char *)((char *)bv + 4) = 1;
    for (unsigned i = 0x70; i <= 0x7f; ++i)
        SbvSetBit(bv, i);
    Tuple::AppendSrc(instr, Tuple::MakeRegSet(bv));
}

// @ 0x1007bb90 open 64% layout: the original is a profiled 828-byte pass whose cold blocks were moved to 0x102c94f5; plain compilation cannot reproduce its block placement or register allocation
void __fastcall LgoDeadCode(tagFUNC *func)
{
    unsigned char *tls = (unsigned char *)&tls_0;
    *(tagSYMLIST **)(tls + 0xed2c) = 0;
    tagSYMLIST *kill = 0;
    int changed = 0;

    // First pass: collect the stores that LgoCanDeleteTup says can go.
    for (Tuple *t = (*func->body)->first; t; t = t->next) {
        if (Read_kind(t) == 0x15) {
            if (t->opcode == 0x555) { changed = 1; continue; }
            if (!keepOpcode((unsigned)t->opcode)) continue;
        } else {
            if ((unsigned char)t->sym) continue;
            if (!(t->flags & 1)) continue;
            if (Read_kind(t) == 0x15) {
                if (t->opcode == 0x555) continue;
                if (!keepOpcode((unsigned)t->opcode)) continue;
            }
            if ((unsigned)t->opcode == 0x577) {
                // record below
            } else {
                if (t->opcode == 0x54e || t->opcode == 0x54d ||
                    t->opcode == 0x54c || t->opcode == 0x547) continue;
                if (Read_kind(t) == 0x14) {
                    // handled by the second pass
                } else {
                    if (*(int *)(tls + 0x114c8)) {
                        if (*(unsigned char *)((char *)t + 0x25) == 0x12) continue;
                        if (!keepOpcode((unsigned)t->opcode)) continue;
                    }
                    if (Read_kind(t) == 0x11 || Read_kind(t) == 0xe) continue;
                    if (Read_kind(t) == 0x15) {
                        if (t->opcode == 0x555) continue;
                        if (!keepOpcode((unsigned)t->opcode)) continue;
                    }
                    if (Read_kind(t) == 0xf) continue;
                    if (LmdIsSpecialInstr(t)) continue;
                    if (Tuple::QuerySideEffectHelper(t, 0)) continue;
                }
            }
        }
        if (Read_kind(t) != 0x15 && Read_kind(t) != 0x14 && !LgoCanDeleteTup(t)) continue;
        tagSYMLIST *node = MscListNew<tagSYMLIST>(8, (tagSYMLIST **)(tls + 0xed2c));
        node->next = kill;
        node->field_4 = (tagSYMLIST *)t;
        kill = node;
    }

    // Work list: mark each candidate's tree visited and move it to the dead list.
    tagTUPLIST *work = (tagTUPLIST *)kill;
    while (work) {
        tagTUPLIST *node = work;
        MscListUnlink<tagTUPLIST>(node, &work);
        LgoMarkTreeVisited((Tuple *)node->field_4, &work);
        tagSYMLIST *head = *(tagSYMLIST **)(tls + 0xed2c);
        node->next = (tagTUPLIST *)head;
        *(tagSYMLIST **)(tls + 0xed2c) = (tagSYMLIST *)node;
    }

    // Second pass: stores that cannot simply go are replaced by a probe that defines the register.
    for (Tuple *u = (*func->body)->first; u; u = u->next) {
        if (*(unsigned char *)u->sym) continue;
        if (!(u->flags & 1)) continue;
        if (Read_kind(u) == 0x15) {
            if (u->opcode == 0x555) continue;
            if (!keepOpcode((unsigned)u->opcode)) continue;
        }
        if (u->opcode == 0x529 || u->opcode == 0x52a) continue;
        Tuple *dst = u->dst;
        if (!dst) continue;
        if ((unsigned char)dst->sym == 0 || !(dst->flags & 1) || Read_kind(dst) != 1) continue;
        unsigned long field = (unsigned long)dst->field_24 & 0xfff;
        if (dst->opcode == 0x529 || dst->opcode == 0x52a) continue;
        if (field > 0x10) continue;
        insertProbe(u);
    }
    freemem(POOL_TUPLELIST);
}
