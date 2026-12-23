// WpaBUEnterFunc: enters a function for the bottom-up whole-program analysis: clears each symbol's
// WPA bookkeeping and marks the restricted/global-constant references (wpabu.obj).
// @ 0x1010e1e0 open 80% regalloc: the original keeps the TLS state in ebx and the pool in [ebp-4], walks the symbol pool with the pool/slot loop rotated, and has a null check on the TLS pointer before each Ltcg read; ours spills state to [ebp-4] and swaps esi/edi for s and the symbol

enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };
enum { SK_FREE = 0x10 };

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned field_20;      // 0x20: flags
    char field_24[4];
    unsigned number;        // 0x28
    char field_2c[8];
    unsigned char kind;     // 0x34
    unsigned char field_35;
    unsigned char flags;    // 0x36
    char field_37[4];
    unsigned attributes;    // 0x3b
    unsigned char field_3f;
    unsigned char field_40; // 0x40
};
#pragma pack(pop)

struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;      // 0x04
    unsigned char kind;     // 0x08
    char field_9[3];
    struct tagSYM *root;    // 0x0c
    char field_10[0x28];
    unsigned wflags;        // 0x38
    void *wdef;             // 0x3c
    void *wuse;             // 0x40
    unsigned f3c;           // 0x44
    char field_48[0x1c];
};

// A tag reference: one node per (symbol, hash bucket), carrying the marks.
struct TagRefNode {
    TagRefNode *next;       // 0x00
    tagSYMBOL *symbol;      // 0x04
    char field_8[8];
    unsigned char flags;    // 0x10
};

struct tagSYMPOOL {
    tagSYMPOOL *next;       // 0x00
    tagSYM *bump;           // 0x04
    char field_8[4];
    tagSYM *slot;           // 0x10
};

struct WpaState {
    char pad_0[0x6ec];
    int ltcg;                     // 0x6ec
    char pad_1[0x850 - 0x6f0];
    TagRefNode *tagRefs[0x400];    // 0x850
    char pad_2[0x1152c - 0x1850];
    tagSYMPOOL *symTab;           // 0x1152c
};

struct tagFUNC;

struct WpaTlsBlock {
    char header[8];
    WpaState state;
};
extern __declspec(thread) WpaTlsBlock tls_0;

void __fastcall WpaInitialOptsAndSetup(void *f, int a, int b);
int __fastcall WpaSymCanBeRestrict(tagSYM *sym);
int __fastcall WpaSymCanBeGlobConst(tagSYM *sym);
void __fastcall WpaBUEnterTupList(void *t, WPA_PHASE phase);
void *__fastcall getmem(unsigned pool, unsigned size);

static __forceinline TagRefNode *FindTagRef(WpaState *state, tagSYMBOL *sym)
{
    unsigned bucket = sym->number & 0x3ff;
    TagRefNode *node = state->tagRefs[bucket];
    while (node && node->symbol != sym)
        node = node->next;
    if (!node) {
        node = (TagRefNode *)getmem(0, 0x18);
        node->symbol = sym;
        node->next = state->tagRefs[bucket];
        state->tagRefs[bucket] = node;
    }
    return node;
}

void __fastcall WpaBUEnterFunc(tagFUNC *f, WPA_PHASE phase)
{
    tagSYM *s;
    tagSYMPOOL *pool;
    WpaState *state;

    if (phase != WPAP_BOTTOMUP)
        WpaInitialOptsAndSetup(f, 1, 1);
    state = &tls_0.state;
    for (pool = state->symTab; pool; pool = pool->next) {
        for (s = pool->slot; s < pool->bump; s++) {
            tagSYMBOL *sym;
            if (s->kind == SK_FREE)
                continue;
            s->wflags &= ~3u;
            s->wdef = 0;
            s->wuse = 0;
            s->f3c &= ~3u;
            sym = s->root->symbol;
            if (!sym)
                continue;
            if (!WpaSymCanBeRestrict(s) && sym->kind == 1) {
                if (state != 0 && state->ltcg == 0) {
                    if (!(s->root->symbol->flags & 0x20) && WpaSymCanBeGlobConst(s))
                        continue;
                }
                FindTagRef(state, sym)->flags |= 1;
            }
            if (s->root->symbol && s->root->symbol->kind == 1 &&
                ((s->root->symbol->attributes >> 5) & 0xf) != 2 && !(s->root->symbol->field_20 & 0x2000)) {
                if (state->ltcg == 0) {
                    if (!(s->root->symbol->flags & 0x20) && WpaSymCanBeGlobConst(s))
                        continue;
                }
                FindTagRef(state, s->root->symbol)->flags |= 2;
            }
        }
    }
    WpaBUEnterTupList((void *)f, phase);
}

