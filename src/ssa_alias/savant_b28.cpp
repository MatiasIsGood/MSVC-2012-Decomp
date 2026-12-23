// SSA forward-edge vectors, partial-definition termination and the late SSA post pass of ssa_alias.obj.

#include <intrin.h>
#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;

struct tagBV;

// A sparse bit vector: a sorted chain of 64-bit words, one per 64-bit chunk.
#pragma pack(push, 4)
struct tagSBV {
    unsigned firstBit;                                  // 0x0  first bit of the chunk
    BitWord bits;                                       // 0x4
    tagSBV *next;                                       // 0xc
};
#pragma pack(pop)

// The cursor SbvNextEx advances.
struct tagSBVNEXTPOS {
    tagSBV *node;                                       // 0x0
    BitWord remaining;                                  // 0x4
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e;                              // 0x0e
    unsigned char condition;                            // 0x0f
    unsigned field_10;                                  // 0x10
    int field_14;                                       // 0x14
    Tuple *field_18;                                    // 0x18
    struct tagBLOCK *block;                             // 0x1c
    int field_20;                                       // 0x20
    int field_22;                                       // 0x22
    struct tagSYM *field_24;                             // 0x24
    void *field_28;                                     // 0x28
    Tuple *field_2c;                                    // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
};

struct tagOPTRENAME {
    int state;                                          // 0x0
    int field_4;                                        // 0x4
    Tuple *field_8;                                     // 0x8
    int field_c;                                        // 0xc
    int field_10;                                       // 0x10
};

struct tagSYM {
    int field_0;                                        // 0x0
    int field_4;                                        // 0x4
    unsigned char kind;                                 // 0x8
    unsigned char field_9;                              // 0x9
    unsigned char field_a;                              // 0xa
    unsigned char field_b;                              // 0xb
    void *field_c;                                      // 0xc
    int field_10;                                       // 0x10
    int field_14;                                       // 0x14
    int field_18;                                       // 0x18
    int field_1c;                                       // 0x1c
    unsigned field_20;                                  // 0x20
    int field_24;                                       // 0x24
    int field_28;                                       // 0x28
    int field_2c;                                       // 0x2c
    int field_30;                                       // 0x30
    int field_34;                                       // 0x34
    int field_38;                                       // 0x38
    int field_3c;                                       // 0x3c
    int field_40;                                       // 0x40
    int field_44;                                       // 0x44
};

struct tagBLOCK {
    int field_0;                                        // 0x0
    tagBLOCK *next;                                     // 0x4, the block-list link
    char pad_8[0x14];                                   // 0x8
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
};

struct tagGRAPH {
    int field_0;                                        // 0x0
    tagBLOCK *blocks;                                   // 0x4
};

struct tagFUNC {
    char pad_0[8];                                      // 0x0
    tagGRAPH *graph;                                    // 0x8
};

struct SsaForwardVect {
    int field_0;                                        // 0x0
    unsigned count;                                     // 0x4, forward edges of this definition
    int *vect;                                          // 0x8, the allocated vector
};

struct SsaChunk {
    SsaChunk *next;                                     // 0x0
    unsigned size;                                      // 0x4, usable bytes after the header
};

// The compiler's thread block, by offset.
extern __declspec(thread) int tls_index;
extern __declspec(thread) tagOPTRENAME **tls_11464;
extern __declspec(thread) tagBV *tls_11474;
extern __declspec(thread) SsaForwardVect *tls_114cc;
extern __declspec(thread) unsigned tls_114dc;
extern __declspec(thread) SsaChunk *tls_210;             // chunk list head
extern __declspec(thread) char *tls_214;                 // current chunk, cursor
extern __declspec(thread) unsigned tls_218;              // current chunk, bytes left
extern __declspec(thread) char *tls_21c;                 // second chunk, cursor
extern __declspec(thread) unsigned tls_220;              // second chunk, bytes left

template<class T, class V> class AccessControlled {
public:
    T value;
    operator T() const { return value; }
};
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern const unsigned RegAttrib[];
extern const BitWord BIT_clear_masks[];

unsigned __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
unsigned __fastcall GrgIsDummyGlobreg(tagSYM *sym);
void __fastcall SsaOptInsertRho(Tuple *t, Tuple *t2, tagOPTRENAME *def, tagBLOCK *block);
void __fastcall SsaPartiallyAvailable(tagFUNC *func, int arg);
void *__fastcall GetPool();
void *__fastcall p2malloc(unsigned size);
extern "C" void *__cdecl memset(void *dst, int value, unsigned n);

// The bit scan of SbvNextEx: the lowest set bit of a two-word chunk.
union ScanWord {
    BitWord bits;
    struct { unsigned long low, high; } halves;
};

