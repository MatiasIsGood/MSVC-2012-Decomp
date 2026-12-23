// build: ltcg
// Finds a chain of stored values from one store tuple (storecombine.obj).
struct Tuple;

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
extern int Opcode_dope[];
extern int Opcode_oprnum;
extern unsigned char RegAttrib[];

struct ThreadState {
    char field_0[0x114cc];
    int *field_114cc;           // 0x114cc
};

struct Chaintbl {
public:
    char field_0[8];
    char entries[0xa0];         // 0x08, stride 0x28
    char field_a8[4];
    int field_ac;               // 0xac
    int field_b0;               // 0xb0
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;         // 0x08
    char field_9[0x17];
    unsigned field_20;          // 0x20
};

class Tuple {
public:
    int field_0;                // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    char field_d[3];
    struct TupleType { unsigned bits; } type;  // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    int field_1c;               // 0x1c
    int line;                   // 0x20
    tagSYM *sym;                // 0x24
    int field_28;               // 0x28
    int field_2c;               // 0x2c
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
};

int __fastcall PpSsaGetPackedOpcode(Tuple *);
Tuple *__fastcall PpSsaHasMemLeaf(Tuple *);
int __fastcall PpSsaAddTupleToChaintbl(Chaintbl &, Tuple *, int, int);
int __fastcall PpSsaCanBroadcast(Tuple *, Chaintbl &);

// @ 0x10171530 open 59% other: 2012-only function; inner source-list walk and chain-table bookkeeping reconstructed from the listing, struct layouts guessed
int __fastcall PpSsaFindChainFromStoreHelper(Chaintbl &chain, Tuple *t, int n, int count)
{
    int idx = n * 0x28;
    Tuple *cur = t;

    for (;;) {
        Tuple *dst = *(Tuple **)&chain.entries[idx + 8];
        if (dst->field_2c != cur->field_2c)
            return 0;
        if (PpSsaGetPackedOpcode(cur) == 0x4f6)
            return 0;
        Tuple *mem = PpSsaHasMemLeaf(cur);
        if (mem) {
            if (mem->field_1c & 0x100)
                return 0;
            if ((mem->type.bits & 0xfff) != chain.field_b0)
                return 0;
        }
        Tuple *leaf = cur->src;
        for (;;) {
            int op = cur->opcode;
            if (Opcode_dope[op * 2] & 0x800)
                break;
            Tuple *x = leaf->next;
            if (x->kind == 1)
                break;
            if (mem != x)
                return 0;
            cur = x;
        }
        int level = leaf->prev->field_14 >> 2;
        ThreadState *tls = (ThreadState *)((void **)__readfsdword(0x2c))[tls_index];
        int stride = tls->field_114cc[level * 3];
        if (chain.field_b0 * stride < chain.field_ac) {
            if (stride != 1)
                return 0;
            if (!PpSsaAddTupleToChaintbl(chain, cur, n, count))
                return 0;
            ++count;
            cur = leaf->prev->prev;
            continue;
        }
        if (n != 0) {
            if (!PpSsaCanBroadcast(leaf->prev->prev, chain))
                return 0;
        } else {
            if (!PpSsaCanBroadcast(leaf->prev, chain))
                return 0;
        }
        return PpSsaAddTupleToChaintbl(chain, cur, n, count);
    }
}
