// Functions of ssa_alias.obj, sizeopt.obj and ssa_core.obj reconstructed together.
// Offsets are read off the code of 17.00.61030.
// build: /O2
#include "tuple.h"

// Symbols, as these functions see them.
struct tagSYM {
    int field_0;                    // 0x00
    int field_4;                    // 0x04
    unsigned char kind;             // 0x08
    unsigned char field_9;
    unsigned char field_a;          // 0x0a
    unsigned char field_b;
    tagSYM *field_c;                // 0x0c
    tagSYM *field_10;               // 0x10
    int field_14;
    int field_18;
    int field_1c;
    unsigned field_20;              // 0x20
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;                   // 0x38
    int field_3c;
    int field_40;
    int field_44;                   // 0x44
};

// A node of the PAS list returned by ItfGetPas.
struct TagPasNode {
    TagPasNode *next;               // 0x00
    tagSYM *sym;                    // 0x04
};

TagPasNode *__fastcall ItfGetPas(unsigned index);

extern const unsigned RegAttrib[];
extern int NoCodeGenPass;
extern __declspec(thread) int tls_114a8;

// @ 0x10084a70 open 85%
void __fastcall SsaOptInitializeInstr(Tuple *t, int flag)
{
    Tuple *leaf = t->src;
    t->field_14 = 0;
    int pass = 0;
    while (leaf || (!pass++ && (leaf = t->dst))) {
            if ((1 << leaf->kind) & 0xffe) {
                leaf->prev = 0;
                leaf->field_14 = 0;
            }
            if (leaf->kind == 3) {
                for (tagSYM *sym = ((tagSYM *)leaf->field_24)->field_c; sym; sym = sym->field_10)
                    sym->field_a |= 0x80;
            }
            if (!flag) {
                if (leaf->kind == 1)
                    ++tls_114a8;
                else if (leaf->kind == 2) {
                    tagSYM *sym = (tagSYM *)leaf->field_24;
                    if (sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6
                        || (NoCodeGenPass && (sym->field_44 & 4)))
                        ++tls_114a8;
                }
            } else if ((1 << leaf->kind) & 0x66) {
                if (leaf->kind == 1) {
                    tagSYM *sym = (tagSYM *)leaf->field_28;
                    if (!sym || sym->kind != 1 || !(RegAttrib[sym->field_20] & 4))
                        ++tls_114a8;
                } else {
                    ++tls_114a8;
                }
            }
            leaf = leaf->next;
    }

    if (t->kind == 0x12) {
        unsigned short op = t->field_48;
        if (op == 0xdb || op == 0x11e || op == 0x14c) {
            for (Tuple *p = t->dst; p; p = p->next) {
                if (p->kind != 0xb)
                    continue;
                TagPasNode *node = ItfGetPas((unsigned)p->field_24);
                TagPasNode *outer = 0;
                while (node) {
                    tagSYM *sym = node->sym;
                    if (sym->kind == 0xc) {
                        outer = node;
                        node = (TagPasNode *)sym->field_38;
                        if (!node) {
                            node = outer->next;
                            continue;
                        }
                        sym = node->sym;
                    }
                    for (; sym; sym = sym->field_10)
                        sym->field_a |= 0x80;
                    node = node->next;
                    if (!node && outer) {
                        node = outer->next;
                        outer = 0;
                    }
                }
            }
        }
    }
}
