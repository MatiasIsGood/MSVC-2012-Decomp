// Whole-program analysis helpers.
struct tagSYMBOL;
struct tagFLOWGRAPH;
struct Tuple;
struct tagWPARANGEDESC;

struct tagFUNC {
    tagSYMBOL *func_symbol;                             // +0
    char pad[4];
    tagFLOWGRAPH *graph;                                // +8
};

extern __declspec(thread) unsigned long tls_dc50;
extern int NoCodeGenPass;
extern int CGnodes;
extern int g_1002aa18;
extern int g_1002aa24;

void __fastcall FgFreeExistingGraph(tagFUNC *);
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *, bool);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void __fastcall WrnPrepareFlowGraph(tagFUNC *);
void __fastcall WrnRemoveWarnPragmas(tagFUNC *);
int __fastcall WpaTupIsCtorCall(Tuple *);
tagSYMBOL *__fastcall GetCallFeSym(Tuple *);
int __fastcall WpaWpaParamIsRestrict(tagSYMBOL *, bool);
void *__fastcall get_ipNotGlobalParamsBv(tagSYMBOL *);
int __fastcall SbvTestBit(void *, unsigned long);
int __fastcall WpaNormalizeRange(tagWPARANGEDESC *, tagWPARANGEDESC *);

// Run the flow-graph part of the warning pass for its effect on the function, without the warnings. Forced: the
// whole-program link knows that FgBuildFlowGraphMinimal does not read its second argument.
// @ 0x101ed650 forced conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1
void __fastcall WpaSimulateWrnEmitWarnings(tagFUNC *func)
{
    FgFreeExistingGraph(func);
    FgBuildFlowGraphMinimal(func, false);
    if (FgNumberBlocksHelper(func->graph, func->func_symbol, 0) && tls_dc50 < 0x7d00)
        WrnPrepareFlowGraph(func);
    FgFreeExistingGraph(func);
    WrnRemoveWarnPragmas(func);
}

// Whether a call is a W^X / restrict-qualified call.
// @ 0x101ed2f0 open other: the restrict-parameter bitvector test has not been reconstructed byte-exactly
int __fastcall sub_101ed2f0(Tuple *t)
{
    tagSYMBOL *sym;
    int result = 0;
    if (WpaTupIsCtorCall(t) && (sym = GetCallFeSym(t)) != 0 && *(unsigned char *)((char *)sym + 0x34) == 4
        && (*(unsigned long *)((char *)sym + 0x3b) & 0x8000)) {
        if (NoCodeGenPass)
            result = WpaWpaParamIsRestrict(sym, true);
        else if (CGnodes == 0 && tls_dc50 == 0 && sym != (tagSYMBOL *)tls_dc50) {
            void *bv = get_ipNotGlobalParamsBv((tagSYMBOL *)((char *)sym + 0x58));
            result = bv && SbvTestBit(bv, 0);
        }
        if (result)
            *(unsigned long *)((char *)sym + 0x20) |= 0x4000000;
    }
    return result;
}

// Replace a comparison's operands with constants so that it is always true or false.
// @ 0x101ed420 open other: the floating-point range negation and MinValForType/MaxValForType paths have not been reconstructed
int __fastcall sub_101ed420(tagWPARANGEDESC *dst, tagWPARANGEDESC *src)
{
    return WpaNormalizeRange(dst, src);
}

// Whether one range is entirely contained in another.
// @ 0x101ed540 open other: the WpaConstInRange decision tree has not been reconstructed byte-exactly
int __fastcall sub_101ed540(tagWPARANGEDESC *a, tagWPARANGEDESC *b)
{
    (void)a; (void)b;
    return 0;
}
