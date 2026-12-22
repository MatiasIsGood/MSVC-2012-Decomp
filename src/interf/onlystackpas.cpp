// Whether a PAS set contains nothing but stack-symbol references.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_dcf4;
extern "C" int g_103f99a4;   // FWvmSafe
extern __declspec(thread) void *tls_ebc0;
extern __declspec(thread) unsigned tls_ec48;
struct PasWord { unsigned lo, hi; };
extern __declspec(thread) PasWord *tls_ec1c;
extern __declspec(thread) void **tls_ebf0;
extern __declspec(thread) tagBV *tls_ecfc;
extern __declspec(thread) tagSYM *tls_ec30;
extern __declspec(thread) tagSYM *tls_ec34;

unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

struct SymNode {
    SymNode *field_0;
    tagSYM *field_4;
};

// @ 0x1019abf0 open 75% schedule: the TLS base is loaded after the early PAS check and the tail folds one return into a setcc
int __fastcall ItfIsOnlyStackSymPas(unsigned pas)
{
    if (pas == 1 || !tls_dcf4 || g_103f99a4 || !tls_ebc0)
        return 0;
    if (pas >= *(volatile unsigned *)&tls_ec48)
        pas = tls_ec1c[(pas - tls_ec48) * 2].lo;
    SymNode *node = (SymNode *)tls_ebf0[pas];
    if (!node)
        return 0;
    if (SbvTestBit(tls_ecfc, pas))
        return 0;
    while (node) {
        tagSYM *sym = node->field_4;
        unsigned char kind = sym->byte_8;
        if (kind == 0xc) {
            if (sym == tls_ec30 || sym == tls_ec34)
                return 0;
            break;
        }
        if (kind == 5) {
            node = node->field_0;
            continue;
        }
        if (kind != 4)
            return 0;
        break;
    }
    return 1;
}
