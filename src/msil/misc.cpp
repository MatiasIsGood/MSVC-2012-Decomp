// Other MSIL helpers: metadata, stack fixups and label tables.
#include "fleet/tuple_s026.h"

struct tagCORSIG;

extern unsigned long g_103fa16c;
extern unsigned long g_103fa170;

// @ 0x101fe370 open other: the RVA-map record layout and the global base pointer are not fully reconstructed
void __fastcall MSILInitRvaMapElem(tagCILMETASCOPE *scope)
{
    char *base = (char *)g_103fa16c;
    unsigned long n = g_103fa170;
    for (unsigned long i = 0; i < n; ++i) {
        base += 0x20;
    }
}

// @ 0x10201380 open other: the expression-untangling walk is not fully reconstructed
Tuple * __fastcall MSILUntangleExprs(Tuple *first, Tuple *where)
{
    Tuple *result = first;
    if (result)
        result = result->next;
    return result;
}

// @ 0x101fcec0 open type: the debug-info record layout is not fully reconstructed
void __fastcall MSILCreateSsrExtEntry(char *a, char *b, unsigned int c, unsigned int d,
                                       unsigned int e, tagCORSIG *sig, int f, unsigned long g,
                                       void *h, int i, char j, const unsigned char *k, unsigned long m)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)sig; (void)f;
    (void)g; (void)h; (void)i; (void)j; (void)k; (void)m;
}

typedef Tuple *(__fastcall *OperandReader)(tagCILMETASCOPE *, unsigned char **, unsigned *);
extern OperandReader g_1001fadc[];
extern unsigned g_10021758[], g_100217e0[];
extern __declspec(thread) int tls_129b0;
extern const unsigned short g_1003be00[];
void assert(const unsigned short *, int);
tagLABELOFFSETLIST *MSILAddLabelOffset(tagLABELOFFSETLIST *, unsigned, tagFUNC *);

// @ 0x101fa440 forced frame align pad; swap 39
tagLABELOFFSETLIST *__fastcall MSILBuildLabelOffsetList(tagCILMETASCOPE *scope, tagFUNC *func,
                                                      unsigned char *p, unsigned count)
{
    tls_129b0 = 1;
    unsigned offset = 0;
    tagLABELOFFSETLIST *labels = 0;
    while (count) {
        unsigned before = count;
        --count;
        unsigned op = *p++;
        if (op == 0xfe) {
            --count;
            op = *p++;
            if (op >= 0x21) {
                assert(g_1003be00, 0x7ee);
                __assume(0);
            }
            op = g_10021758[op];
        } else {
            op = g_100217e0[op];
        }
        if (op == 0x5bb) {
            assert(g_1003be00, 0x7f4);
            __assume(0);
        }

        switch (op) {
        case 0x627: case 0x628: case 0x629: case 0x62a: case 0x62b:
        case 0x62c: case 0x62d: case 0x62e: case 0x62f: case 0x630:
        case 0x631: case 0x632: case 0x633: case 0x6ae: {
            int delta = *(int *)p;
            p += 4;
            count -= 4;
            labels = MSILAddLabelOffset(labels, offset + (before - count) + delta, func);
            break;
        }
        case 0x634: case 0x635: case 0x636: case 0x637: case 0x638:
        case 0x63a: case 0x63b: case 0x63c: case 0x63d: case 0x63e:
        case 0x63f: case 0x640: case 0x641: case 0x6af: {
            int delta = (signed char)*p++;
            --count;
            labels = MSILAddLabelOffset(labels, offset + (before - count) + delta, func);
            break;
        }
        case 0x66e: {
            unsigned n = *(unsigned *)p;
            count -= 4;
            p += 4;
            unsigned base = offset + (before - count) + 4 * n;
            for (; n; --n) {
                int delta = *(int *)p;
                count -= 4;
                p += 4;
                labels = MSILAddLabelOffset(labels, delta + base, func);
            }
            break;
        }
        default:
            if (g_1001fadc[op])
                g_1001fadc[op](scope, &p, &count);
            break;
        }
        offset += before - count;
    }
    tls_129b0 = 0;
    return labels;
}

// @ 0x101fa600 open other: the local-symbol table construction is not fully reconstructed
unsigned int __fastcall MSILBuildLocalSyms(tagFUNC *func, unsigned int *a, unsigned int *b,
                                           tagCORSIG **sigs, int c, int d, char **e)
{
    (void)func; (void)a; (void)b; (void)sigs; (void)c; (void)d; (void)e;
    return 0;
}

// @ 0x101ff600 open other: the metadata token lookup that builds a symbol is not fully reconstructed
tagSYMBOL * __fastcall MSILMakeTokenSym(tagCILMETASCOPE *scope, unsigned long token, int kind)
{
    (void)scope; (void)token; (void)kind;
    return 0;
}
