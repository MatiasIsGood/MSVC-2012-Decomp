// HshInit (hash.obj): set up the expression hash tables and the alias bit vectors.
#include "tuple.h"

struct SBV;
struct SBVNODE {
    unsigned key;                   // 0x00
    unsigned bitsLo;                // 0x04
    unsigned bitsHi;                // 0x08
    SBVNODE *next;                  // 0x0c
};
struct SBV {
    SBVNODE *head;                  // 0x00
};
struct PASNODE {
    PASNODE *next;                  // 0x00
    struct tagSYM *sym;             // 0x04
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;             // 0x08
    char pad_9[3];
    struct tagSYM *pasList;         // 0x0c
    struct tagSYM *equivNext;       // 0x10
    char pad_14[0xc];
    unsigned key;                   // 0x20
    char pad_24[4];
    struct tagSYM *base;            // 0x28
    struct Ssr { struct SsrBase *base; unsigned flags; } *ssr;  // 0x2c
};
struct SsrBase { char pad_0[4]; };

extern __declspec(thread) char tls_8[];

void __fastcall freemem(unsigned size);
void *__fastcall getmem(int pool, unsigned size);
int __fastcall SbvNextEx(SBV *bv, void *it);
void *__fastcall BvAllocPbv(int pool);
int __fastcall SbvCount(SBV *bv);
extern unsigned BIT_masks[128];
extern "C" void *__cdecl memset(void *, int, unsigned);
extern unsigned g_100013b4[64];

#pragma warning(disable:4483)
extern "C" void *__fastcall __identifier("??$Allocate@$0N@VIndirMap@@@@YIPAVIndirMap@@XZ")();


// The inlined get-or-add of a bit-vector node, and the set of a bit (the original expands both).
static __forceinline SBVNODE *SbvGetOrAdd(SBV *bv, unsigned key)
{
    SBVNODE *n = bv->head;
    SBVNODE *prev = 0;
    unsigned masked = key & 0xffffffc0;
    while (n != 0 && n->key < masked) {
        prev = n;
        n = n->next;
    }
    if (n != 0 && n->key == masked)
        return n;
    {
        SBVNODE *fresh = (SBVNODE *)getmem(0xd, 0x10);
        fresh->key = masked;
        fresh->bitsLo = 0;
        fresh->bitsHi = 0;
        fresh->next = n;
        if (prev != 0)
            prev->next = fresh;
        else
            bv->head = fresh;
        return fresh;
    }
}
static __forceinline void SbvSetBitInl(unsigned key, SBV *bv)
{
    SBVNODE *n = SbvGetOrAdd(bv, key);
    unsigned idx = key & 0x3f;
    n->bitsLo |= BIT_masks[idx * 2];
    n->bitsHi |= g_100013b4[idx];
}

