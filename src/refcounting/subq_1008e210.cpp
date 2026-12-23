// @ 0x1008e210 open 69%

// RefCountingOpt::RemoveRedundent: walks the tuple stream of a function and cleans
// up redundant reference-counting tuples (opcodes 0x520..0x522) whose lifetime
// information says they were already merged.

#include "tuple.h"
#include "pool.h"
#include <map>

struct tagSYM {
    char field_0[8];
    unsigned char kind, flags, flags_a, field_b;
    tagSYM *root;
    int field_10;
    int lifetime;
    Tuple *definition;
    int field_1c;
    unsigned reg;
    char field_24[0xd];
    unsigned char flags_31;
};
struct PushState {
    PushState *next;
    Tuple *instruction;
};
struct RefLifetimeInfo {
    Tuple *operand;
    char field_4[0x10];
    PushState *states;
    bool notMerged, merged;
    int field_1c;
    struct tagBV *sources;
};
struct SsaUse {
    Tuple *def;
    Tuple *use;
};
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    SsaUse *list;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    struct tagARC *incoming;
    struct tagARC *outgoing;
    char field_10[12];
    Tuple *marker;
    Tuple *last;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    struct tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0x48 - 0xc];
    int field_48;
};

typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
template<> RefLifetimeInfo *&LifetimeMap::operator[](const int &);

class RefCountingOpt {
    LifetimeMap lifetimes;
    void RemoveRedundent(tagFUNC *f);
};

// The instruction header bytes at 0x26 that this pass tests (bit 2: a ref tuple
// whose lifetime was already handled).
struct TupleBits { char pad[0x26]; unsigned char field_26; };

Tuple *DefinedBySingleLifetime(Tuple *, RefLifetimeInfo *);
Tuple *ChangeRefToAssign(tagFUNC *, Tuple *);
Tuple *RemoveRefInstr(tagFUNC *, Tuple *);
void ReplaceRefInstrLeaf(Tuple *, Tuple *);
void SummarizeAndCleanupRefInstr(Tuple *);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
int SsaAddForwardEdge();
void SetManagedInfoFromTuple(Tuple *, Tuple *);
void ChangeLeafType(Tuple *, TupleType);
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) SsaDefUses *tls_114cc;

void RefCountingOpt::RemoveRedundent(tagFUNC *f)
{
    Tuple *end = f->graph->last->last;
    for (Tuple *t = f->graph->first->marker->next; t != end; ) {
        Tuple *next = t->next;
        if (t->flags & TUPLE_IS_INSTR) {
            tls_dcbc = t->line;
            if (t->line)
                tls_dcb0 = t->line + f->field_48;
            unsigned op = t->opcode;
            if (op >= 0x520 && op <= 0x522) {
                Tuple *leaf = t->src;
                if (leaf->kind == 6 || !(((1u << leaf->kind) & 0xe) && leaf->sym->kind != 2 &&
                                        leaf->sym->lifetime)) {
                    // no lifetime to look at
                } else {
                    RefLifetimeInfo *info = lifetimes[leaf->sym->lifetime];
                    if (info->merged) {
                        for (PushState *state = info->states; state; state = state->next)
                            Tuple::Remove(state->instruction, 0);
                        info->states = 0;
                        if (op == 0x520 || op == 0x522) {
                            next = ChangeRefToAssign(f, t)->next;
                        } else if (t->prev->opcode == 0x581) {
                            Tuple::Remove(t->prev, 0);
                            SsaRemoveAllUses(t);
                            next = RemoveRefInstr(f, t);
                        }
                    } else if (((TupleBits *)t)->field_26 & 2) {
                        ((TupleBits *)t)->field_26 &= ~2;
                    } else if (op != 0x521) {
                        Tuple *def = DefinedBySingleLifetime(leaf, info);
                        if (!info->merged && op == 0x520) {
                            Tuple *assign = ChangeRefToAssign(f, t);
                            Tuple *value = Tuple::MakeIntConst(assign->type, 0);
                            Tuple *copy = Tuple::MakeUnary(0x510, assign->type, value, 0,
                                                          Tuple::InsertAfter, assign);
                            Tuple *tmp = Tuple::MakeTmpVar(copy->type);
                            SetManagedInfoFromTuple(tmp, copy);
                            Tuple *use = Tuple::MakeUnary(0x510, tmp->type, tmp, 0,
                                                         Tuple::InsertAfter, copy);
                            tmp->field_14 = (tmp->field_14 & ~1) | 2;
                            tmp->set_ssa_DefNo(SsaAddForwardEdge());
                            tmp->prev = use;
                            for (unsigned i = 0; i < ((SsaDefUses *)tls_114cc)[def->sym->lifetime >> 2].count; i++) {
                                SsaDefUses *uses = &((SsaDefUses *)tls_114cc)[def->sym->lifetime >> 2];
                                SsaUse entry = uses->list[i];
                                if (entry.use->opcode == 0x521)
                                    continue;
                                SsaRemoveAllUses(entry.use);
                                Tuple *entryCopy = Tuple::Copy(tmp, 0);
                                entryCopy->field_14 &= ~3;
                                entryCopy->set_ssa_DefNo(0);
                                entryCopy->prev = tmp;
                                ChangeLeafType(entryCopy, entry.def->type);
                                if (entry.use->opcode == 0x522 || entry.use->opcode == 0x520 ||
                                    entry.use->opcode == 0x523 || entry.use->opcode == 0x521) {
                                    ReplaceRefInstrLeaf(entry.use, entryCopy);
                                } else {
                                    Tuple::ReplaceSrc(entry.use, entry.def, entryCopy);
                                    SsaAddAllUses(entry.use);
                                }
                            }
                        }
                    }
                }
            }
        }
        t = next;
    }
}
