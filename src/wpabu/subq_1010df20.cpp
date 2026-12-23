// @ 0x1010df20 open
// WpaBUProcessDefinitions from wpabu.obj: marks the symbols a tuple defines as
// not restrict, following calls and push-state funclets.
// build: ltcg
#include "tuple.h"

enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };

struct tagCALLGRAPHNODE;

// The WPA symbol: the full symbol behind the root link at 0xc.
struct tagSYMLINK {
    int field_0;
    tagSYMBOL *field_4;
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;          // 0x04
    unsigned char kind;         // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYMLINK *owner;          // 0x0c
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;             // 0x20
    char field_24[0x10];
    unsigned char kind;         // 0x34
    char field_35[0x23];
    tagCALLGRAPHNODE *entry;    // 0x58
};
#pragma pack(pop)

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, Fcvtcil;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

struct tagFUNC {
    tagSYMBOL *symbol;
};
// The thread's state from offset 8 on (tls_dccc at 0xdccc of the block).
struct ThreadState {
    char pad_0[0xdcc4];
    tagFUNC *func;              // 0xdccc absolute
};
extern __declspec(thread) unsigned char tls_0[0xdcd0];

int WpaSymCanBeRestrict(tagSYM *sym);
Tuple *WpaBUFindDef(Tuple *use, Tuple *operand);
int WpaTupCanConsiderRestrictSym(Tuple *t);
int WpaSymIsRestrict(tagSYM *sym, int user);
int WpaSymIsGlobal(tagSYM *sym);
void WpaSetSymNoRestrict(tagSYM *sym, WPA_PHASE phase);
int WpaCallIsUnvisited(Tuple *call);
int WpaTupIsRestrictCall(Tuple *t);
Tuple *EhFuncletTuples(Tuple *t);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *symbol, unsigned value);

namespace InterProceduralRestrictAnalysis {
class RestrictnessNode {};
class FunctionRestrictnessNode : public RestrictnessNode {};
RestrictnessNode *GetSymbolRestrictnessNode(tagSYMBOL *symbol);
void AddRestrictToRestrictDependencyEdge(tagCALLGRAPHNODE *node, RestrictnessNode *dependent,
                                        RestrictnessNode *source);
}

template<int Pool, class T, class A> T *Allocate(A &&a);

int WpaSymIsGlobal(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->owner->field_4;
    return symbol && (symbol->flags & 0x20);
}

void WpaSetSymNoRestrict(tagSYM *sym, WPA_PHASE)
{
    tagSYMBOL *symbol = sym->owner->field_4;
    if (symbol->kind == 1)
        SSSetIsWpaNoRestrict(symbol, 1);
}

// The tuple argument is dead: LTCG passes whatever is in edx.
void WpaBottomUpSetSymNoRestrict(tagSYM *sym, Tuple *, WPA_PHASE phase)
{
    if (phase == WPAP_BOTTOMUP && WpaSymIsGlobal(sym))
        WpaSymIsRestrict(sym, 0);
    WpaSetSymNoRestrict(sym, phase);
}

__declspec(noinline) bool IsEnabled()
{
    return Ltcg.value && !Fcvtcil.value && CGnodes.value;
}

void WpaBUProcessDefinitions(Tuple *t, WPA_PHASE phase, int inPushState)
{
    Tuple *l;
    if (inPushState != 0) {
        for (l = t->dst; l; l = l->next)
            if (WpaTupCanConsiderRestrictSym(l))
                WpaBottomUpSetSymNoRestrict(l->sym, t, phase);
        return;
    }
    switch (t->opcode) {
    case 0x510: {
        Tuple *dst = t->dst;
        if (dst->kind == 2 && WpaSymCanBeRestrict(dst->sym)) {
            if (dst->operandFlags & 0x100) {
                WpaBottomUpSetSymNoRestrict(dst->sym, t, phase);
                break;
            }
            Tuple *src = t->src;
            if (src->kind != 7 || *(__int64 *)&src->field_28 != 0) {
                Tuple *def = WpaBUFindDef(t, src);
                if (def) {
                    if (def->kind == 0xe) {
                        if (WpaSymIsRestrict(dst->sym, 0) && !WpaSymIsGlobal(dst->sym) &&
                            WpaCallIsUnvisited(def) && phase != WPAP_BOTTOMUP && IsEnabled()) {
                            tagSYMBOL *symbol = dst->sym->owner->field_4;
                            ThreadState *state = (ThreadState *)&tls_0[8];
                            __assume(state != 0);
                            tagCALLGRAPHNODE *node = state->func->symbol->entry;
                            tagSYMBOL *fe = Tuple::GetCallFeSym(def);
                            InterProceduralRestrictAnalysis::AddRestrictToRestrictDependencyEdge(
                                node,
                                InterProceduralRestrictAnalysis::GetSymbolRestrictnessNode(symbol),
                                Allocate<45, InterProceduralRestrictAnalysis::FunctionRestrictnessNode>(fe));
                            break;
                        }
                        if (WpaTupIsRestrictCall(def))
                            break;
                    }
                }
                WpaBottomUpSetSymNoRestrict(dst->sym, t, phase);
            }
        }
        break;
    }
    case 0x555:
        break;
    case 0x579:
        for (l = EhFuncletTuples(t); l; l = l->next)
            if (l->flags & 1)
                WpaBUProcessDefinitions(l, phase, 1);
        break;
    default:
        for (l = t->dst; l; l = l->next)
            if (!(l->operandFlags & 0x20000) && l->kind == 2 && WpaSymCanBeRestrict(l->sym))
                WpaBottomUpSetSymNoRestrict(l->sym, t, phase);
        break;
    }
}
