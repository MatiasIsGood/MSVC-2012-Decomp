// Building the def-use chains of a function (lglobopt.obj).
struct RegisterInfo {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08
    unsigned char field_9[0x20 - 9];
    unsigned long number;           // 0x20
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d: bit 0: an instruction
    unsigned char field_e[0x14 - 0xe];
    unsigned long tag : 2;          // 0x14: of a leaf: what udLink is
    unsigned long index : 30;       //       of an instruction: its number
    Tuple *udLink;                  // 0x18: the definition a leaf uses
    unsigned char field_1c[0x25 - 0x1c];
    unsigned char field_25;         // 0x25
    unsigned char field_26[2];
    RegisterInfo *reg;              // 0x28
    unsigned char field_2c[4];
    Tuple *src;                     // 0x30
};

struct tagBLOCK {
    unsigned char field_0[0x1c];
    Tuple *first;                   // 0x1c
};

struct BlockList {
    tagBLOCK *head;
};

struct tagFUNC {
    unsigned char field_0[8];
    BlockList *blocks;              // 0x08
};

// One use of a definition.
struct DUChain {
    DUChain *next;                  // 0x00
    Tuple *leaf;                    // 0x04
    Tuple *user;                    // 0x08: the instruction the leaf is in
};

struct ThreadState {
    unsigned char field_0[0xed08];
    DUChain **chains;               // 0x0ed08: by the number of the definition
    unsigned char *field_ed0c;      // 0x0ed0c: a byte for each, all ones at first
    unsigned char field_ed10[0x114c0 - 0xed10];
    int field_114c0;                // 0x114c0
    unsigned char field_114c4[0x114d4 - 0x114c4];
    unsigned long definitions;      // 0x114d4: how many there are
};
extern __declspec(thread) ThreadState tls_8;

extern const unsigned long RegAttrib[];     // bit 2: a register the compiler does not follow

char *getmem(unsigned int pool, unsigned int size);
extern "C" void *__cdecl memset(void *to, int value, unsigned int size);

// @ 0x1007b8c0 forced 0,1,2,4,5,6,7,8,9,16,18,19,20,21,22,23,24,25,26,27,28,29,30,10,11,12,13,14,15/3,17; speed on; prio _t$1 first; reg _t$1 ebx; copyprop L4#13 off; reg t422 eax
void LgoGenerateDUChains(tagFUNC *func)
{
    tls_8.chains = (DUChain **)getmem(8, (tls_8.definitions + 1) * sizeof(DUChain *));
    tls_8.field_ed0c = (unsigned char *)getmem(8, tls_8.definitions + 1);
    memset(tls_8.field_ed0c, 0xff, tls_8.definitions + 1);
    for (Tuple *t = func->blocks->head->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->kind == 0x15 && t->opcode == 0x555)
            continue;
        unsigned long opcode = t->opcode;
        if (opcode != 0x577) {
            if (opcode == 0x54e || opcode == 0x54d || opcode == 0x54c || opcode == 0x547)
                continue;
            if (t->kind == 0x14 && opcode != 0x574 && opcode != 0x58f && opcode != 0x583 && opcode != 0x571 &&
                opcode != 0x56f && opcode != 0x573)
                continue;
        }
        if (tls_8.field_114c0 && t->field_25 == 0x12)
            continue;
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            if (!((1 << leaf->kind) & 0x66))
                continue;
            if (leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1 && (RegAttrib[leaf->reg->number] & 4))
                continue;
            if (leaf->tag)
                continue;
            Tuple *definition = leaf->udLink;
            if (!definition)
                continue;
            DUChain *use = (DUChain *)getmem(8, sizeof(DUChain));
            use->leaf = leaf;
            use->user = t;
            use->next = tls_8.chains[definition->index];
            tls_8.chains[definition->index] = use;
        }
    }
}
