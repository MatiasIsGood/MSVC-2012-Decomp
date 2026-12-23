// @ 0x10138c60 open 57% inline: the original inlines HshUpdateKillLists (its tuple walk, HshInsertKill's getmem/SbvSetBit node creation and the PAS tree walk) and drives HshTable at tls+0xe0e8; ours keeps HshInsertKill out of line and does not rebuild the sparse-BV nodes, so it is 352 bytes against 590
// HshBuildKillLists from hash.obj: rebuilds every symbol's kill lists, then
// injects the collected big-PAS data and rebuilds the alias/indirect kill vectors.
#include "tuple.h"

struct tagSYM;
struct tagPAS;
struct tagPASBVPAIR;
struct tagBV;
struct tagSBV;

struct KillNode {
    KillNode *next;      // 0x00
    char pad_4[4];
    tagSYM *sym;         // 0x08
    char pad_c[4];
};
struct DepList {
    char pad_0[0xc];
    Tuple *first;        // 0x0c
};
struct tagSYM {
    char pad_0[0x1c];
    DepList *field_1c;   // 0x1c: definitions of the operands
    unsigned field_20;   // 0x20
    char pad_24[0x3c - 0x24];
    KillNode *field_3c;  // 0x3c: symbols killed by this one
    KillNode *field_40;  // 0x40
    char pad_44[4];
    tagBV *field_48;     // 0x48
};
struct HSH {
    HSH *next;           // 0x00
    char pad_4[0xc];
    tagSYM *var;         // 0x10
};
struct tagPAS {
    tagPAS *next;        // 0x00
    struct PasLeaf *leaves;  // 0x04
};
struct PasLeaf {
    char pad_0[8];
    unsigned char tag;   // 0x08: 0xc when what follows is a list of child nodes
    char pad_9[0x10 - 9];
    PasLeaf *next;       // 0x10
    char pad_14[0x24 - 0x14];
    tagSYM *sym;         // 0x24
    char pad_28[0x38 - 0x28];
    tagPAS *children;    // 0x38
};

struct ThreadState {
    char pad_0[0xe0e8];
    HSH *HshTable[101];                    // 0xe0e8: the hash table
    char pad_e27c[0xeab4 - 0xe27c];
    tagPASBVPAIR *bigPasKillVectorSummary; // 0xeab4
    int inMassiveKillComputation;         // 0xeab8
};
extern "C" int _tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
#define TLS ((ThreadState *)((void **)__readfsdword(0x2c))[_tls_index])

extern const unsigned __int64 BIT_masks[];
extern const unsigned g_100013b4[];

char *__fastcall getmem(unsigned, unsigned);
tagPAS *__fastcall ItfGetPas(unsigned pas);
void __fastcall HshInsertKill(tagSYM *sym, tagSYM *kill);
void __fastcall HshAddToKillList(tagSYM *sym, tagSYM *kill);
void __fastcall HshUpdateKillVectors(tagSYM *sym);
void __fastcall HshInjectMassiveData(tagPASBVPAIR *pair);
void __fastcall ItfFreePasBvPairs(tagPASBVPAIR **list);
void __fastcall HshRebuildAllAliasIndirKillVector();
tagBV *__fastcall BvAllocPbv(unsigned pool);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *bv, unsigned bit);

void __fastcall HshBuildKillLists()
{
    ThreadState *tls = TLS;
    tls->inMassiveKillComputation = 1;
    tls->bigPasKillVectorSummary = 0;
    for (int i = 0; i < 101; i++)
        for (HSH *h = tls->HshTable[i]; h; h = h->next) {
            tagSYM *sym = h->var;
            for (Tuple *t = sym->field_1c->first; t; t = t->next) {
                unsigned mask = (1u << t->kind) & 6;
                if (mask) {
                    KillNode *node = t->sym->field_3c;
                    while (node && node->sym != sym)
                        node = node->next;
                    if (!node)
                        HshInsertKill(t->sym, sym);
                } else if ((1u << t->kind) & 0x60) {
                    HshAddToKillList(t->sym, sym);
                } else if (t->kind == 0xb) {
                    tagPAS *node = ItfGetPas((unsigned)t->sym);
                    tagPAS *parent = 0;
                    while (node) {
                        PasLeaf *leaf = node->leaves;
                        if (leaf->tag == 0xc) {
                            parent = node;
                            node = leaf->children;
                            if (!node) {
                                node = parent->next;
                                continue;
                            }
                            leaf = node->leaves;
                        }
                        for (; leaf; leaf = leaf->next)
                            HshAddToKillList(leaf->sym, sym);
                        node = node->next;
                        if (!node) {
                            if (!parent)
                                break;
                            node = parent->next;
                            parent = 0;
                        }
                    }
                }
            }
        }
    tls->inMassiveKillComputation = 0;
    HshInjectMassiveData(tls->bigPasKillVectorSummary);
    ItfFreePasBvPairs(&tls->bigPasKillVectorSummary);
    HshRebuildAllAliasIndirKillVector();
}
