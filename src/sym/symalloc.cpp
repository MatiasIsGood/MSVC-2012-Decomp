// build: /O2
// Back-end symbol keys: every symbol of a function's table has a key, handed out in blocks of 32.
#include <string.h>

// The bit-vector declarations this file uses, as src/bitvect/storage.h has them.
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
char *getmem(unsigned pool, unsigned bytes);

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    union {
        BitWord *words;
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};
extern __declspec(thread) VectorPools tls_450;

// A back-end symbol, 0x64 bytes.
struct tagSYM {
    char field_0[0x20];
    unsigned long key;                      // +0x20: the symbol's number in its function
    char field_24[8];
    tagSYM *nextFree;                       // +0x2c: the next free symbol of its class
    char field_30[0x64 - 0x30];
};

// A block of 32 symbols whose keys follow each other.
struct tagSYMPOOL {
    tagSYMPOOL *next;                       // +0: the block made after this one
    tagSYM *free;                           // +4: the first slot not handed out
    tagSYM *end;                            // +8: one past the last slot
    tagSYM slots[32];                       // +0xc
};

// The symbol table of the function being compiled.
struct tagBESYMTAB {
    unsigned long nextKey;                  // +0: the first key of the next block
    tagSYMPOOL **blocks;                    // +4: the block of each 32 keys (SymKeyToSym)
    tagSYMPOOL **blocksEnd;                 // +8: past the last one
    tagSYMPOOL **blocksLimit;               // +0xc: past the room for them
    tagSYMPOOL *firstPool;                  // +0x10
    tagSYMPOOL *lastPool;                   // +0x14
    tagSYMPOOL *framePool;                  // +0x18: the block locals, parameters and views come from
    tagSYMPOOL *globalPool;                 // +0x1c: globals
    tagSYMPOOL *hashPool;                   // +0x20: the optimiser's value temporaries, none until the first
    tagSYMPOOL *tempPool;                   // +0x24: temporaries
    tagSYMPOOL *otherPool;                  // +0x28: labels, functions and the rest
    tagSYM *freeTemps;                      // +0x2c: freed symbols, the last freed first
    tagSYM *freeFrame;                      // +0x30
    tagSYM *freeGlobals;                    // +0x34
    tagSYM *freeOther;                      // +0x38
    tagSYM *dummy;                          // +0x3c: SymInit's symbol with key 0
    tagBV *frameKeys;                       // +0x40: the keys of the frame symbols
    tagBV *globalKeys;                      // +0x44: the keys of the globals
};

// The compiling thread's state, from offset 8 of its thread-local block.
struct CContext {
    char field_0[0x1152c];
    tagBESYMTAB *symtab;                    // +0x1152c (thread offset 0x11534): the current function's table
};
extern __declspec(thread) CContext tlsContext;

// A new block of 32 symbols with the next 32 keys, appended to the table's list and to its key map.
// @ 0x10093a80 forced 0,1,2,3,5,7,8,6,4
tagSYMPOOL *__fastcall SymAllocPool()
{
    tagSYMPOOL *pool = (tagSYMPOOL *)getmem(0, sizeof(tagSYMPOOL));
    pool->next = 0;
    pool->free = pool->slots;
    pool->end = pool->slots + 32;
    for (tagSYM *s = pool->free; s < pool->end; s++) {
        CContext *state = &tlsContext;  // keeps the original's `add esi, 8` (docs/codegen.md, thread-local state)
        __assume(state != 0);
        tagBESYMTAB *t = state->symtab;
        s->key = t->nextKey++;
    }

    tagBESYMTAB *tab = tlsContext.symtab;
    if (tab->blocksEnd == tab->blocksLimit) {
        int count = tab->blocksLimit - tab->blocks;
        tagSYMPOOL **blocks = (tagSYMPOOL **)getmem(0, count * 2 * sizeof(tagSYMPOOL *));
        memcpy(blocks, tlsContext.symtab->blocks, count * sizeof(tagSYMPOOL *));
        tlsContext.symtab->blocks = blocks;
        tlsContext.symtab->blocksEnd = tlsContext.symtab->blocks + count;
        tlsContext.symtab->blocksLimit = tlsContext.symtab->blocks + count * 2;
    }
    if (tlsContext.symtab->firstPool == 0)
        tlsContext.symtab->firstPool = pool;
    else
        tlsContext.symtab->lastPool->next = pool;
    tlsContext.symtab->lastPool = pool;
    tab = tlsContext.symtab;            // the table is read once more for the map's end
    *tab->blocksEnd++ = pool;
    return pool;
}

