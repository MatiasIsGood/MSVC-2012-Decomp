// IfilePutNbytes: append n bytes to the current COFF output stream, or n
// copies of *p when flag is set. Adapted from the 2005 compiler's
// coffemit.c:1151 to the 17.00.61030 layout (variable-size ring buffers).
// build: /Zc:wchar_t-
#include "coffemit.h"

struct DATABUF {
    DATABUF *next;                  // 0x00
    unsigned used;                  // 0x04
    unsigned size;                  // 0x08
    char *data;                     // 0x0c
    char field_10[4];               // 0x10
    unsigned char field_14;         // 0x14
};

struct IfileState {
    char field_0[0x4d];
    unsigned char flags;            // 0x4d
};

struct tagIFILE {
    DATABUF *first;                 // 0x00
    unsigned long size;             // 0x04
    DATABUF *current;               // 0x08
    char pad_c[4];
    IfileState *state;              // 0x10
};

extern __declspec(thread) tagIFILE *tls_58ec;
extern __declspec(thread) int tls_58f0;
extern __declspec(thread) tagCOFF_VIRTSECT *tls_58e4;

extern void *(__fastcall *g_103e6fb4)(unsigned);
extern unsigned g_103e6fe8;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

void *p2malloc(unsigned);
DATABUF *__fastcall IfileAllocFixedBuf(unsigned long size, int extended);
void CoffSpillIfilesToTmpFiles();
extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" __declspec(dllimport) void *__cdecl memset(void *, int, unsigned);
extern "C" __declspec(dllimport) unsigned __cdecl SigForPbCb(const unsigned char *, unsigned, unsigned);
__declspec(noreturn) void assert(const unsigned short *, int);

// @ 0x1011f890 open 85% other: the 2012 ring-buffer layout and the inlined checksum/size update are reconstructed from the listing; the original's register homes and its spilled m local differ
void __fastcall IfilePutNbytes(const char *p, unsigned n, int flag)
{
    DATABUF *b;
    unsigned m;

    if (n == 0)
        return;
    tagIFILE *f = tls_58ec;
    if (f->state && (f->state->flags & 2)) {
        f->size += n;
        return;
    }

    b = f->first;
    if (!b) {
        b = IfileAllocFixedBuf(n < 0x28 ? 0x28 : n, 0);
        f->first = b;
        b->next = b;
    }

    for (;;) {
        m = b->size - b->used;
        if (m < n) {
            IfilePutNbytes(p, m, flag);
            n -= m;
            if (!flag)
                p += m;
            unsigned size = b->size * 2;
            if (size >= 500)
                size = 500;
            if (size <= n)
                size = n;
            DATABUF *nb = (DATABUF *)g_103e6fb4(sizeof(DATABUF));
            if (size) {
                nb->data = (char *)p2malloc(size);
                nb->size = size;
                nb->field_14 &= ~1;
            }
            nb->next = f->first->next;
            f->first->next = nb;
            f->first = nb;
            b = nb;
            continue;
        }

        if (n == 0)
            break;
        unsigned avail = b->size - b->used;
        b->field_14 &= ~0x20;
        if (n > avail)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xc68);

        char *d = b->data + b->used;
        if (flag) {
            memset(d, (signed char)*p, n);
        } else if (n > 8) {
            memcpy(d, p, n);
        } else {
            unsigned k = n;
            do {
                *d++ = *p++;
            } while (--k != 0);
        }
        b->used += n;

        if (tls_58f0) {
            if (tls_58f0 != 1)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xc68);
            if (tls_58e4)
                tls_58e4->field_1c = SigForPbCb((const unsigned char *)(b->data + b->used - n),
                                                n, tls_58e4->field_1c);
        }
        f->size += n;
        g_103e6fe8 += n;
        if (Ltcg.value && g_103e6fe8 > 150000000)
            CoffSpillIfilesToTmpFiles();
        return;
    }
}
