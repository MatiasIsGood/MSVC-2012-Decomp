// build: ltcg
// What inlining one call would save, for the inliner's cost model (InlCallGraphDecision) and for the
// profile's call graph: the call and its argument set-up, constant arguments that decide compares in the
// callee, code and data addresses passed, a result compared with a constant, and pure callees already inlined.
#include "accessors.h"

CHECKED_READ(sym)
CHECKED_READ(stores)

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag, Ltcg;

struct tagSYMBOL;
struct tagPARAMCMP;
typedef tagPARAMCMP CMPARR[];
class Tuple;

struct tagCONSTPARAMINFO {
    unsigned char param;            // 1-based number of a parameter that whole-program analysis found constant
    char field_1[23];
};

struct tagCALLGRAPHNODE;
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    char pad_4[8];
    tagCALLGRAPHNODE *target;       // +0xc
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *sym;                 // +4
    tagSYMBOL *alias;               // +8
    tagCALLGRAPHEDGE *callees;      // +0xc
    char pad_10[0x10];
    CMPARR *cmps;                   // +0x20  the callee's compares of a parameter with a constant
    char pad_24[4];
    tagCONSTPARAMINFO *constants;   // +0x28
    char pad_2c[0xe9 - 0x2c];
    unsigned short topCmps;         // +0xe9  compares at the top level of cmps
    unsigned short numCmps;         // +0xeb  all of them
    unsigned short stores;          // +0xed  constant stores through the first parameter
    char pad_ef[0xfc - 0xef];
    unsigned char flags;            // +0xfc  0x80: the result is worth comparing
};

struct tagSYMBOL {
    char pad_0[0x20];
    unsigned flags;                 // +0x20
    char pad_24[0x10];
    unsigned char kind;             // +0x34
    char pad_35[6];
    unsigned attributes;            // +0x3b
    char pad_3f[0x19];
    tagCALLGRAPHNODE *entry;        // +0x58
    char pad_5c[0x31];
    unsigned char flags_8d;         // +0x8d  1: pure; 8 (a function): a dynamic initializer
};
#pragma pack(pop)

struct tagFUNC { tagSYMBOL *symbol; };

struct tagSYM {
    char pad_0[8];
    unsigned char kind;             // +8; 5: a parameter
    char pad_9[0xf];
    Tuple *def;                     // +0x18  the single definition
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // +4
    int opcode;                     // +8
    unsigned char kind;             // +0xc
    char pad_d[0x17];
    tagSYM *sym;                    // +0x24
    char pad_28[8];
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34

    static Tuple *__fastcall FindUse(Tuple *t, Tuple **leaf);
    static tagSYMBOL *__fastcall GetFeSym(Tuple *t);
    static int __fastcall QueryCallSsrSideEffect(tagSYMBOL *s);
};

// Leaf kinds: 1 and 2 carry a symbol, 3 is a data address, 4 a code address, 7 and 8 constants. The original keeps
// each masked bit as a value (an and, not a test; as in ncolor/combine.cpp), so the tests return it.
static inline int HasSym(Tuple *t) { int bit = (1 << t->kind) & 6; return bit; }
static inline int IsConst(Tuple *t) { int bit = (1 << t->kind) & 0x180; return bit; }
static inline int IsAddr(Tuple *t) { int bit = (1 << t->kind) & 0x18; return bit; }

struct tagINLSAVINGS {
    unsigned long foldBytes;        // 0x00  callee code a constant argument or result compare folds away
    unsigned long numCmps;          // 0x04  compares a constant argument decides
    int callsInlinedPure;           // 0x08  the callee calls a pure function already inlined here
    unsigned long callBytes;        // 0x0c  the call and its argument set-up
    unsigned long loopCmps;         // 0x10  of those compares, the ones in loops
    unsigned long codeAddrArgs;     // 0x14
    unsigned long dataAddrArgs;     // 0x18
    unsigned long constArgs;        // 0x1c
    unsigned long pureCodeAddrArgs; // 0x20  code addresses of functions without side effects
    tagPARAMCMP *cmps[1];           // 0x24  the decided compares, numCmps of them
};

struct PureFunctionNode {
    PureFunctionNode *next;
    tagSYMBOL *sym;
};

// The thread's state from offset 8 on, reached through its address (docs/codegen.md, "Thread-local state").
struct ThreadState {
    char pad_0[0xeb2c];
    int argBytes;                   // 0xeb34 of the thread's block: the current inline constants' +0x50
    int stackAddrArgBytes;          // 0xeb38: +0x54
};
extern __declspec(thread) ThreadState tls_8;
static inline ThreadState *State()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state;
}
extern __declspec(thread) tagFUNC *tls_dccc;            // the function being compiled
extern __declspec(thread) int tls_eb5c;                 // the current inline constants' +0x78
extern __declspec(thread) PureFunctionNode *tls_eba4;   // pure functions inlined into it so far

char *__fastcall getmem(unsigned pool, unsigned size);
int __fastcall InlExtractFuncSize(tagCALLGRAPHNODE *node);
// The whole-program-analysis queries (src/wpautl). The two that the original inlines into the argument loop
// have their bodies here. WpaEntryMightBeTrackable stays a declaration: with its body in this link, c2 keeps
// arg->sym->def in a stack slot across the call, where the original loads it again afterwards. (The original
// does keep the symbol in its register across that call, which only the body would give.)
int __fastcall WpaEntryMightBeTrackable(tagSYMBOL *sym);