// SbvAlloc and SbvSetBit belong to the bit vectors (src/bitvect/nodes.cpp has SbvAlloc). Their bodies are here as
// well so that a forced build can inline them where the original's profile did (the frame and global cases below).
tagSBV *__fastcall SbvAlloc(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = tls_450.first[pool];
    if (node) {
        tls_450.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        tls_450.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        tls_450.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// Sets one bit, adding its chunk where the sorted list lacks it.
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node && node->firstBit < first) {
        link = &node->next;
        node = *link;
    }
    if (!node || node->firstBit != first) {
        node = SbvAlloc(bv);
        node->firstBit = first;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[bit & 63];
}

// A cleared symbol of the class that `kind` belongs to: the one freed last, or the next slot of the class's block
// (a new block of 32 keys when it is used up). Frame symbols and globals are entered in their key sets.
// @ 0x100a8c60 open 53% inline: built with a profile, which inlined SbvSetBit into the frame and global cases and SbvAlloc into the frame case (forced inline lines and frame align pad give 87%); it also tests kind 3 ahead of the jump table, puts the block refills and the global reuse path out of line, and in the frame case keeps the thread context's address in ebx for every access where ours keeps the TLS block
tagSYM *__fastcall SymAlloc(unsigned char kind)
{
    tagSYM *s;
    unsigned long key;
    switch (kind) {
    case 0: case 1: case 2: case 3: case 6:
        s = tlsContext.symtab->freeTemps;
        if (s) {
            tlsContext.symtab->freeTemps = s->nextFree;
            key = s->key;
            memset(s, 0, sizeof(tagSYM));
            s->key = key;
        } else {
            if (tlsContext.symtab->tempPool->free >= tlsContext.symtab->tempPool->end)
                tlsContext.symtab->tempPool = SymAllocPool();
            s = tlsContext.symtab->tempPool->free++;
        }
        break;
    case 4: case 5: case 13:
        s = tlsContext.symtab->freeFrame;
        if (s) {
            tlsContext.symtab->freeFrame = s->nextFree;
            key = s->key;
            memset(s, 0, sizeof(tagSYM));
            s->key = key;
        } else {
            if (tlsContext.symtab->framePool->free >= tlsContext.symtab->framePool->end)
                tlsContext.symtab->framePool = SymAllocPool();
            s = tlsContext.symtab->framePool->free++;
        }
        SbvSetBit(tlsContext.symtab->frameKeys, s->key);
        break;
    case 7: case 8:
        s = tlsContext.symtab->freeGlobals;
        if (s) {
            tlsContext.symtab->freeGlobals = s->nextFree;
            key = s->key;
            memset(s, 0, sizeof(tagSYM));
            s->key = key;
        } else {
            if (tlsContext.symtab->globalPool->free >= tlsContext.symtab->globalPool->end)
                tlsContext.symtab->globalPool = SymAllocPool();
            s = tlsContext.symtab->globalPool->free++;
        }
        SbvSetBit(tlsContext.symtab->globalKeys, s->key);
        break;
    case 9: case 10: case 11:
        s = tlsContext.symtab->freeOther;
        if (s) {
            tlsContext.symtab->freeOther = s->nextFree;
            key = s->key;
            memset(s, 0, sizeof(tagSYM));
            s->key = key;
        } else {
            if (tlsContext.symtab->otherPool->free >= tlsContext.symtab->otherPool->end)
                tlsContext.symtab->otherPool = SymAllocPool();
            s = tlsContext.symtab->otherPool->free++;
        }
        break;
    case 15:
        if (!tlsContext.symtab->hashPool || tlsContext.symtab->hashPool->free >= tlsContext.symtab->hashPool->end)
            tlsContext.symtab->hashPool = SymAllocPool();
        s = tlsContext.symtab->hashPool->free++;
        break;
    default:
        __assume(0);
    }
    return s;
}
