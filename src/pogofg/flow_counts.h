// The flow graph of a function with the counts of its profile, as the passes of pogofg.obj see it.
#pragma once
#include "accessors.h"

struct tagBLOCK;
struct tagSYMBOL;
struct tagGRAPH;
struct tagGRAPHNODE;
struct tagGRAPHEDGE;
class Tuple;

template <class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
};
class ValidateNoWorkerWrite {};

// Tuple::kind
enum { KIND_CALL = 0x0e, KIND_BRANCH = 0x11, KIND_INTRINSIC = 0x12, KIND_SWITCH = 0x13, KIND_PRAGMA = 0x14, KIND_BLOCK = 0x19, KIND_LABEL = 0x1a };
enum { TUPLE_IS_INSTR = 1, TUPLE_FLAG_8 = 8 };          // Tuple::flags
enum { OP_JUMP_IF = 0x54d, OP_PROBE = 0x58f };          // Tuple::opcode
// tagPROBEINFO::kind of the pragmas that stand for a probe or for the ends of a region that is scaled
enum { PROBE_CALL = 4, PROBE_SPLIT = 5, PROBE_REGION_START = 0xf, PROBE_REGION_END = 0x10, PROBE_INTRINSIC = 0x12,
       PROBE_BRANCH = 0x13, PROBE_SWITCH = 0x14, PROBE_SWITCH_VALUES = 0x15, PROBE_FIXED = 0xc };

enum { SWITCH_CASES_ONLY = 4 };                         // the cases are counted, the switch itself is not

struct ProbeCounters {
    char field_0[0x1c];
    __int64 *values;                                    // 0x1c
    unsigned *callProbes;                               // 0x20
    char field_24[0x1c];
};
// What a profile knows about a branch or a switch; a pragma tuple has the first fields only.
struct tagPROBEINFO {
    ProbeCounters *counters;
    int kind;                                           // 0x4
    int id;                                             // 0x8
    int field_c;
    union {
        int merged;                                     // 0x10: 3 for a branch whose counts were put together
        unsigned *valueCount;                           //       of a switch: how many values were counted
    };
    union {
        struct {
            unsigned char copy;                         // 0x14: which copy of the branch it is
            unsigned char field_15;
            unsigned short flags;                       // 0x16
        };
        int callCopy;                                   // 0x14: of a call
    };
    union {
        int field_18;
        __int64 fixedCount;                             // 0x18: of a probe that needs no counter
        struct {
            __int64 **valueCounts;                      // 0x18: how often each of the values came
            __int64 *total;                             // 0x1c: how often a switch ran
        };
    };
    union {
        __int64 taken;                                  // 0x20
        struct {
            int switchKind;                             //       SWITCH_CASES_ONLY or another number
            int switchFlags;                            // 0x24
        };
    };
    __int64 notTaken;                                   // 0x28
    __int64 defaultCount;                               // 0x30: of a switch
    __int64 defaultProbability;                         // 0x38
    __int64 field_40;
    unsigned char field_48;
    unsigned char filled : 1;                           // 0x49: notTaken holds the count of the calls that left
    unsigned char isCall : 1;
    unsigned char field_49_2 : 1;
    unsigned char field_49_3 : 1;
    unsigned char field_49_4 : 1;
    unsigned char simulated : 1;                        // the block is split here for an exception
    unsigned char mayThrow : 1;
    unsigned char field_49_7 : 1;
    unsigned char field_4a;
};

#pragma pack(push, 1)
struct BottomUpInformation { bool get_ipIsNoReturn(); };
struct CallGraphNode {
    char field_0[0x50];
    BottomUpInformation summary;                        // 0x50
    char field_51[0xab];
    int flags;                                          // 0xfc
};
struct tagSYMBOL {
    int field_0;
    int kind;                                           // 0x4
    char field_8[0x18];
    unsigned char flags;                                // 0x20
    char field_21[0x13];
    unsigned char symbolClass;                          // 0x34
    char field_35[2];
    Tuple *label;                                       // 0x37: of a label's symbol
    unsigned field_3b_0 : 15;                               // 0x3b
    unsigned mayNotReturn : 1;
    unsigned field_3b_16 : 16;
    char field_3f[8];
    unsigned char flags_47;                             // 0x47
    char field_48[0x10];
    CallGraphNode *node;                                // 0x58
};
#pragma pack(pop)

