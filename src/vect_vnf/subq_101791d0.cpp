// @ 0x101791d0 open 33% partial: only the bitvector allocation, the first block/tuple loop and SbvFree are reconstructed; the pool-list bookkeeping and the second (src) loop are not read yet
// VNF_SimpleDeadStores: removes the dead stores of the vectoriser's VNF form.
// First half reconstructed from the listing; the bitvector pool bookkeeping and
// the tuple loops are only partly read (vect_vnf.obj).
struct tagFUNC;
class Tuple;
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;          // 0x04
    tagSBV *next;                   // 0x0c
};
#pragma pack(pop)
struct tagBV {
    union { unsigned __int64 *words; tagSBV *head; tagBV *nextFree; };
    int pool : 8;                   // 0x04
    unsigned bitCount : 24;
};
struct VectorPools {
    tagSBV *first[47];              // 0x450
    tagSBV *last[47];               // 0x50c
    tagBV *vectors[47];             // 0x5c8
};
struct ThreadState {
    char pad_0[0x450];
    VectorPools pools;              // 0x450
};
extern __declspec(thread) ThreadState tls_0;
extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 g_100013b4[];

enum tagMEMPOOL { MEMPOOL_9 = 9 };

tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall SbvFree(tagBV *);
tagSBV *__fastcall SbvAlloc(tagBV *);
void __fastcall RemoveEx(Tuple *, tagFUNC *);

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    char field_4[0x18];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;            // 0x08
};

struct tagSYM {
    char field_0[0xc];
    tagSYM *field_c;                // 0x0c
    char field_10[8];
    int field_18;                   // 0x18
    char field_1c[4];
    int field_20;                   // 0x20
};
struct tagBLOCK;
struct tagFUNC;

// A Tuple with the fields this function reads.
class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char field_e[6];
    int field_14;
    Tuple *prev;                    // 0x18
    tagBLOCK *block;                // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    char field_28[8];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

void __fastcall VNF_SimpleDeadStores(tagFUNC *func)
{
    tagBV *bv = BvAllocPbv(MEMPOOL_9);
    bv->pool = 9;
    tagBLOCK *blk = func->graph->first;
    while (blk != 0) {
        // A block's bit set is kept in the pool list; take it out first.
        tagSBV *head = bv->head;
        if (head != 0) {
            tagSBV *&first = tls_0.pools.first[bv->pool];
            tagSBV *&last = tls_0.pools.last[bv->pool];
            if (first != 0) {
                last->next = head;
                for (tagSBV *n = head; n != 0; n = n->next)
                    if (n->next == 0) {
                        last = n;
                        break;
                    }
            } else {
                first = head;
                last = head;
            }
            while (head != 0) {
                tagSBV *nx = head->next;
                head->next = 0;
                head = nx;
            }
        }
        bv->head = 0;

        Tuple *first = blk->first;
        Tuple *last = blk->last;
        Tuple *t = last->prev;
        for (; t != first; t = t->prev) {
            if (!(t->flags & 1))
                continue;
            int changed = t->src != 0;
            for (Tuple *d = t->dst; d != 0; d = d->next) {
                unsigned bit = 1u << d->kind;
                if (!(bit & 6))
                    continue;
                tagSYM *leaf = d->sym;
                if (leaf->field_18 == 0)
                    continue;
                tagSYM *set = leaf->field_c;
                unsigned long index = set->field_20;
                unsigned word = index >> 6;
                for (tagSBV *n = bv->head; n != 0; n = n->next) {
                    if (n->firstBit < word)
                        break;
                    if (n->firstBit != word)
                        continue;
                    if ((BIT_masks[index & 63] & n->bits) | (g_100013b4[index & 63] & *(unsigned __int64 *)&n->next))
                        changed = 0;
                }
            }
        }
        blk = blk->next;
    }
    SbvFree(bv);
}

