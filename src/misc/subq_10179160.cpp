// Warns when a function mixes AVX (VEX) and SSE instructions.
#include "tuple.h"

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};
struct tagGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;
};
struct tagMOD {
    char field_0[0x364];
    unsigned char vex;
};
struct TLSSTATE {
    char field_0[0x848];
    tagMOD *module;
};
extern __declspec(thread) TLSSTATE tls_8;
extern const unsigned __int64 Opcode_dope[];
extern const int Vex_Opcodes[];
extern TupleType g_103e8184, g_103e8188, g_103e818c;
void __fastcall MscEmitWarning(tagFUNC *f, Tuple *t, unsigned long level);

// @ 0x10179160 open
int __fastcall MscWrnAvxSseMixing(tagFUNC *func)
{
    int sse = 0;
    int vex = 0;
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        unsigned op = t->opcode;
        if (!op || op >= 0x4f5)
            continue;
        if (Opcode_dope[op] & 0x4000000) {
            if (op == 0x3ea || op == 0x3eb)
                return 0;
            Tuple *p = t->dst;
            int useSrc = 0;
            for (;;) {
                if (!p) {
                    if (useSrc)
                        break;
                    useSrc = 1;
                    p = t->src;
                }
                if (!p)
                    break;
                if (TupleType::EquivType(p->type, g_103e8184)
                    || TupleType::EquivType(p->type, g_103e8188)
                    || TupleType::EquivType(p->type, g_103e818c)) {
                    sse = 1;
                    break;
                }
                p = p->next;
            }
        }
        if (op != (unsigned)Vex_Opcodes[op])
            return 1;
        vex |= (unsigned)(Opcode_dope[op] & 0x4000000);
        if (sse) {
            if (!vex)
                continue;
            MscEmitWarning(func, t, tls_8.module->vex ? 0x2ef : 0x2f0);
            return 1;
        }
    }
    return sse;
}
