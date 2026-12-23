// @ 0x10084cf0 open 45% partial: the recursive dominator walk (tls_114ec store, dominator-set alloc from the tls_620 free list, candidate intersection with BIT_masks/g_100013b4, child recursion with tls_114d0/tls_114d4) is approximated; the original's pool allocator (GetPool/memset, tls_1c0..tls_1d0) and the cold path (0x102b952a) are not reproduced
struct tagBLOCK {
    tagBLOCK *next;        // 0x00
    tagBLOCK *prev;        // 0x04
    tagBLOCK *child;       // 0x08
    tagBLOCK *field_c;     // 0x0c
    char field_10[8];
    unsigned field_18;     // 0x18
    char field_1c[0x50];
    void *field_6c;        // 0x6c
    unsigned field_70;     // 0x70
    unsigned field_74;     // 0x74
    char field_78[4];
    unsigned field_7c;     // 0x7c
    unsigned field_80;     // 0x80
    char field_84[0x18];
    void *field_9c;        // 0x9c
    char field_a0[0x18];
    int number;            // 0xb8
};
extern __declspec(thread) int *tls_114d0;      // dominator array
extern __declspec(thread) unsigned tls_114d4;  // dominator count
extern __declspec(thread) void *tls_114ec;
extern __declspec(thread) void *tls_114f0;
extern __declspec(thread) void *tls_620;
extern __declspec(thread) void *tls_1c0;
extern __declspec(thread) void *tls_1c4;
extern __declspec(thread) void *tls_1c8;
extern __declspec(thread) void *tls_1cc;
extern __declspec(thread) void *tls_1d0;
extern const __int64 BIT_masks[];
extern const __int64 g_100013b4[];
extern "C" void *__cdecl memset(void *, int, unsigned);
void *__fastcall GetPool();
void *__fastcall getmem(unsigned, unsigned);
struct DomNode {
    tagBLOCK *block;       // 0x00
    DomNode *next;         // 0x04
};

// Adds a block to the dominator tree and recurses into its children, keeping
// the dominator candidate list and the per-block dominator sets in sync.
void __fastcall SsaDeriveDomTree(tagBLOCK *block)
{
    int *dominators = tls_114d0;
    ((tagBLOCK **)tls_114ec)[block->number] = block;
    block->field_74 = 0;
    block->field_70 = 0;
    if (tls_620) {
        block->field_6c = *(void **)tls_620;
        *(void **)tls_620 = 0;
    } else {
        char *set = (char *)getmem(0x16, 8);
        set[4] = 0x16;
        block->field_18 |= 1;
        block->field_6c = set;
        block->field_7c = 0;
        block->field_80 = 0;
    }
    for (int i = (int)tls_114d4 - 1; i >= 0; i--) {
        tagBLOCK *cand = (tagBLOCK *)dominators[i];
        unsigned number = cand->number;
        unsigned word = number >> 6;
        unsigned bit = number & 0x3f;
        unsigned *bv = (unsigned *)block->field_9c;
        if ((bv[word] & (unsigned)BIT_masks[bit]) | (bv[word + 1] & (unsigned)g_100013b4[bit])) {
            block->field_74 = (unsigned)cand;
            cand->field_70++;
            DomNode *node = (DomNode *)GetPool();
            node->block = block;
            node->next = ((DomNode **)tls_114f0)[cand->number];
            ((DomNode **)tls_114f0)[cand->number] = node;
            break;
        }
    }
    for (tagBLOCK *child = block->field_c ? block->field_c->next : 0; child; child = child->next) {
        if (!(child->field_18 & 1)) {
            dominators[tls_114d4] = (int)block;
            tls_114d4++;
            SsaDeriveDomTree(child);
            ((tagBLOCK **)tls_114ec)[block->number] = block;
            tls_114d4--;
        }
    }
}
