// GdfUpdateDeadIndirList (globdf.obj): the thread's list of indirect symbols that are dead (at +0xdd80 of the
// thread's block). Without a symbol the list is rebuilt, dropping every symbol whose memory may overlap what
// `x` stands for (all of them when `x` is 0); with one, the symbols reachable from it are marked as not dead
// and then the list keeps only those still marked at +0x39.
#include "gdf.h"

int ItfPasInterf(unsigned a, unsigned b);
void __fastcall GdfMarkNonDeadIndirs(tagSYM *sym);

struct tagSYM;

// What a symbol on the dead list refers to: the instruction's operand and its set of memory locations.
struct DeadRef {
    char pad_0[0xc];
    struct Operand *field_c;                       // 0x0c
};
struct Operand {
    int field_0;
    struct Use *field_4;                           // 0x04
};
struct Use {
    char pad_0[0x28];
    unsigned field_28;                             // 0x28: a set of memory locations
};

struct tagSYM {
    char pad_0[0xc];
    tagSYM *field_c;                               // 0x0c: the symbol itself when it heads a chain
    tagSYM *field_10;                              // 0x10: the next symbol of the chain
    char pad_14[0x1c - 0x14];
    DeadRef *field_1c;                             // 0x1c
    char pad_20[0x2c - 0x20];
    tagSYM *field_2c;                              // 0x2c: the next symbol on the thread's list
    char pad_30[0x39 - 0x30];
    unsigned char field_39;                        // 0x39: still dead
};

extern __declspec(thread) tagSYM *tls_dd80;        // the thread's list of dead indirect symbols

// @ 0x1018f780 open 76% layout: with the block order `0,12,13,14,16,19,17,18,20,21,15/1,8,10,9,11,2,3,5,4,6,7` (the
// second half in the cold section) the part for a symbol given is the original's; the cold part then differs in
// the loop that clears the list for `x` == 0 (the original enters it with a jump, this build guards it) and in the
// registers of the other cold loop: the original keeps `x` in [ebp - 8] and the last kept symbol in [ebp - 4] and
// the thread's block in ebx, this build the symbol in ebx and the block in edi. The block numbers change under a
// counts line, so the order has to be re-read there.
void __fastcall GdfUpdateDeadIndirList(tagSYM *sym, unsigned x)
{
    if (!sym) {
        if (x) {
            tagSYM *prev = 0;
            while (tagSYM *node = tls_dd80) {
                tls_dd80 = node->field_2c;
                if (!ItfPasInterf(x, node->field_1c->field_c->field_4->field_28)) {
                    node->field_2c = prev;
                    prev = node;
                } else {
                    node->field_39 = 0;
                }
            }
            tls_dd80 = prev;
        } else {
            while (tagSYM *node = tls_dd80) {
                tls_dd80 = node->field_2c;
                node->field_39 = 0;
            }
        }
        return;
    }
    if (sym->field_c == sym) {
        do {
            GdfMarkNonDeadIndirs(sym);
            sym = sym->field_10;
        } while (sym);
    } else {
        GdfMarkNonDeadIndirs(sym);
    }
    tagSYM *kept = 0;
    while (tagSYM *node = tls_dd80) {
        tls_dd80 = node->field_2c;
        if (node->field_39) {
            node->field_2c = kept;
            kept = node;
        }
    }
    tls_dd80 = kept;
}
