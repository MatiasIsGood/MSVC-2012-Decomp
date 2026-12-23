// SSA constant propagation on the fly, and the collection of call constants for
// it (wpatd.obj).
#include "tuple.h"
#include "real_constant.h"

// A use of an SSA value: the operand slot it sits in and the instruction that reads it.
struct tagSSAUSE {
    Tuple **slot;                   // +0x00
    Tuple *instr;                   // +0x04
};

// The uses of one SSA value, in a table indexed by the value's number.
struct tagSSAUSELIST {
    unsigned count;                 // +0x00
    unsigned field_4;               // +0x04
    tagSSAUSE *uses;                // +0x08
};

// The constant propagated for an SSA value: its kind, then the value (an
// integer, or for the other kinds a real constant).
struct tagWPACONSTINFO {
    unsigned char kind;             // +0x00
    char field_1[7];
    union {
        __int64 value;              // +0x08
        s_realt *real;
    };
};

// The symbol of one call operand that carries a propagatable constant.
struct tagCONSTGLOBINFO {
    tagSYMBOL *symbol;              // +0x00
    void *field_4;                  // +0x04
    tagWPACONSTINFO info;           // +0x08
};

struct tagCALLGRAPHNODE {
    char field_0[0x2c];
    tagCONSTGLOBINFO *entries;      // +0x2c: one per constant call operand, 0-terminated
};

struct tagSYMBOL {
    char field_0[0x58];
    tagCALLGRAPHNODE *node;         // +0x58
};

struct tagSYM {
    int field_0;                    // +0x00
    tagSYMBOL *symbol;              // +0x04
    int field_8;                    // +0x08
    tagSYM *base;                   // +0x0c
    int field_10;                   // +0x10
    int field_14;                   // +0x14
    Tuple *definition;              // +0x18
};

struct tagREGION {
    int field_0;                    // +0x00
    int field_4;                    // +0x04
};

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

extern tagWPACONSTINFO *g_103f985c;
// volatile: the original reads the thread's use table again at every use; without it the build keeps it in a register.
extern __declspec(thread) tagSSAUSELIST *volatile tls_114cc;
extern __declspec(thread) int tls_114e4;

char *__fastcall getmem(unsigned pool, unsigned size);
int __fastcall WpaSSAConstPropOptOnFlyIsUseless(Tuple *instr, Tuple *operand);
int __fastcall WpaSSAConstPropConstArgs(Tuple *instr);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);
Tuple *__fastcall OptExpr(Tuple *t);
int __fastcall WpaEntryMightBeTrackable(tagSYMBOL *symbol);
tagCONSTGLOBINFO *__fastcall WpaEntryConstGlobInfo(tagSYMBOL *symbol);
int __fastcall WpaFindSSAGlobArgInCall(Tuple *call, tagSYMBOL *symbol, unsigned *number);
int __fastcall WpaLeafIsSSAGlobArg(Tuple *leaf, unsigned *number);
int __fastcall WpaSSAIsConstValidForGlobProp(unsigned number);
int __fastcall WpaEqualConstInfo(tagWPACONSTINFO *a, tagWPACONSTINFO *b);

// @ 0x1007ae20 open 86% regalloc: the TLS base and the loop index swap registers and the base gets a frame slot; frame: the original frame is 4 bytes larger (padding); layout: the block order
void __fastcall WpaSSAConstPropOptOnFly(unsigned number)
{
    unsigned i = 0;
    while (i < tls_114cc[number].count) {
        tagSSAUSE use = tls_114cc[number].uses[i];
        if (!WpaSSAConstPropOptOnFlyIsUseless(use.instr, *use.slot)) {
            int changed = 0;
            SsaRemoveAllUses(use.instr);
            tagWPACONSTINFO *info = &g_103f985c[number];
            Tuple *constant;
            if (info->kind == 1)
                constant = Tuple::MakeIntConst((*use.slot)->type, info->value);
            else
                constant = Tuple::MakeFloatConst((*use.slot)->type, info->real);
            Tuple::ReplaceSrc(use.instr, *use.slot, constant);
            Tuple *t = use.instr;
            if (WpaSSAConstPropConstArgs(t)) {
                Tuple *dst = t->dst;
                if (((1 << dst->kind) & 6) && dst->sym->definition) {
                    dst->sym->definition = 0;
                    changed = 1;
                }
                Tuple *tmp = Tuple::MakeTmpReg(dst->type);
                Tuple::AppendDst(t, tmp);
                if (tmp->sym->base->field_10)
                    SymSetSyDef(tmp->sym, t);
                else
                    tmp->sym->definition = t;
                Tuple *saved = t->dst;
                Tuple::UnlinkDst(t, saved);
                tls_114e4 = 0;
                t = OptExpr(t);
                for (Tuple *s = t->src; s; s = s->next)
                    s->ud_link = 0;
                Tuple::AppendDst(t, saved);
                Tuple::RemoveDst(t, t->dst);
                saved->ud_link = t;
                if (changed)
                    t->dst->sym->definition = t;
                tls_114e4 = 1;
            }
            SsaAddAllUses(t);
        }
        if (tls_114cc[number].uses[i].slot == use.slot)
            i++;
    }
}

