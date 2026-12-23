// ShouldInlineInlinee (inline.obj): the per-callee decision whether an inlinee may be inlined.
#include "tuple.h"

struct tagSYM;
struct tagCANDIDATES;

struct tagFUNC {
    tagSYM *symbol;              // 0x00
    void *retSym;                   // 0x04
    void *graph;                    // 0x08
    char pad_c[0x20 - 0xc];
    unsigned pragstat;              // 0x20
    char pad_24[0xe4 - 0x24];
    unsigned flags;                 // 0xe4
};

struct tagSYM {
    int field_0;
    int field_4;
    char field_8[0x18 - 8];
    Tuple *definition;             // 0x18
    char pad_1c[0x20 - 0x1c];
    unsigned field_20;              // 0x20
    char pad_24[0x28 - 0x24];
    unsigned field_28;              // 0x28
    char pad_2c[0x58 - 0x2c];
    tagSYM *field_58;               // 0x58
    unsigned field_5c;              // 0x5c
};

// The compiler's thread-local state (see src/inline/shouldinline_t180.cpp).
struct TlsInline {
    char pad_0[0x848];
    void *field_848;                // 0x848
    char pad_84c[0x858 - 0x84c];
    void *buckets;                  // 0x858
    char pad_85c[0xdcf4 - 0x85c];
    int flag;                       // 0xdcf4
    char pad_dcf8[0xdd24 - 0xdcf8];
    void *entry;                    // 0xdd24
    char pad_dd28[0xead8 - 0xdd28];
    int nodesFromInlining;          // 0xead8
    int funcSize;                   // 0xeadc
    char pad_eae0[0x1073c - 0xeae0];
    int state;                      // 0x1073c
};
extern __declspec(thread) TlsInline tls_dcf4;

extern int NoCodeGenPass;
extern int PogoMasterFlag;
extern const char *g_100281f4;
extern const char *g_10028204;
extern const char *g_10028214;

int __fastcall InDPStubProcessing();
tagSYM *__fastcall GetCandidateEntry(Tuple *t);
bool __fastcall SSGetEEAlwaysPartialInline(tagSYM *sym);
int __fastcall InlAllocaRelatedChecks(tagSYM *s, tagSYM *e, int a, int b, int d);
int __fastcall InlArgumentsTypeMatch(Tuple *t1, Tuple *t2);
bool __fastcall IsReadDeterministic(tagSYM *sym);
int __fastcall InlineeIsTooBig(Tuple *call, tagFUNC *inlinee, void *entryTup);
int __fastcall PogoShouldAbortInline(tagFUNC *func);
void __fastcall PogoInlineWarn(tagFUNC *f, Tuple *call, const char *msg);
int __fastcall FPMPrecisionsMatch(tagFUNC *a, tagFUNC *b);

// @ 0x10094bc0 open 66% regalloc: whole decision chain reconstructed from the 2012 call sites and the 2005 ShouldInlineInlinee; the original is a profiled LTCG build (values kept in ecx across calls, rare blocks cold) so registers and block order differ
int __fastcall ShouldInlineInlinee(tagFUNC *inlinee, tagFUNC *f, Tuple *entryTup, Tuple *call,
                                   long *budget, int p6, int flags)
{
    int pogo;
    tagSYM *entry;
    Tuple *formal;
    Tuple *actual;
    int gopt;

    if (InDPStubProcessing())
        return 0;
    entry = GetCandidateEntry(call);
    if (SSGetEEAlwaysPartialInline(inlinee->symbol))
        return 1;
    if (!InlAllocaRelatedChecks(inlinee->symbol, entry, (inlinee->flags >> 12) & 1, p6, flags))
        return 0;
    actual = call->src->next;
    formal = (Tuple *)entryTup->parameters;
    if (inlinee->retSym != 0) {
        unsigned type;
        if (actual == 0)
            return 0;
        type = actual->type.bits;
        if ((type & 0x1f000) == 0x5000)
            return 0;
        if ((type & 0xfff) != 8)
            return 0;
        actual = actual->next;
    }
    for (; actual; actual = actual->next) {
        Tuple *def;
        if (!((1u << actual->kind) & 6u))
            continue;
        def = (Tuple *)actual->sym->definition;
        if (def == 0)
            continue;
        if (def->opcode != 0x50d && def->opcode != 0x524)
            continue;
        if (formal == 0)
            return 0;
        if (InlArgumentsTypeMatch(formal, actual) == 0)
            return 0;
        formal = formal->next;
    }
    if ((entry->field_5c & 0x2000) == 0) {
        if ((f->symbol->field_20 & 0x10000000) != 0) {
            if ((inlinee->symbol->field_20 & 0x10000000) == 0 || (inlinee->flags & 2) != 0)
                return 0;
        }
        pogo = tls_dcf4.state;
        if (pogo == 2) {
            if (tls_dcf4.flag == 0) {
                if ((inlinee->pragstat & 0x200000) == 0)
                    return 0;
            } else if ((inlinee->pragstat & 0x200000) != 0)
                return 0;
        }
        if (tls_dcf4.flag != 0 && entry->field_58 != 0) {
            void *bucket;
            if (!IsReadDeterministic(entry))
                return 0;
            bucket = ((void **)&tls_dcf4.buckets)[entry->field_28 & 0x3ff];
            if (bucket != 0) {
                if (*(void **)((char *)bucket + 4) != entry)
                    return 0;
                if ((*(unsigned char *)((char *)bucket + 0xc) & 1) == 0)
                    return 0;
            }
        }
        if (tls_dcf4.flag == 0) {
            if ((inlinee->pragstat & 0x200000) != 0) {
                if (tls_dcf4.state == 2)
                    PogoInlineWarn(f, call, g_100281f4);
                return 0;
            }
            if (FPMPrecisionsMatch(f, inlinee) == 0)
                return 0;
        } else {
            if ((inlinee->pragstat & 0x200000) == 0) {
                if (tls_dcf4.state == 2)
                    PogoInlineWarn(f, call, g_10028204);
                return 0;
            }
        }
        gopt = tls_dcf4.flag;
        if (gopt == 0 && (f->flags & 0x80) != 0)
            return 0;
        if (tls_dcf4.state != 0) {
            if (PogoShouldAbortInline(inlinee))
                return 0;
        }
    }
    return 1;
}
