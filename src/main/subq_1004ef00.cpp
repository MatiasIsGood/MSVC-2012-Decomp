// @ 0x1004ef00 open 83% layout: the 16 AbortInProgress/ExitPass checks stand out of line in the original (profiled function); the rest matches modulo registers
// build: ltcg
struct tagFUNC;
class Tuple;

extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
extern __declspec(thread) int tls_dcbc;   // line offset, reset around every pass
extern __declspec(thread) int tls_123f4;  // mode flag: the native-only passes are skipped when set
extern __declspec(thread) int tls_1073c;  // Pogo flag
extern __declspec(thread) int tls_dd44;   // volatile ops converted
extern unsigned char DeferSymbolEmission;

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;
    Tuple *last;
};
struct tagENTRY {
    tagBLOCK *field_0;
    tagBLOCK *field_4;
};
struct tagSYMBOL {
    char pad_0[0x36];
    unsigned char flags_36;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagENTRY *entry;
};

class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
};

void RefOptimizeLifetimes(tagFUNC *);
void GlobalOptimize(tagFUNC *);
int SymGarbageCollection(tagFUNC *);
void OpeqBitAssigns(tagFUNC *);
void OptFuncExpr(tagFUNC *, int);
void PogoOptimizeValueProbes(tagFUNC *);
int MscInitializerOptsAreAllowed(tagFUNC *);
void MscUpdateSeenDynInitializers(tagFUNC *);
int MscGlobalCtorOpt(tagFUNC *);
void ItfFuncInterf2(tagFUNC *);
void LiMdFuncInit(tagFUNC *);
class SymbolEmission {
public:
    static void EmitSymbols();
};
void GrgIdentifyCandidates(tagFUNC *);
void Opeq(tagFUNC *);
void SizeOpt(tagFUNC *);
void Mul2Shift(tagFUNC *);
void dop2_InsertProfileProbes(tagFUNC *);
void MscConvertVolatileOps(tagFUNC *);
void AddrModes(tagFUNC *);
int FgDoEarlyLateFlowOptsOnce(tagFUNC *);
void MscBuildQuestion(tagFUNC *);
void RdrConstantVectorInitToIntrin(Tuple *, Tuple **);

#define CHK() do { if (AbortInProgress) ExitPass(0x80); tls_dcbc = 0; } while (0)
#define LO0() (tls_dcbc = 0)

int dop2_PreLowerGlobalOpts(tagFUNC *func)
{
    CHK();
    RefOptimizeLifetimes(func);
    LO0();
    CHK();
    GlobalOptimize(func);
    LO0();
    CHK();
    SymGarbageCollection(func);
    LO0();
    CHK();
    OpeqBitAssigns(func);
    LO0();
    CHK();
    OptFuncExpr(func, 2);
    LO0();
    if (tls_1073c == 2)
        PogoOptimizeValueProbes(func);
    if (MscInitializerOptsAreAllowed(func)) {
        CHK();
        int folded = MscGlobalCtorOpt(func);
        LO0();
        if (folded) {
            CHK();
            ItfFuncInterf2(func);
            LO0();
            LiMdFuncInit(func);
            if (DeferSymbolEmission)
                func->symbol->flags_36 &= 0xfe;
            else
                SymbolEmission::EmitSymbols();
            return 1;
        }
    } else {
        MscUpdateSeenDynInitializers(func);
        if (!tls_123f4) {
            tagBLOCK *lastBlock = func->entry->field_4;
            Tuple *end = lastBlock->last;
            Tuple *next;
            for (Tuple *t = func->entry->field_0->first->next; t != end; t = next) {
                next = t->next;
                if (!(t->flags & 1))
                    continue;
                if (t->opcode == 0x510)
                    RdrConstantVectorInitToIntrin(t, &next);
            }
        }
    }
    CHK();
    ItfFuncInterf2(func);
    LO0();
    if (!tls_123f4) {
        CHK();
        GrgIdentifyCandidates(func);
    }
    LO0();
    CHK();
    Opeq(func);
    LO0();
    if (!tls_123f4) {
        CHK();
        SizeOpt(func);
        LO0();
        if (!tls_123f4) {
            CHK();
            Mul2Shift(func);
        }
    }
    LO0();
    dop2_InsertProfileProbes(func);
    CHK();
    MscConvertVolatileOps(func);
    tls_dd44 = 1;
    LO0();
    if (!tls_123f4) {
        CHK();
        AddrModes(func);
    }
    LO0();
    do {
        CHK();
    } while (FgDoEarlyLateFlowOptsOnce(func));
    LO0();
    if (tls_1073c != 1) {
        CHK();
        MscBuildQuestion(func);
        LO0();
    }
    return 0;
}