struct CaseCounts {
    __int64 count;
    __int64 field_8[2];
    __int64 probability;                                // 0x18: in units of 1/100000000
};
struct SwitchCase {
    int field_0;
    SwitchCase *next;                                   // 0x4
    char field_8[0x10];
    Tuple *label;                                       // 0x18
    int field_1c;
    CaseCounts *counts;                                 // 0x20
};

class Tuple {
public:
    int field_0;
    Tuple *next;                                        // 0x4
    unsigned opcode;                                    // 0x8
    unsigned char kind;                                 // 0xc
    unsigned char flags;                                // 0xd
    unsigned char field_e[2];
    int field_10;
    int field_14;
    Tuple *prev;                                        // 0x18
    int field_1c;
    unsigned short line;                                // 0x20
    unsigned short field_22;
    union {
        tagSYMBOL *symbol;                              // 0x24: of a label operand
        struct {
            unsigned char field_24;
            unsigned char operation;                    // 0x25: of an instruction
        };
    };
    union {
        tagBLOCK *block;                                // 0x28: of a block tuple
        tagPROBEINFO *probe;                            //       of a branch or a pragma
    };
    tagSYMBOL *labelSymbol;                             // 0x2c: of a label
    Tuple *label;                                       // 0x30: the operand that names a branch's target
    int field_34;
    int field_38;
    Tuple *condition;                                   // 0x3c: what a branch tests; the default label of a switch
    SwitchCase *cases;                                  // 0x40
    int field_44;
    unsigned short intrinsic;                           // 0x48

    static void Free(Tuple *);
    static Tuple *MakeProbeWithInfo(tagPROBEINFO *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void Remove(Tuple *, int = 0);
    static Tuple *FindPrev(Tuple *, unsigned char);
    static Tuple *FindNext(Tuple *, unsigned char);
    static Tuple *FindPrevInstr(Tuple *);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindPrevInstrBB(Tuple *);
    static Tuple *FindNextInstrBB(Tuple *);
    static Tuple *FindNextLabelOrInstr(Tuple *);
    static Tuple *FindNextLabelOrInstrBB(Tuple *);
    static Tuple *FindNextOpcodeBB(Tuple *, unsigned long);
    static tagBLOCK *FindBlock(Tuple *);
    static int HasBranchLabel(Tuple *);
    static tagSYMBOL *GetCallFeSym(Tuple *);
};

enum { ARC_SEEN = 1, ARC_IGNORED = 0x40 };                            // tagARC::flags
struct tagARC {
    tagARC *nextSucc;
    tagARC *nextPred;                                   // 0x4
    tagBLOCK *from;                                     // 0x8
    tagBLOCK *to;                                       // 0xc
    int flags;                                          // 0x10
    int field_14;
    __int64 count;                                      // 0x18
    unsigned char counted;                              // 0x20
};

struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;                                     // 0x4
    tagARC *preds;                                      // 0x8
    tagARC *succs;                                      // 0xc
    int field_10[2];
    unsigned char flags;                                // 0x18
    char field_19[3];
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    char field_24[0x78];
    struct tagDOMINFO *dominators;                      // 0x9c
    char field_a0[0xc];
    int loop;                                           // 0xac
    int field_b0[2];
    int number;                                         // 0xb8
    unsigned char counted;                              // 0xbc
    char field_bd[0x13];
    __int64 count;                                      // 0xd0
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;                                     // 0x4
};

struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;                                // 0x8
    char field_c[0x3c];
    int firstLine;                                      // 0x48
    char field_4c[0x98];
    int flags;                                          // 0xe4
};

// The blocks between two pragmas, whose counts are scaled together.
struct ScaleRegion {
    ScaleRegion *next;
    tagBLOCK *first;                                    // 0x4
    tagBLOCK *last;                                     // 0x8
};

struct ScopeExit {
    ScopeExit *next;
    Tuple *tuple;                                       // 0x4
};
struct Scope {
    Scope *next;
    int kind;                                           // 0x4
    char field_8[0x4c];
    ScopeExit *exits;                                   // 0x54
    Tuple *handler;                                     // 0x58
};

struct Options {
    char field_0[0x394];
    int flags;                                          // 0x394
};

