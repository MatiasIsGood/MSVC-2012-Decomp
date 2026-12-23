// Works out how often a loop runs, from the comparison at its end (globlopt.obj).

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
struct tagBV;
struct tagFUNC;

struct tagSYM {
    unsigned char field_0[0x20];
    unsigned long key;              // 0x20
};

class TupleType {
public:
    unsigned bits;                  // bits 0 to 11: the size, 12 to 16: what kind of type it is
    unsigned Base() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c: 7 an integer constant
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    unsigned char field_14[0x24 - 0x14];
    tagSYM *sym;                    // 0x24
    __int64 value;                  // 0x28: an integer constant's value
    Tuple *src;                     // 0x30

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *UseLeaf(Tuple *t);
    static void Free(Tuple *t);
    static void SwapSrcs(Tuple *t);
    static void ReverseCBranch(Tuple *t);
    static void Remove(Tuple *t, int);
    static void RemoveBranch(Tuple *t);
};

struct tagBLOCK;
struct ExitList {
    tagBLOCK *block;                // 0x00
    ExitList *next;                 // 0x04
};

struct tagLOOP {
    unsigned char field_0[0x14];
    tagBLOCK *first;                // 0x14
    tagBLOCK *last;                 // 0x18
    unsigned char field_1c[8];
    ExitList *exits;                // 0x24
    Tuple *count;                   // 0x28: how often the loop runs, or none
    Tuple *compare;                 // 0x2c: the comparison that ends it
};

unsigned char LoptHasContinue(tagLOOP *loop);
Tuple *LoptLoopTailCompare(tagBLOCK *block, Tuple **branch);
unsigned char LoptIsInductionVariable(Tuple *t);
unsigned char LoptIsRegionConstant(Tuple *t);
Tuple *LoptFinishLoopCount(tagLOOP *loop, Tuple *iv, Tuple *compare, Tuple *bound, Tuple *branch, unsigned char *mayWrap);
int LoptConsistentTypes(Tuple *t);
void SbvSetBit(tagBV *bv, unsigned long bit);
void GoptDeleteFlowArc(tagBLOCK *from, tagBLOCK *to, tagFUNC *func, int);
void PogoTupCondToUncondBranch(Tuple *branch, int);

extern __declspec(thread) int tls_1073c;            // 2 while a recorded profile is used

// The thread's state from offset 8 on, reached through its own address.
struct ThreadState {
    unsigned char field_8[0xdd9c];
    tagBV *countedIVs;              // 0xdda4 of the thread's block
};
extern __declspec(thread) ThreadState tls_8;

// @ 0x1015d1e0 open
unsigned char LoptCalcLoopCount(tagLOOP *loop, tagFUNC *func)
{
    tagBLOCK *first = loop->first;
    tagBLOCK *last = loop->last;
    Tuple *branch = 0;
    Tuple *compare = 0;
    unsigned char runs = 1;
    int exitCount = 0;
    ExitList *exit = loop->exits;
    if (exit && exit->block == last) {
        for (; exit; exit = exit->next)
            exitCount++;
        if (exitCount == 1 && !LoptHasContinue(loop)) {
            compare = LoptLoopTailCompare(last, &branch);
            if (compare) {
                int known = 0;
                if (LoptIsInductionVariable(compare->src) && LoptIsRegionConstant(compare->src->next)) {
                    known = 1;
                } else if (LoptIsInductionVariable(compare->src->next) && LoptIsRegionConstant(compare->src)) {
                    Tuple::SwapSrcs(compare);
                    Tuple::ReverseCBranch(branch);
                    known = 1;
                }
                if (known) {
                    Tuple *iv = compare->src;
                    Tuple *bound = Tuple::Copy(iv->next, MEMPOOL_DEFAULT);
                    if (LoptIsRegionConstant(bound) && ((1 << bound->type.Base()) & 0x1e)) {
                        unsigned char mayWrap;
                        Tuple *count = LoptFinishLoopCount(loop, iv, compare, bound, branch, &mayWrap);
                        if (count) {
                            if (count->kind == 7 && (count->value == 0 || count->value == 1)) {
                                Tuple::Free(count);
                                runs = 0;
                            } else {
                                loop->count = Tuple::UseLeaf(count);
                                if (((unsigned short)iv->type.bits & 0xfff) < 8 && LoptConsistentTypes(iv) && !mayWrap) {
                                    ThreadState *state = &tls_8;
                                    __assume(state != 0);
                                    SbvSetBit(state->countedIVs, iv->sym->key);
                                }
                                loop->compare = compare;
                                return runs;
                            }
                        }
                    }
                }
            }
        }
    }
    loop->count = 0;
    if (!runs) {
        Tuple::Remove(compare, 0);
        if (tls_1073c)
            PogoTupCondToUncondBranch(branch, 0);
        else
            Tuple::RemoveBranch(branch);
        GoptDeleteFlowArc(last, first, func, 0);
        loop->exits = 0;
        return runs;
    }
    loop->compare = compare;
    return runs;
}