// @ 0x101078a0 open 93% regalloc: the original still passes the symbol to WpaEntryConstGlobInfo in ecx after the previous call, which the whole-program link knew is preserved; the build reloads it from a callee-saved register; layout: the block order
void __fastcall WpaCollectCallConstGlobInfo(Tuple *call, tagSYMBOL *symbol)
{
    if (!symbol || !Ltcg.value)
        return;
    if (!WpaEntryMightBeTrackable(symbol))
        return;
    tagCALLGRAPHNODE *node = symbol->node;
    int flag = 0;
    if (call->region && call->region->field_4 == 6)
        flag = 1;
    unsigned number;
    tagCONSTGLOBINFO *info = WpaEntryConstGlobInfo(symbol);
    if (info) {
        for (unsigned char i = 0; info[i].symbol; i++) {
            if (WpaFindSSAGlobArgInCall(call, info[i].symbol, &number)) {
                if (flag || info[i].info.kind == 0 ||
                    WpaEqualConstInfo(&g_103f985c[number], &info[i].info))
                    continue;
            }
            info[i].info.kind = 0;
        }
        return;
    }
    unsigned char count = 0;
    if (!flag) {
        for (Tuple *leaf = call->src->next; leaf; leaf = leaf->next)
            if (WpaLeafIsSSAGlobArg(leaf, &number) && WpaSSAIsConstValidForGlobProp(number))
                count++;
    }
    tagCONSTGLOBINFO *result =
        (tagCONSTGLOBINFO *)getmem(0x12, (count + 1) * sizeof(tagCONSTGLOBINFO));
    node->entries = result;
    if (count == 0)
        return;
    Tuple *leaf = call->src->next;
    for (unsigned char j = 0; leaf && j < count; leaf = leaf->next) {
        if (WpaLeafIsSSAGlobArg(leaf, &number) && WpaSSAIsConstValidForGlobProp(number)) {
            result[j].symbol = leaf->sym->symbol;
            result[j].info = g_103f985c[number];
            j++;
        }
    }
}

// ---------------------------------------------------------------- fgweight

struct tagARC;
struct tagBLOCK;
struct tagLOOP;

// A block of the weighted flow graph.
struct tagBLOCK {
    tagBLOCK *next;                 // +0x00
    tagBLOCK *prev;                 // +0x04
    tagARC *incoming;               // +0x08
    tagARC *outgoing;               // +0x0c
    char field_10[0x3c];
    unsigned char field_4c;         // +0x4c
    char field_4d[0x5f];
    tagLOOP *loop;                  // +0xac
    char field_b0[8];
    int number;                     // +0xb8
};

// A loop of the flow graph; its parent is one around it.
struct tagLOOP {
    char field_0[8];
    tagLOOP *parent;                // +0x08
    char field_c[0x40];
    unsigned char field_4c;         // +0x4c
};

// An arc of the flow graph.
struct tagARC {
    tagARC *nextOut;                // +0x00
    tagARC *nextIn;                 // +0x04
    tagBLOCK *source;               // +0x08
    tagBLOCK *destination;          // +0x0c
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // +0x00
    tagBLOCK *last;                 // +0x04
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;            // +0x08
};

extern __declspec(thread) char *tls_dc70;   // per-block marks

int __fastcall LgIsParentLoop(tagLOOP *loop, tagLOOP *parent);
void __fastcall GrInitUnvisited(tagFLOWGRAPH *graph);
void __fastcall WGIdentifyLoopExits(tagARC *arc, tagLOOP *loop, tagLOOP *parent);
void __fastcall WGIdentifyZeroTripTest(tagARC *arc, tagLOOP *loop);
