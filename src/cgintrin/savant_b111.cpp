// Functions of batch 111: CgiChangeToCall (cgintrin.obj), WrnEmitWarnings (warn.obj) and
// initializers_available (p2symtab.obj).
#include "tuple.h"
#include <intrin.h>

// ---------------------------------------------------------------------------------------------------
// Shared declarations.

struct tagFLOWGRAPH;

// A module record, as far as these functions read it.
struct tagMOD {
    char field_0[0x4c];
    unsigned char field_4c;         // +0x4c
};

// ===================================================================================================
// CgiChangeToCall: turns an intrinsic call into a call of the library function of the same name.

// One entry of the intrinsic-name table: the name of the library function, then 0x14 more bytes.
struct IntrinsicName {
    char *name;                    // +0
    char pad[0x14];
};
extern IntrinsicName g_102e7684[];
extern char *g_1001cd00;           // "_vcomp_flush"
extern char *g_1001cd18;           // "_vcomp_fork"

tagSYMBOL *libentry(const char *name, int type, unsigned long flags);
Tuple *sub_10048030(tagSYMBOL *symbol);                                  // Tuple::MakeUserAddr
Tuple *sub_101517c0(Tuple *instr, unsigned long opcode, Tuple *src, unsigned char condition);  // Tuple::ChangeToCall
Tuple *sub_100bdc80(Tuple *instr);                                       // LoLowerCall

// @ 0x10151710 open 73% other: the entry's 4-byte padding and a placeholder push around MakeUserAddr are missing (neither
// shrinkwrap off nor frame align pad helps); the profile's block order differs too
Tuple *CgiChangeToCall(Tuple *instr)
{
    char *name;
    int intrinNum = instr->intrinNum;
    switch (intrinNum) {
    case 0xa4: name = "strcpy"; break;
    case 0xa5: name = "strcmp"; break;
    case 0xa7: name = "strlen"; break;
    case 0xaa: name = "memcmp"; break;
    case 0x34c: name = "wcscpy"; break;
    case 0x34d: name = "wcscmp"; break;
    case 0x34f: name = "wcslen"; break;
    case 0x5fd: name = g_1001cd18; break;
    case 0xbb2: name = g_1001cd00; break;
    default:
        name = g_102e7684[intrinNum].name;
        instr->src = Tuple::ReverseList(instr->src);
        break;
    }
    tagSYMBOL *sym = libentry(name, 0, 0);
    Tuple *addr = sub_10048030(sym);
    return sub_100bdc80(sub_101517c0(instr, 0x18, addr, 0));
}

// ===================================================================================================
// WrnEmitWarnings: runs the warning passes over the function's flow graph.

// The function record, as far as WrnEmitWarnings reads it.
struct tagFUNC {
    tagSYMBOL *symbol;              // +0
    int field_4;
    tagFLOWGRAPH *graph;            // +8
    char field_c[0xe6 - 0xc];
    unsigned char field_e6;         // +0xe6: bit 0 set when the warnings are done already
    char field_e7;
    unsigned long field_e8;         // +0xe8
};

// The thread block, as far as WrnEmitWarnings reads it.  The base is taken the way the
// original does: fs:[0x2c] -> tls_index slot, one pointer reused for every field.
struct GlobalState {
    char field_0[0x388];
    unsigned char field_388;        // +0x388
};
struct C2State {
    char field_0[0x850];
    GlobalState *field_850;         // +0x850
    char field_854[0xdc50 - 0x854];
    unsigned long field_dc50;       // +0xdc50
    char field_dc54[0x1155c - 0xdc54];
    unsigned long field_1155c;      // +0x1155c
    char field_11560[0x123f4 - 0x11560];
    int field_123f4;                // +0x123f4
};
extern "C" int __tls_index;

enum tagMEMPOOL { MEMPOOL_8 = 8, MEMPOOL_9 = 9 };

void freemem(tagMEMPOOL pool);
void FgFreeExistingGraph(tagFUNC *func);
void WrnCanonicalizeWarnPragmas(tagFUNC *func);
// The linked build drops the second argument, which the callee never reads.
#pragma warning(disable: 4483)
extern "C" void __fastcall __identifier("?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z")(tagFUNC *func);
#pragma warning(default: 4483)
unsigned FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *symbol, int level);
void WrnPrepareFlowGraph(tagFUNC *func);
void WrnUnreachable(tagFUNC *func);
void WrnVirtualConstantFoldCompare(tagFUNC *func);
void WrnReturn(tagFUNC *func);
int FuncHasScopeExitFlow(tagFUNC *func);
void FgNaturalLoopRecog(tagFUNC *func);
void WrnFixExitGotoArcs(tagFUNC *func);
void WrnUninitSyms(tagFUNC *func);
void WrnRemoveWarnPragmas(tagFUNC *func);