// The continuation of SbvNextEx, inlined: the next bit of the cursor.
static __forceinline unsigned long NextBit(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    ScanWord bits, keep;
    bits.bits = pos->remaining;
    unsigned long high = bits.halves.high;
    unsigned long low = bits.halves.low;
    unsigned long word, base;
    if (low) {
        word = low;
        base = 0;
    } else {
        word = high;
        base = 32;
    }
    unsigned long offset;
    if (!_BitScanForward(&offset, word))
        return ~0UL;
    unsigned long index = pos->node->firstBit + (offset + base);
    keep.bits = BIT_clear_masks[index & 63];
    bits.halves.low = keep.halves.low & low;
    bits.halves.high = keep.halves.high & high;
    pos->remaining = bits.bits;
    return index;
}

// Allocate a forward-edge vector for every definition that has one, from 4 KB chunks.
// @ 0x10169170 open 66%
void __fastcall SsaAllocateForwardVects()
{
    for (unsigned i = 0; i <= tls_114dc; ++i) {
        if (!tls_114cc[i].count)
            continue;
        unsigned size = ((++tls_114cc[i].count) * 8 + 7) & ~7u;
        char *p;
        if (size <= tls_220) {
            p = tls_21c;
            tls_220 -= size;
            tls_21c = p + size;
        } else if (size <= tls_218) {
            p = tls_214;
            tls_218 -= size;
            tls_214 = p + size;
        } else if (size > 0xff8) {
            SsaChunk *chunk = (SsaChunk *)p2malloc(size + 8);
            if (!tls_210) {
                tls_210 = chunk;
                chunk->next = 0;
                tls_218 = 0;
            } else {
                chunk->next = tls_210->next;
                tls_210->next = chunk;
                tls_220 = 0;
            }
            chunk->size = size;
            memset(chunk + 1, 0, size & ~3u);
            p = (char *)(chunk + 1);
        } else {
            SsaChunk *chunk = (SsaChunk *)GetPool();
            unsigned left = 0xff8 - size;
            if (left < tls_218) {
                chunk->next = tls_210->next;
                tls_210->next = chunk;
                tls_220 = chunk->size - size;
                memset(chunk + 1, 0, chunk->size & ~3u);
                p = (char *)(chunk + 1);
                tls_21c = p + size;
            } else {
                chunk->next = tls_210;
                tls_210 = chunk;
                tls_21c = tls_214;
                tls_220 = tls_218;
                tls_214 = (char *)(chunk + 1);
                tls_218 = chunk->size - size;
                memset(chunk + 1, 0, chunk->size & ~3u);
                p = (char *)(chunk + 1);
                tls_214 += size;
            }
        }
        tls_114cc[i].vect = (int *)p;
    }
}

// End the partial definitions in the bit vector, inserting a rho for each one that needs it.
// @ 0x1008eeb0 open 75%
void __fastcall SsaLoptTerminatePartials(tagBLOCK *block)
{
    tagSBVNEXTPOS pos;
    unsigned idx = SbvNextEx(tls_11474, &pos);
    if (idx == ~0u)
        return;
    unsigned mask = 0xfff;
    unsigned limit = 0x10;
    while (idx != ~0u) {
        tagOPTRENAME *ren = tls_11464[idx];
        Tuple *t = ren->field_8;
        if ((t->field_14 & 3) != 1) {
            tagSYM *sym;
            if (t->kind == 2)
                sym = t->field_24;
            else if (t->kind == 1 && t->field_28 && ((tagSYM *)t->field_28)->kind == 2 &&
                     GrgIsDummyGlobreg((tagSYM *)t->field_28))
                sym = t->field_24;
            else
                sym = (tagSYM *)(t->field_28 ? t->field_28 : (void *)t->field_24);
            if ((tagSYM *)sym->field_c != sym) {
                bool insert = false;
                if (sym->kind != 1) {
                    insert = true;
                } else {
                    unsigned cls = ((unsigned)sym->field_0 >> 12) & 0x1f;
                    if (((1 << cls) & 0x1e) && (sym->field_0 & mask) >= 4)
                        insert = false;
                    else if (cls == 5)
                        insert = false;
                    else if (cls == 0xc && (sym->field_0 & mask) <= limit)
                        insert = sym->field_24 != 0x80;
                    else if (cls == 0xd && (sym->field_0 & mask) <= limit)
                        insert = sym->field_24 != 0x80;
                    else if (cls == 0xe && (sym->field_0 & 0xfff) <= 0x10)
                        insert = sym->field_24 != 0x80;
                    else
                        insert = true;
                }
                if (insert)
                    SsaOptInsertRho(t, block->last, ren, block);
            }
        }
        idx = NextBit(&pos);
    }
}

// The late SSA pass over every block: link the definitions of the operands and of the lvalue chains.