// The compiler's state of one thread; the offsets are those in the thread's block.
struct ThreadState {
    char field_8[0x848];
    struct Options *options;                            // 0x850
    char field_854[0xd3a0];
    struct Scope *scopes;                               // 0xdbf4
    char field_dbf8[0x58];
    unsigned blockCount;                                // 0xdc50
    int field_dc54;                                     // 0xdc54
    char field_dc58[0x58];
    int field_dcb0;                                     // 0xdcb0: the line that the function's counts were read at
    char field_dcb4[8];
    int line;                                           // 0xdcbc
    char field_dcc0[0xc];
    struct tagFUNC *flow;                               // 0xdccc: the function whose graph is worked on
    char field_dcd0[0x54];
    tagSYMBOL *function;                                // 0xdd24
    char field_dd28[8];
    int field_dd30;                                     // 0xdd30
    char field_dd34[0x2a08];
    int pass;                                           // 0x1073c
    int field_10740;
    int field_10744;                                    // 0x10744
    char field_10748[0x14];
    int keepRegions;                                    // 0x1075c
    int probabilities;                                  // 0x10760: counts are probabilities now
    int approximate;                                    // 0x10764: some counts do not add up, and may
    int field_10768;
    int ignoredWithCount;                               // 0x1076c
    int field_10770;
    int inconsistent;                                   // 0x10774: the counts do not add up
    char field_10778[8];
    ProbeCounters entry;                                // 0x10780
    ProbeCounters *current;                             // 0x107c0
    int field_107c4;
    int entryNeverRan;                                  // 0x107c8
    char field_107cc[0x28];
    int field_107f4;                                    // 0x107f4
    char field_107f8[0x18];
    int field_10810;                                    // 0x10810
    char field_10814[0xc];
    __int64 thresholds[7];                              // 0x10820: counts that split the blocks into equal parts
    int thresholdCount;                                 // 0x10858
    int field_1085c;
    __int64 maximum;                                    // 0x10860: the highest count of a block
    // By block number: what the calls in the block say.
    int *blockEntered;                                  // 0x10868
    int *blockHasCalls;                                 // 0x1086c
    int *regionEnds;                                    // 0x10870: by block number
    __int64 *blockLeft;                                 // 0x10874
    __int64 *blockLost;                                 // 0x10878: calls that did not come back
    int secondPass;                                     // 0x1087c
    ScaleRegion *regions;                               // 0x10880
    int simulatedFlow;                                  // 0x10884
    char field_10888[0x2c];
    int splitAtProbes;                                  // 0x108b4
};
struct ThreadBlock {
    int field_0[2];
    ThreadState state;                                  // 0x8
};
extern __declspec(thread) ThreadBlock tls_0;
static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
tagBLOCK *FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
tagARC *FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
int FgIsTakenArc(tagARC *, tagBLOCK *);
int PogoCollectStatistics();
char *getmem(unsigned, unsigned);

static __forceinline tagARC *FindArc(tagBLOCK *from, tagBLOCK *to)
{
    return (tagARC *)GrFindEdge((tagGRAPHNODE *)from, (tagGRAPHNODE *)to);
}
static __forceinline void DeleteArc(tagFUNC *func, tagARC *arc)
{
    GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)arc);
}
static __forceinline bool IsProbe(Tuple *t, int kind)
{
    return t->kind == KIND_PRAGMA && t->opcode == OP_PROBE && t->probe->kind == kind;
}
CHECKED_READ(condition)
CHECKED_READ(opcode)
static __forceinline bool IsConditionalOpcode(Tuple *t)
{
    return Read_opcode(t) == OP_JUMP_IF ||
        (t->opcode > 0x5bb && t->opcode < 0x71d && t->opcode != 0x627 && t->opcode != 0x63f && t->opcode != 0x6ae &&
         t->opcode != 0x6af);
}
// A branch that may go two ways: it tests something, or its opcode is a conditional jump.
static __forceinline bool MayFallThrough(Tuple *t) { return Read_condition(t) || IsConditionalOpcode(t); }
static __forceinline bool IsConditional(Tuple *t) { return t->kind == KIND_BRANCH && MayFallThrough(t); }
static __forceinline bool IsJump(Tuple *t) { return t->kind == KIND_BRANCH && !MayFallThrough(t); }