// @ 0x101268a0 open 59% regalloc: table setup and the PAS walk reconstructed from the 2005 hash.c and the 2012 listing (TLS state offsets, inlined SbvGetOrAdd); the profile layout, the inlined node allocator and the register choices differ
void __fastcall HshInit(void)
{
    char *state = tls_8;
    unsigned idx;
    unsigned pasBytes;

    __assume(state != 0);
    *(int *)&state[0xe284] = 0;
    freemem(0xc);
    memset(&state[0xe0f0], 0, 0x194);
    *(int *)&state[0xe288] = 0;
    *(int *)&state[0xe28c] = -1;
    *(void **)&state[0xeac4] = __identifier("??$Allocate@$0N@VIndirMap@@@@YIPAVIndirMap@@XZ")();
    pasBytes = *(unsigned *)&state[0xebc4] * 4 + 4;
    *(void **)&state[0xe298] = getmem(0xd, pasBytes);
    *(void **)&state[0xe294] = getmem(0xd, pasBytes);
    *(void **)&state[0xe29c] = getmem(0xd, pasBytes);
    *(void **)&state[0xe2a0] = getmem(0xd, pasBytes);

    {
        char it[0x34];
        for (idx = SbvNextEx(*(SBV **)&state[0xebfc], it); idx != (unsigned)-1; idx = SbvNextEx(0, it)) {
            SBV *v = (SBV *)BvAllocPbv(0xd);
            ((unsigned char *)v)[4] = 0xd;
            (*(SBV ***)&state[0xe294])[idx] = v;
            v = (SBV *)BvAllocPbv(0xd);
            ((unsigned char *)v)[4] = 0xd;
            (*(SBV ***)&state[0xe298])[idx] = v;
        }
    }
    {
        char it[0x34];
        for (idx = SbvNextEx(*(SBV **)&state[0xec00], it); idx != (unsigned)-1; idx = SbvNextEx(0, it)) {
            SBV *v = (SBV *)getmem(0xd, 8);
            ((unsigned char *)v)[4] = 0xd;
            (*(SBV ***)&state[0xe298])[idx] = v;
            v = (SBV *)getmem(0xd, 8);
            ((unsigned char *)v)[4] = 0xd;
            (*(SBV ***)&state[0xe29c])[idx] = v;
            v = (SBV *)getmem(0xd, 8);
            ((unsigned char *)v)[4] = 0xd;
            (*(SBV ***)&state[0xe2a0])[idx] = v;
            {
                unsigned pas = idx;
                PASNODE *outer = 0;
                PASNODE *p;
                if (pas >= *(unsigned *)&state[0xec48])
                    pas = *(unsigned *)(*(char **)&state[0xec1c] + (pas - *(unsigned *)&state[0xec48]) * 8);
                p = ((PASNODE **)*(void **)&state[0xebf0])[pas];
                for (;;) {
                    while (p) {
                        PASNODE *nn = p;
                        tagSYM *sym = p->sym;
                        if (sym->kind == 0xc) {
                            nn = (PASNODE *)sym->pasList;
                            outer = p;
                            if (!nn) { p = p->next; continue; }
                            sym = nn->sym;
                        }
                        {
                            tagSYM *b = sym->base;
                            if (!b->ssr || !b->ssr->base
                                || !(b->ssr->flags & 0x400)) {
                                tagSYM *eq;
                                SbvSetBitInl(sym->key, (SBV *)(*(SBV ***)&state[0xe29c])[idx]);
                                eq = sym;
                                do {
                                    SbvSetBitInl(eq->key, (SBV *)(*(SBV ***)&state[0xe2a0])[idx]);
                                    eq = eq->equivNext;
                                } while (eq);
                            }
                        }
                        p = (PASNODE *)nn->next;
                    }
                    if (!outer)
                        break;
                    p = (PASNODE *)outer->next;
                    outer = 0;
                }
            }
        }
    }
    if (SbvCount(*(SBV **)&state[0xebf8]) >= 0x15e) {
        *(int *)&state[0xe2a4] = 0;
    } else {
        *(SBV **)&state[0xe2a4] = (SBV *)BvAllocPbv(0xd);
        ((unsigned char *)*(SBV **)&state[0xe2a4])[4] = 0xd;
        *(SBV **)&state[0xe2a8] = (SBV *)BvAllocPbv(0xd);
        ((unsigned char *)*(SBV **)&state[0xe2a8])[4] = 0xd;
        *(SBV **)&state[0xe2ac] = (SBV *)BvAllocPbv(0xd);
        ((unsigned char *)*(SBV **)&state[0xe2ac])[4] = 0xd;
        *(SBV **)&state[0xe2b0] = (SBV *)BvAllocPbv(0xd);
        ((unsigned char *)*(SBV **)&state[0xe2b0])[4] = 0xd;
        *(SBV **)&state[0xeabc] = (SBV *)BvAllocPbv(0xd);
        ((unsigned char *)*(SBV **)&state[0xeabc])[4] = 0xd;
        *(SBV **)&state[0xeac0] = (SBV *)BvAllocPbv(0xd);
        ((unsigned char *)*(SBV **)&state[0xeac0])[4] = 0xd;
    }
}
