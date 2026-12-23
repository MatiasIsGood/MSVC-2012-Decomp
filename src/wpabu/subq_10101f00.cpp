// @ 0x10101f00 open 76%
// WpaReturnIsRestrict from wpabu.obj: whether the value a return tuple returns is restrict.
// build: ltcg
#include "tuple.h"

struct tagCALLGRAPHNODE;
struct tagFUNC { tagSYMBOL *symbol; };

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

struct tagSYMLINK {
    int field_0;
    tagSYMBOL *field_4;
};
// The WPA symbol: kind at 8, the full symbol behind the root link at 0xc.
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;          // 0x04
    unsigned char kind;         // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYMLINK *owner;          // 0x0c
};

class RestrictnessNode {};
namespace InterProceduralRestrictAnalysis {
class FunctionRestrictnessNode : public RestrictnessNode {};
RestrictnessNode *GetSymbolRestrictnessNode(tagSYMBOL *symbol);
void AddRestrictToRestrictDependencyEdge(tagCALLGRAPHNODE *node, RestrictnessNode *dependent,
                                         RestrictnessNode *source);
}

struct ThreadState {
    char pad_0[0xdcc4];
    tagFUNC *func;              // 0xdccc absolute
};
extern __declspec(thread) unsigned char tls_0[0xdcd0];

int WpaSymIsRestrict(tagSYM *sym, int user);
int WpaTupIsRestrictCall(Tuple *t);
int WpaCallIsUnvisited(Tuple *call);
Tuple *WpaBUFindDef(Tuple *use, Tuple *operand);
bool IsEnabled();
bool SymbolRestrictnessPending(tagSYMBOL *symbol);
template<int Pool, class T, class A> T *Allocate(A &&a);

bool __fastcall WpaReturnIsRestrict(Tuple *t)
{
    Tuple *src = t->src;
    unsigned char kind = src->kind;
    tagSYMBOL *dependent = 0;

    if (kind == 7) {
        if ((src->field_28 | src->field_2c) == 0)
            return true;
    } else if (kind == 2) {
        tagSYM *sym = src->sym;
        dependent = sym->owner->field_4;
        if (!dependent) {
            if (WpaSymIsRestrict(sym, 0)) {
                if (IsEnabled() && SymbolRestrictnessPending(dependent)) {
                    tagCALLGRAPHNODE *node = ((ThreadState *)&tls_0[8])->func->symbol->entry;
                    AddRestrictToRestrictDependencyEdge(node,
                        InterProceduralRestrictAnalysis::GetSymbolRestrictnessNode(dependent),
                        Allocate<45, InterProceduralRestrictAnalysis::FunctionRestrictnessNode>(dependent));
                }
            }
        } else if (sym->kind == 4) {
            if (WpaSymIsRestrict(sym, 0)) {
                if (IsEnabled()) {
                    tagCALLGRAPHNODE *node = ((ThreadState *)&tls_0[8])->func->symbol->entry;
                    AddRestrictToRestrictDependencyEdge(node,
                        InterProceduralRestrictAnalysis::GetSymbolRestrictnessNode(dependent),
                        Allocate<45, InterProceduralRestrictAnalysis::FunctionRestrictnessNode>(dependent));
                }
            }
        } else {
            Tuple *def = WpaBUFindDef(t, src);
            if (!def)
                return false;
            if (WpaCallIsUnvisited(def)) {
                if (IsEnabled()) {
                    tagSYMBOL *fe = Tuple::GetCallFeSym(def);
                    tagCALLGRAPHNODE *node = ((ThreadState *)&tls_0[8])->func->symbol->entry;
                    AddRestrictToRestrictDependencyEdge(node,
                        InterProceduralRestrictAnalysis::GetSymbolRestrictnessNode(dependent),
                        Allocate<45, InterProceduralRestrictAnalysis::FunctionRestrictnessNode>(fe));
                }
            }
        }
    } else if (kind == 0xe) {
        if (!WpaTupIsRestrictCall(src)) {
            if (src->opcode == 0x510) {
                Tuple *s = src->src;
                int mask = (1 << s->kind) & 0x60;
                if (mask == 0 && s->kind == 2) {
                    tagSYM *sym = s->sym;
                    tagSYMBOL *symbol = sym->owner->field_4;
                    if (symbol)
                        return WpaSymIsRestrict(sym, 0);
                }
            }
        }
    } else if (!WpaCallIsUnvisited(src)) {
        if (IsEnabled()) {
            tagSYMBOL *fe = Tuple::GetCallFeSym(src);
            tagCALLGRAPHNODE *node = ((ThreadState *)&tls_0[8])->func->symbol->entry;
            AddRestrictToRestrictDependencyEdge(node,
                InterProceduralRestrictAnalysis::GetSymbolRestrictnessNode(dependent),
                Allocate<45, InterProceduralRestrictAnalysis::FunctionRestrictnessNode>(fe));
        }
    }
    return true;
}
