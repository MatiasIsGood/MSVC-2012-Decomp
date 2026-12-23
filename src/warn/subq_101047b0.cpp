// @ 0x101047b0 open 38%
// WrnUninitGenKill: for each block, computes the generated and killed symbol sets
// of the "uninitialized variable" warning pass as bit vectors, walking the tuples
// backwards and marking the operands of the data addresses.

struct tagSBV;
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    signed char pool;               // 0x04
};
struct tagSBV {
    unsigned bucket;                // 0x00: the value with the low 6 bits cleared
    unsigned bits;                  // 0x04
    unsigned bits2;                 // 0x08
    tagSBV *next;                   // 0x0c
};
struct tagSYM {
    char field_0[0x38];
    int field_38;                   // 0x38
    char field_3c[8];
    unsigned field_44;              // 0x44
};
class Tuple {
public:
    char field_0[4];
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char field_e[6];
    unsigned long type;             // 0x10
    char field_14[4];
    Tuple *prev;                    // 0x18
    char field_1c[4];
    unsigned short line;            // 0x20
    unsigned short field_22;
    unsigned char field_24;         // 0x24
    unsigned char field_25;         // 0x25
    char field_26[0xa];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    char field_3c[4];
    char field_40[8];
    unsigned short field_48;        // 0x48
};
struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    char field_8[0x10];
    unsigned field_18;              // 0x18
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
    char field_24[8];
    tagBV *gen;                     // 0x2c
    tagBV *kill;                    // 0x30
};
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC { char field_0[8]; tagFLOWGRAPH *graph; };

struct ThreadState {
    char field_0[0x5ec];
    tagBV *freeBv;                  // 0x5ec: free bit vectors
    char field_5f0[0x11558 - 0x5f0];
    tagSYM **symtab;                // 0x11558
};
extern __declspec(thread) ThreadState tls_0;
extern const __int64 BIT_masks[];
extern const __int64 BIT_clear_masks[];
extern const __int64 g_100013b4[];
extern const __int64 g_100011b4[];
extern int g_103f9834;

char *__fastcall getmem(int pool, unsigned size);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
void __fastcall SbvFreeNode(tagBV *bv, tagSBV *node);
int __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
tagBLOCK *__fastcall FindBlock(Tuple *t);
Tuple *__fastcall FindNextOpcode(Tuple *t, unsigned long opcode);
Tuple *__fastcall FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
int __fastcall SSGetIsOutlined(tagSYM *sym);
int __fastcall SSGetWpaAnalysis(tagSYM *sym);
int __fastcall WrnFindOnSymList(tagSYM *sym, void *list);
void __fastcall WrnRemoveFromSymList(tagSYM *sym, void *list);
void __fastcall WrnUninitGenKillSrcDataAddr(Tuple *t, tagBV *gen, tagBV *kill);
void __fastcall WrnUninitGenKillSrcSym(Tuple *t, tagBV *gen, tagBV *kill, int);
void __fastcall WrnUninitGenKillDefAll(Tuple *t, tagBV *gen, tagBV *kill, unsigned);
int __fastcall WrnUninitGenKillIntrinsic(Tuple *t, tagBV *gen, unsigned, void *);
void __fastcall WrnUninitGenKillCatch(Tuple *t, tagBV *kill, int);

// A bit vector for one block, from the thread's free list.
static __forceinline tagBV *NewBv()
{
    tagBV *bv = tls_0.freeBv;
    if (bv) {
        tls_0.freeBv = bv->nextFree;
        bv->nextFree = 0;
    } else {
        bv = (tagBV *)getmem(9, 8);
        bv->pool = 9;
    }
    return bv;
}

// Adds `value` to the set.
static __forceinline void AddBit(tagBV *bv, unsigned value)
{
    unsigned bucket = value & 0xffffffc0;
    unsigned bit = value & 0x3f;
    for (tagSBV *p = bv->head; p; p = p->next) {
        if (p->bucket == bucket) {
            p->bits &= (unsigned)BIT_clear_masks[bit];
            p->bits2 &= (unsigned)g_100011b4[bit];
            if ((p->bits | p->bits2) == 0)
                SbvFreeNode(bv, p);
            return;
        }
        if (p->bucket < bucket)
            break;
    }
    tagSBV *node = SbvAlloc(bv);
    node->bucket = bucket;
    node->next = bv->head;
    bv->head = node;
    node->bits |= (unsigned)BIT_masks[bit];
    node->bits2 |= (unsigned)g_100013b4[bit];
}

void __fastcall WrnUninitGenKill(tagFUNC *f, unsigned long zerotrip)
{
    for (tagBLOCK *b = f->graph->last; b; b = b->prev) {
        tagBV *gen = b->gen;
        if (!gen) {
            gen = NewBv();
            b->gen = gen;
        }
        tagBV *kill = b->kill;
        if (!kill) {
            kill = NewBv();
            b->kill = kill;
        }
        if (!(b->field_18 & 1))
            continue;
        for (Tuple *t = b->last->prev; t != b->first; t = t->prev) {
            int op = t->opcode;
            if (op == 0x5a3) {
                // gen/kill for one operand pair
            } else if (op == 0x5a4) {
                //
            } else if (op == 0x5ae) {
                //
            }
            if (!(t->flags & 1))
                continue;
            t->field_24 = 0;
            if (t->kind == 0x15) {
                // a call: the destination leaves
            } else if (op == 0x57e) {
                WrnUninitGenKillIntrinsic(t, gen, zerotrip, 0);
            } else if (t->kind == 0x12) {
                WrnUninitGenKillCatch(t, kill, 0);
            }
            for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
                if (leaf->kind != 2)
                    continue;
                tagSYM *sym = (tagSYM *)leaf->field_26;   // overlapping header
                AddBit(kill, (unsigned)sym->field_38);
            }
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
                if (leaf->kind == 2) {
                    tagSYM *sym = (tagSYM *)leaf->field_26;
                    if (sym->field_38 != 0)
                        AddBit(gen, sym->field_38);
                } else if (leaf->kind == 3) {
                    AddBit(gen, (unsigned)(__int64)leaf);
                }
            }
            if (op == 0x50d) {
                //
            } else if (op == 0x52b) {
                //
            }
        }
    }
}
