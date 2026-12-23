// @ 0x100907e0 open 54% regalloc: case-kind values of the jump-table switch and the POGO/aux walks are reconstructed guesses; 272 bytes of the original are cold. Block order profile-split
// SymWalkTuples: visit every symbol slot of a tuple list (sym.obj).
// Adapted from the 2005 source (MSVC-2005-Decomp/c2/sym.c:1051).
#include "tuple.h"

struct tagSYM {
    TupleType type;        // 0
    int field_4;
    unsigned char kind;    // 8
    unsigned char fl5;     // 9
    unsigned char fl6;     // 0xa
    char field_b;
    tagSYM *alias;         // 0xc
    tagSYM *equivNext;     // 0x10
    char field_14[4];
    void *def;             // 0x18
    char field_1c[4];
    unsigned key;          // 0x20
};

struct tagSYMWALKDATA {
    tagSYM **slot;         // 0
    Tuple *leaf;           // 4
    Tuple *instr;          // 8
    int isDst;             // 0xc
    void *context;         // 0x10
};
typedef void (__fastcall *SymWalkCallback)(tagSYMWALKDATA *);

void __fastcall SymMarkVisited(tagSYMWALKDATA *d);

extern __declspec(thread) int tls_1073c;

void __fastcall SymWalkTuples(Tuple *t, SymWalkCallback cb, tagSYMWALKDATA *d)
{
    Tuple *next;
    int saved;

    for (; t != 0; t = next) {
        next = t->next;
        switch (t->kind) {
        case 0:
        case 1:
            d->leaf = t;
            d->slot = &t->sym;
            if (cb == SymMarkVisited)
                (*d->slot)->fl6 |= 2;
            else
                cb(d);
            if (t->reg->kind != 2) {
                d->slot = &t->reg;
                if (cb == SymMarkVisited)
                    (*d->slot)->fl6 |= 2;
                else
                    cb(d);
            }
            continue;
        case 2:
        case 4:
            d->leaf = t;
            d->slot = &t->sym;
            if (cb == SymMarkVisited)
                (*d->slot)->fl6 |= 2;
            else
                cb(d);
            continue;
        case 0x14: {    // EH pseudo tuples (opcodes 0x579 / 0x58d here)
            if (t->opcode == 0x579) {
                if (t->src)
                    SymWalkTuples(t->src, cb, d);
                if (t->dst)
                    SymWalkTuples(t->dst, cb, d);
                continue;
            }
            if (t->opcode == 0x58d) {
                SymWalkTuples((Tuple *)t->field_3c, cb, d);
                if (d->context == 0) {
                    if (t->field_2c) {
                        d->leaf = t;
                        d->slot = (tagSYM **)&t->field_2c;
                        cb(d);
                    }
                }
                continue;
            }
            break;
        }
        case 0x19:      // tuple list
            SymWalkTuples((Tuple *)t->field_3c, cb, d);
            break;
        default:        // calls, branches, intrinsics: also walk their PGO records
            if (tls_1073c == 1) {
                if (d->context == 0) {
                    Tuple *pg = (Tuple *)t->field_3c;
                    if (pg && pg->vtable) {
                        SymWalkTuples((Tuple *)pg->vtable, cb, d);
                    } else if (pg && pg->next && ((Tuple *)pg->next)->dst) {
                        Tuple *r = (Tuple *)((Tuple *)pg->next)->dst;
                        SymWalkTuples((Tuple *)r->next, cb, d);
                    }
                }
            }
            break;
        }
        saved = d->isDst;
        d->instr = t;
        if (t->src != 0) {
            d->isDst = 0;
            SymWalkTuples(t->src, cb, d);
        }
        if (t->dst != 0) {
            d->isDst = 1;
            SymWalkTuples(t->dst, cb, d);
        }
        d->isDst = saved;
    }
}
