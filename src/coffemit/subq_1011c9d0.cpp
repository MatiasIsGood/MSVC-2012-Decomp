// @ 0x1011c9d0 open 77%
// build: /Zc:wchar_t-

struct DATABUF {
    DATABUF *next;          // 0x00
    unsigned pos;           // 0x04
    unsigned cap;           // 0x08
    char *buf;              // 0x0c
    unsigned field_10;      // 0x10
    unsigned char flags;    // 0x14
};
struct IfileState {
    char field_0[0x4d];
    unsigned char flags;    // 0x4d
};
struct tagIFILE {
    DATABUF *first;         // 0x00
    unsigned long size;     // 0x04
    char field_8[8];
    IfileState *state;      // 0x10
};
struct tagCOFF_VIRTSECT {
    char field_0[0x1c];
    unsigned long field_1c;  // 0x1c
};

extern __declspec(thread) tagIFILE *tls_58ec;
extern __declspec(thread) int tls_58f0;
extern __declspec(thread) tagCOFF_VIRTSECT *tls_58e4;

extern void *(__fastcall *g_103e6fb4)(unsigned);
DATABUF *IfileAllocFixedBuf(unsigned long, int);
void *p2malloc(unsigned);
void __fastcall IFileUpdateCurUsed(tagIFILE *, unsigned);
void IfilePutNbytes(const char *, unsigned, int);
extern "C" __declspec(dllimport) unsigned __cdecl SigForPbCb(const unsigned char *, unsigned, unsigned);
extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);

static __forceinline void SmallCopy(char *dest, const char *src, unsigned bytes)
{
    if (bytes > 8)
        memcpy(dest, src, bytes);
    else
        while (bytes--)
            *dest++ = *src++;
}

void __fastcall SectionPutNbytes(const char *p, unsigned n)
{
    unsigned avail;

    if (n == 0)
        return;
    tagIFILE *file = tls_58ec;
    if (file->state && (file->state->flags & 2)) {
        file->size += n;
        return;
    }
    DATABUF *buf = file->first;
    if (!buf) {
        avail = n < 0x28 ? 0x28 : n > 0x1f4 ? 0x1f4 : n;
        buf = (DATABUF *)g_103e6fb4(sizeof(DATABUF));
        if (avail) {
            buf->buf = (char *)p2malloc(avail);
            buf->cap = avail;
        }
        buf->flags &= ~1;
        file->first = buf;
        buf->next = buf;
    }
    avail = buf->cap - buf->pos;
    if (avail < n) {
        IfilePutNbytes(p, avail, 0);
        n -= avail;
        p += avail;
        unsigned cap = buf->cap + buf->cap;
        if (cap >= 0x1f4)
            cap = 0x1f4;
        if (cap <= n)
            cap = n;
        buf = IfileAllocFixedBuf(cap, 0);
        buf->next = file->first->next;
        file->first->next = buf;
        file->first = buf;
    }
    if (n) {
        buf->flags &= ~0x20;
        if (n > buf->cap - buf->pos)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xc68);
        SmallCopy(buf->buf + buf->pos, p, n);
        buf->pos += n;
        if (tls_58f0) {
            if (tls_58f0 != 1)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x79e);
            if (tls_58e4)
                tls_58e4->field_1c = SigForPbCb((const unsigned char *)(buf->buf + buf->pos - n), n, tls_58e4->field_1c);
        }
    }
    IFileUpdateCurUsed(file, n);
}