int __fastcall WpaEntryIsTrackable(tagSYMBOL *sym)
{
    return Ltcg.value ? WpaEntryMightBeTrackable(sym) : 0;
}

int __fastcall WpaWpaParamIsConst(unsigned param, tagSYMBOL *sym, unsigned char *index)
{
    if (PogoMasterFlag.value == 1 || !WpaEntryIsTrackable(sym) || param == 0xff)
        return 0;
    unsigned char i = 0;
    tagCONSTPARAMINFO *table = sym->entry ? sym->entry->constants : 0;
    if (table) {
        while (table[i].param != param && table[i].param)
            ++i;
        if (table[i].param == param) {
            *index = i;
            return 1;
        }
    }
    return 0;
}
void __fastcall InlBenefitForScope(CMPARR *cmps, unsigned long n, Tuple *consts[], tagINLSAVINGS *sav,
                                   unsigned long size);

// @ 0x10109c00 open 78% layout: the profile put the pogo loop (not rotated) and the result-compare part in the cold piece and inlined WpaWpaParamIsConst at the other site (inline forces); here the loop stays hot and rotated, so sav is spilled (frame 0x42c with the forces); the original's nargs % 2 is a signed division by a 2 kept in a stack slot, which no /O or speed setting gives
tagINLSAVINGS *__fastcall InlBenefit(tagCALLGRAPHNODE *node, Tuple *call, tagFUNC *func, int pogo)
{
    Tuple *consts[256];
    unsigned char index;
    int haveConst = 0;
    int nargs = 0;
    int param = 0;
    unsigned long size = InlExtractFuncSize(node);
    tagSYMBOL *sym = Read_sym(node);
    tagINLSAVINGS *sav = (tagINLSAVINGS *)getmem(8, node->numCmps * 4 + 0x24);
    sav->callBytes = 1;
    sav->foldBytes = 0;
    sav->numCmps = 0;
    sav->loopCmps = 0;
    sav->codeAddrArgs = 0;
    sav->dataAddrArgs = 0;
    sav->constArgs = 0;
    sav->callsInlinedPure = 0;
    for (Tuple *arg = call->src->next; arg; arg = arg->next) {
        if (!HasSym(arg) || !Read_sym(arg)->def)
            continue;
        if (Read_sym(arg)->def->opcode != 0x50d && Read_sym(arg)->def->opcode != 0x524)
            continue;
        if (param >= 0xfe)
            continue;
        if (pogo) {
            while (WpaWpaParamIsConst(param + 1, sym, &index))
                param++;
        } else if (WpaWpaParamIsConst(param + 1, sym, &index)) {
            consts[param + 1] = 0;
            param++;
            continue;
        }
        Tuple *value = Read_sym(arg)->def->src;
        if (value->kind == 4) {
            sav->codeAddrArgs++;
            if (!Tuple::QueryCallSsrSideEffect(Tuple::GetFeSym(value)))
                sav->pureCodeAddrArgs++;
        } else if (IsConst(value)) {
            sav->constArgs++;
        } else if (IsAddr(value)) {
            sav->dataAddrArgs++;
            // A frame symbol's address counts twice. The test spells "not a parameter (kind 5)" twice: once in
            // the kind list and once after it, which the original tests again for kinds 4, 3 and 6.
            tagSYM *s = Read_sym(value);
            if (s && (s->kind == 4 || s->kind != 5 && (s->kind == 8 || s->kind == 3 || s->kind == 6)) && s->kind != 5)
                sav->dataAddrArgs++;
        }
        if (nargs > 4) {
            if (IsConst(value) || IsAddr(value))
                sav->callBytes += State()->stackAddrArgBytes;
            else
                sav->callBytes += State()->argBytes;
        } else if (nargs % 2) {
            sav->callBytes += State()->argBytes;
        }
        if (value->kind == 7) {
            consts[param + 1] = value;
            haveConst = 1;
        } else {
            consts[param + 1] = 0;
        }
        nargs++;
        param++;
    }
    if (tls_dccc->symbol->flags_8d & 8)
        sav->callBytes += Read_stores(node) ? (unsigned short)(Read_stores(node) * size / 0xfffe) : 0;
    if (haveConst)
        InlBenefitForScope(node->cmps, node->topCmps, consts, sav, size);
    if (node->flags & 0x80) {
        Tuple *dst = call->dst;
        if (dst && HasSym(dst) && Read_sym(dst)->def) {
            Tuple *leaf;
            Tuple *use = Tuple::FindUse(call, &leaf);
            if (use->opcode == 0x53d) {
                Tuple *other = use->src;
                if (other == leaf)
                    other = other->next;
                if (IsConst(other))
                    sav->foldBytes += tls_eb5c;
            }
        }
    }
    for (tagCALLGRAPHEDGE *e = node->callees; e; e = e->next) {
        tagSYMBOL *s = e->target->sym;
        if (!Tuple::QueryCallSsrSideEffect(s) && (s->flags_8d & 1)) {
            for (PureFunctionNode *p = tls_eba4; p; p = p->next) {
                if (Read_sym(p) == s) {
                    sav->callsInlinedPure = 1;
                    return sav;
                }
            }
        }
    }
    return sav;
}
