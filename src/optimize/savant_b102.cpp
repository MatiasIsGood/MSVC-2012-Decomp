// Functions of optimize.obj, bp.obj and ptinl.obj: whether an expression is known to be
// non-negative, the comparison heuristic template, and the replacement of exit gotos.
#include "tuple.h"

// The symbol fields these functions read (offsets from 17.00.61030).
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;              // 0x18: the single tuple that defines it, when it has one
};

// The low 12 bits of a TupleType word: the size in bytes.
struct SizeWord {
    unsigned short size : 12;
};

struct tagARC;
struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    tagARC *incoming;               // 0x08
    tagARC *outgoing;               // 0x0c
    char field_10[8];               // 0x10
    unsigned flags;                 // 0x18
    Tuple *first;                   // 0x1c
    union {
        Tuple *last;                // 0x20: the block's last tuple (bp.obj)
        Tuple *end;                 // 0x20: the block's last tuple (ptinl.obj)
    };
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;            // 0x08
};

// The bottom-up information hangs off a symbol's call graph node at 0x50; the method is
// ?get_ipIsNoReturn@BottomUpInformation@@QAE_NXZ.
struct BottomUpInformation {
    bool get_ipIsNoReturn();
};
struct CallGraphNodeData {
    unsigned char pad[0x50];
    BottomUpInformation bui;
};

// A symbol table entry, packed as the compiler lays it out (as in src/ptinl/processcallsite.cpp).
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned char field_20;         // 0x20
    char field_21[0x13];            // 0x21..0x33
    unsigned char field_34;         // 0x34
    char field_35[6];               // 0x35..0x3a
    unsigned field_3b;              // 0x3b
    char field_3f[0x19];            // 0x3f..0x57
    CallGraphNodeData *node;        // 0x58
};
#pragma pack(pop)

// The opcode description table (?Opcode_dope@@3QB_JB), 8 bytes per opcode.
extern const __int64 Opcode_dope[];

// The sign-fill mask of a value of the given tuple's size, as a 32-bit long.
__int64 __fastcall OptAdjustLongVal(Tuple *expr, long);
int __fastcall InlIsNormalCall(Tuple *t);
tagSYMBOL *__fastcall GetCandidateEntry(Tuple *t);
tagSYMBOL *__fastcall newlabel();
int __fastcall PtInlTupCallAssignedInNextTuple(Tuple *call);

// 1 when the expression is known to be non-negative.