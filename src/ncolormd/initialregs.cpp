// The set of physical registers a value of a given type starts in, on the machine the compiler targets.
#include "internal.h"
#include "tuple.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) tagBV *tls_5e8;          // free list of small bit vectors
extern __declspec(thread) tagBV *tls_11970;
extern __declspec(thread) tagBV *tls_11974;
extern __declspec(thread) tagBV *tls_11978;
extern __declspec(thread) tagBV *tls_1197c;
extern __declspec(thread) tagBV *tls_11980;
extern __declspec(thread) tagBV *tls_11984;
extern __declspec(thread) tagBV *tls_11988;
extern __declspec(thread) tagBV *tls_1198c;
extern __declspec(thread) tagBV *tls_11990;
extern __declspec(thread) tagBV *tls_11994;
extern __declspec(thread) tagBV *tls_11998;
extern __declspec(thread) tagBV *tls_1199c;
extern __declspec(thread) tagBV *tls_119a0;
extern __declspec(thread) tagBV *tls_119a4;
extern __declspec(thread) tagBV *tls_119ac;
extern __declspec(thread) tagBV *tls_119b0;

char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall assert(void *context, unsigned code);
extern void *g_1003d200;

// @ 0x100693b0 open regalloc: same type tree, but the build keeps the TLS base in esi and the result in edi
// (the original uses edi for the TLS base and esi for the result) and spills the width; 516 bytes against 443.
tagBV * __fastcall NColMdGetInitialRegisters(TupleType type)
{
    tagBV *result = tls_5e8;
    if (!result) {
        result = (tagBV *)getmem(8, 8);
    } else {
        tls_5e8 = *(tagBV **)result;
        *(int *)result = 0;
    }
    *(unsigned char *)((char *)result + 4) = 8;

    tagBV *src;
    switch ((int)((type.bits >> 12) & 0x1f)) {
    case 1:
    case 2:
    case 3:
    case 6:
        switch (type.bits & 0xfff) {
        case 1:
            src = tls_1197c;
            break;
        case 2:
            src = tls_11978;
            break;
        case 4:
            src = tls_11974;
            break;
        case 8:
            src = tls_11970;
            break;
        default:
            assert(g_1003d200, 0x276);
            src = tls_11990;
            break;
        }
        break;
    case 5:
        if ((type.bits & 0xfff) == 4) {
            src = tls_119ac;
        } else if ((type.bits & 0xfff) == 8) {
            src = tls_119b0;
        } else {
            assert(g_1003d200, 0x282);
            src = tls_11990;
        }
        break;
    case 12:
        if ((type.bits & 0xfff) == 4) {
            src = tls_11990;
        } else if ((type.bits & 0xfff) == 8) {
            src = tls_1198c;
        } else if ((type.bits & 0xfff) == 16) {
            src = tls_11988;
        } else if ((type.bits & 0xfff) == 32) {
            src = tls_11984;
        } else {
            assert(g_1003d200, 0x290);
            src = tls_11990;
        }
        break;
    case 13:
        if ((type.bits & 0xfff) == 8) {
            src = tls_119a4;
        } else if ((type.bits & 0xfff) == 16) {
            src = tls_119a0;
        } else if ((type.bits & 0xfff) == 32) {
            src = tls_11984;
        } else {
            assert(g_1003d200, 0x29d);
            src = tls_11990;
        }
        break;
    case 14:
        if ((type.bits & 0xfff) == 4) {
            src = tls_1199c;
        } else if ((type.bits & 0xfff) == 8) {
            src = tls_11998;
        } else if ((type.bits & 0xfff) == 16) {
            src = tls_11994;
        } else if ((type.bits & 0xfff) == 32) {
            src = tls_11984;
        } else {
            assert(g_1003d200, 0x2ab);
            src = tls_11990;
        }
        break;
    case 15:
        src = tls_11980;
        break;
    default:
        assert(g_1003d200, 0x2af);
        src = tls_11990;
        break;
    }
    SbvCopy(result, src);
    return result;
}
