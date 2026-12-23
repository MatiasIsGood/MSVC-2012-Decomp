// Estimate, for each call site of a partial-inline candidate, the benefit of inlining its hot
// part and accumulate it in the callee's bottom-up information.
// build: ltcg

struct Tuple;
struct tagSYMBOL;
struct tagFUNC;
struct tagBLOCK;
struct tagBV;

struct Tuple {
    int field_0;
    Tuple *next;              // 0x04
    int opcode;               // 0x08
    unsigned char kind;       // 0x0c
    unsigned char iflags;     // 0x0d
    char field_0e[0x16];
    tagSYMBOL *sym;           // 0x24
    char field_28[8];
    Tuple *src;               // 0x30
};

struct tagBLOCK {
    tagBLOCK *next;           // 0x00
    char field_04[0x18];
    Tuple *first;             // 0x1c
    Tuple *end;               // 0x20
    char field_24[0xac];
    __int64 count;            // 0xd0
};

struct tagFLOWGRAPH {
    tagBLOCK *first;          // 0x00
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;      // 0x08
};

struct tagBV {
    char field_0[8];
};

#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    void *node;
    unsigned __int64 remaining;
};
#pragma pack(pop)

// Bottom-up information of a call-graph node.
struct tagBUILDU {
    tagBV *params;            // 0x00
    int *weights;             // 0x04
    int cost;                 // 0x08
    char field_0c[4];
    __int64 count;            // 0x10
    __int64 benefit;          // 0x18
};

#pragma pack(push, 1)
struct tagCGNODE {
    char field_0[0x9a];
    tagBUILDU *bu;            // 0x9a
    char field_9e[0x51];
    unsigned char field_ef;   // 0xef
};

struct tagINLSAVINGS {
    int b0;                   // 0x00
    int ncmp;                 // 0x04
    char field_08[4];
    int argCost;              // 0x0c
    int b3;                   // 0x10
    int nCodeAddr;            // 0x14
    int nDataAddr;            // 0x18
    int nConst;               // 0x1c
    int nPure;                // 0x20
};

struct tagSYMBOL {
    char field_0[0x18];
    Tuple *def;               // 0x18
    char field_1c[0x1f];
    unsigned attributes;      // 0x3b
    char field_3f[0x19];
    tagCGNODE *cg;            // 0x58
    char field_5c[0x32];
    int field_8e;             // 0x8e
};
#pragma pack(pop)

extern __declspec(thread) int tls_1073c;   // profile state (PogoFlag)
extern __declspec(thread) int tls_eb60;    // InlWeightLoop
extern __declspec(thread) int tls_eaf0;    // InlWeightCall
extern __declspec(thread) int tls_eaec;    // InlWeightCompare
extern __declspec(thread) int tls_eb48;    // InlWeightAddr
extern __declspec(thread) int tls_eb44;    // InlWeightConst
extern __declspec(thread) int tls_eb4c;    // InlWeightLocalAddr
extern __declspec(thread) int tls_eb34;    // PtInlParamCost
extern __declspec(thread) int tls_eb38;    // InlWeightArgConst

void __fastcall BpComputeFlowgraphProbabilities(tagFUNC *func);
void __fastcall BpComputeFrequencies(tagFUNC *func);
tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
bool __fastcall SSGetEEAlwaysPartialInline(tagSYMBOL *sym);
tagINLSAVINGS *__fastcall InlBenefit(tagCGNODE *node, Tuple *call, tagFUNC *func, int pogo);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
int __fastcall WpaWpaParamIsConst(unsigned param, tagSYMBOL *sym, unsigned char *index);
extern "C" __int64 allmul(__int64, __int64);
extern "C" __int64 alldiv(__int64, __int64);

// @ 0x100825e0 open 86% other: the 2005 source's `jump done` skips the second parameter check; without jump c2 merges the two checks, so the second shift sequence is lost. Registers also differ (no whole-program knowledge of the callees), and the InlBenefit third argument is f reloaded from the frame instead of the entry kept in ecx.
void __fastcall PtInlComputeBenefit(tagFUNC *f)
{
    tagBLOCK *g;

    if (!tls_1073c) {
        BpComputeFlowgraphProbabilities(f);
        BpComputeFrequencies(f);
    }
    for (g = f->graph->first; g != 0; g = g->next) {
        Tuple *t;
        for (t = g->first->next; t != g->end; t = t->next) {
            tagSYMBOL *callee;
            tagCGNODE *cg;

            if ((t->iflags & 1) == 0 || t->kind != 14)
                continue;
            callee = GetCallFeSym(t);
            if (callee == 0)
                continue;
            if (((callee->attributes >> 15) & 1) == 0)
                continue;
            if (!SSGetEEAlwaysPartialInline(callee))
                continue;
            cg = callee->cg;
            {
                tagINLSAVINGS *sav = InlBenefit(cg, t, f, 0);
                int nAddr = sav->nCodeAddr;
                int nLocal = sav->nDataAddr;
                int nConst = sav->nConst;
                int benefit = sav->b0;
                int work = sav->argCost;
                unsigned cost = (unsigned)cg->bu->cost;
                Tuple *arg = t->src->next;
                int idx = 0;
                tagSBVNEXTPOS it;
                unsigned k;
                unsigned char constParam;
                int mult;
                __int64 total, diff;

                for (k = SbvNextEx(cg->bu->params, &it); k != (unsigned)-1; k = SbvNextEx(0, &it)) {
                    if (WpaWpaParamIsConst(k + 1, callee, &constParam) == 0) {
                        Tuple *def;
                        while (idx != (int)k) {
                            arg = arg->next;
                            idx++;
                            if (arg == 0)
                                break;
                            if (((1 << arg->kind) & 6) == 0 || arg->sym->def == 0
                                || (arg->sym->def->opcode != 0x50d && arg->sym->def->opcode != 0x524))
                                break;
                        }
                        if (arg == 0 || ((1 << arg->kind) & 6) == 0 || (def = arg->sym->def) == 0
                            || (def->opcode != 0x50d && def->opcode != 0x524))
                            break;
                        switch (def->src->kind) {
                        case 3: // data address
                            nLocal--;
                            benefit += cg->bu->weights[k];
                            work += tls_eb34 - tls_eb38;
                            break;
                        case 4: // code address
                            nAddr--;
                            benefit += cg->bu->weights[k];
                            work += tls_eb34 - tls_eb38;
                            break;
                        case 7: // integer constant
                        case 8: // set constant
                            nConst--;
                            benefit += cg->bu->weights[k];
                            work += tls_eb34 - tls_eb38;
                            break;
                        }
                    } else {
                        cost -= tls_eb34;
                    }
                }
                mult = cg->field_ef;
                if (mult == 0)
                    mult = 1;
                benefit = tls_eb4c * nAddr + tls_eb48 * nLocal + benefit + sav->nPure * mult * tls_eb60
                          + sav->b3 * tls_eaf0 + sav->ncmp * tls_eaec + tls_eb44 * nConst + work;
                total = (__int64)benefit + (((__int64)50000000 - cg->bu->count) * 20) / 100000000;
                diff = total - (__int64)(int)cost;
                if (diff > 0 && callee->field_8e > 0x28)
                    diff = diff / (callee->field_8e - 0x28);
                cg->bu->benefit += g->count * diff;
            }
        }
    }
}
