// Whether the operand argument of a call is restrict, during bottom-up WPA (wpabu.obj).
struct tagSSR;
struct tagBV;
struct tagFUNC;
struct tagCALLGRAPHNODE;
struct tagSYMBOL;
struct tagSYM;

class Tuple {
public:
    void *vtable;                 // 0x00
    Tuple *next;                  // 0x04
    unsigned opcode;              // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;
    unsigned char condition;
    unsigned typeBits;            // 0x10
    unsigned field_14;
    Tuple *prev;                  // 0x18
    unsigned operandFlags;        // 0x1c
    unsigned short line;          // 0x20
    unsigned short symbolTag;
    union { int field_24; tagSYM *sym; };
    union { int field_28; void *reg; };
    union { int field_2c; Tuple *parameters; };
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
    static Tuple *FindUseSym(Tuple *, tagSYM *, Tuple **);
    static tagSYMBOL *GetCallFeSym(Tuple *);
};

struct tagSYM {
    char field_0[0xc];
    tagSSR *ssr;                  // 0x0c
    char field_10[8];
    Tuple *def;                   // 0x18
};
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;               // 0x20
    char field_24[0x34];
    tagCALLGRAPHNODE *entry;      // 0x58
};
struct tagSSR {
    char field_0[4];
    tagSSR *field_4;              // 0x04
    char field_8[4];
    unsigned key;                 // 0x0c
};
struct tagCALLGRAPHNODE {
    char field_0[0x28];
    void *constParams;
    void *constGlobals;
    void *alignments;
    void *ranges;
    void *restrictParams;
    void *almostRestrictParams;
    char field_38[4];
    tagBV *modSet;                // 0x3c
    tagBV *refSet;                // 0x40
};
struct tagFUNC {
    tagSYMBOL *symbol;            // 0x00
};

enum WPA_PHASE { WPA_PHASE_ANY };
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern __declspec(thread) tagFUNC *tls_dccc;

int IsEnabled();
int WpaSymIsGlobal(tagSSR *);
int WpaSymIsRestrict(tagSSR *, int);
int WpaSymIsUserRestrict(tagSSR *);
int SbvTestBit(tagBV *, unsigned);
int WpaGetActualParamPos(Tuple *, Tuple *);
int WpaTupIsNoAliasIntrinsicCall(Tuple *, int);
int WpaTupIsNoAliasCall(Tuple *);
int WpaCallIsUnvisited(Tuple *);
struct tagCALLGRAPHNODE *WpaChkCallCG(Tuple *);
int WpaBUInstrHasNoAlivePtrResults(Tuple *);
int WpaGlobalPassedAsParameterIsUnaffectedInCallee(Tuple *, tagSSR *);
int WpaSideEffectOfCalleeKnown(Tuple *);
int WpaCallParamIsAlmostRestrict(Tuple *, int);
struct RestrictnessNode;
RestrictnessNode *GetSymbolRestrictnessNode(tagSYMBOL *);
void AddRestrictToRestrictDependencyEdge(tagCALLGRAPHNODE *, RestrictnessNode *);
class GlobalSideEffectNode;
class ParameterPreservesRestrictnessNode;
void AddPendingGlobalSideEffect(GlobalSideEffectNode *);
template<int Pool, class T, class A> T *Allocate(A &&);
template<int Pool, class T, class A, class B> T *Allocate(A &&, B &&);

// @ 0x100cf640 open 45%
int __fastcall WpaBUOpargIsRestrict(Tuple *call, int pos, WPA_PHASE mode)
{
    tagSSR *callee = call->src->sym->ssr->field_4;
    Tuple *arg = call->dst;

    if (((1u << arg->kind) & 6) == 0 || arg->sym->def == 0)
        return 0;
    Tuple *use;
    Tuple *user = Tuple::FindUseSym(call, arg->sym, &use);
    if (!user)
        return 0;
    int p = WpaGetActualParamPos(user, use);
    if (WpaTupIsNoAliasIntrinsicCall(user, p))
        return 1;
    if (user->kind == 0xe) {
        if (WpaTupIsNoAliasCall(user) && WpaBUInstrHasNoAlivePtrResults(user))
            return 1;
        if (mode == 2) {
            if (IsEnabled() && !WpaSymIsGlobal(callee)) {
                if (!WpaSymIsRestrict(callee, 0) || WpaSymIsUserRestrict(callee)) {
                    // the restrict-to-restrict dependency of the callee's parameter and the argument
                    tagCALLGRAPHNODE *fe = tls_dccc->symbol->entry;
                    tagSYMBOL *argSym = Tuple::GetCallFeSym(user);
                    Allocate<45, ParameterPreservesRestrictnessNode>(argSym, p);
                    AddRestrictToRestrictDependencyEdge(fe, GetSymbolRestrictnessNode(argSym));
                }
            }
        } else if (WpaCallIsUnvisited(user)) {
            if (WpaChkCallCG(user) == 0)
                return 0;
        }
    }
    return 0;
}
