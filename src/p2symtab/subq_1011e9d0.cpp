// @ 0x1011e9d0 open 56%
struct initil;
struct tagILMAP;

extern void *getmem(int pool, int size);
extern int shread();
extern unsigned long loread();
extern void nread(void *dst, int n);
extern unsigned long doread();
extern void int64read(void *lo, void *hi);
extern void tiskip();
extern void free_init(initil *n);
extern void assert(int expr, int line);
extern void *memcpy(void *, const void *, unsigned);

extern int g_10018870;

struct initil {
    int field_0;              // +0  kind
    initil *child;            // +4
    int field_8;              // +8  key / opcode
    unsigned short len;       // +0xc
    union {
        unsigned char *data;  // +0xe
        unsigned char bytes[4];
    } u;
    unsigned char field_10;   // +0x10
    unsigned char field_11;
    unsigned char field_12[8]; // +0x12 64-bit value
    unsigned short field_1a;  // +0x1a count
};

struct tagILMAP {
    char *cursor;             // +0
    char pad_4[4];
    int field_8;              // +8
    char pad_c[4];
    int field_10;             // +0x10
};

struct TlsModule {
    char pad_0[0x444];
    initil *initFree;         // +0x444
    char pad_448[0x408];
    void *field_850;          // +0x850
};

extern __declspec(thread) char tls_0[];

static __forceinline TlsModule *State()
{
    TlsModule *p = (TlsModule *)(tls_0 + 8);
    __assume(p != 0);
    return p;
}

#define CUR (*(unsigned char **)map)
#define IV_CNT(n) ((n)->field_1a)
#define IV_LEN(n) ((n)->len)
#define IV_DATAP(n) ((n)->u.data)

static initil *new_init(int kind)
{
    initil *n;
    TlsModule *st = State();
    if (st->initFree) {
        n = st->initFree;
        st->initFree = (initil *)n->child;
        n->field_0 = 7;
    } else
        n = (initil *)getmem(0x1f, 0x1e);
    n->field_0 = kind;
    return n;
}

void init_values(tagILMAP *map, initil *head)
{
    initil *owner = head;  // node whose child the next value node is linked to
    initil *run = 0;       // first string piece of a joined run
    int joining = 0;
    int kind = *CUR++;

    if (kind == 7)
        return;
    for (;;) {
        int tail = 0;  // 1: scalar reads, 2: string reads
        initil *n = 0;

        if (kind == 6) {
            joining = 0;
            owner->child = run;
            owner = run;
            run = 0;
        } else {
            n = new_init(kind);
            switch (kind) {
            case 1:
                IV_CNT(n) = 1;
                tail = 1;
                break;
            case 2:
            case 0x14:
                n->field_8 = loread();
                n->len = (unsigned short)loread();
                n->field_10 = *CUR++;
                break;
            case 3:
                IV_CNT(n) = 1;
                tail = 2;
                break;
            case 4:
                *(unsigned char *)((char *)n + 8) = *CUR++;
                break;
            case 5: {
                unsigned char c;
                n->len = (unsigned short)loread();
                c = *CUR++;
                joining = 1;
                if (c != 1 && c != 3)
                    assert(0, 0x157c);
                n->field_0 = 1;
                tail = (c != 1) ? 2 : 1;
                break;
            }
            case 8:
                n->field_8 = loread();
                break;
            case 0xb: {
                int len;
                unsigned char *d;
                n->field_0 = 1;
                IV_CNT(n) = 1;
                n->field_8 = 6;
                len = shread();
                IV_LEN(n) = (unsigned short)(len + 2);
                d = (unsigned char *)getmem(7, len + 2);
                IV_DATAP(n) = d;
                d[0] = (unsigned char)len;
                d[1] = (unsigned char)(len >> 8);
                nread(d + 2, len);
                break;
            }
            case 0x10: {
                initil **pp = (initil **)((char *)n + 0x1a);
                int k = 0x10;
                while (k != 0x11) {
                    initil *pr = (initil *)getmem(4, 0x1e);
                    *pp = pr;
                    *((unsigned char *)pr + 4) = *CUR++;
                    *((unsigned char *)pr + 5) = *CUR++;
                    k = *CUR++;
                    pp = (initil **)pr;
                }
                tail = 1;
                break;
            }
            case 0x18: {
                int v;
                nread(&v, 4);
                n->field_8 = v;
                break;
            }
            }
        }

        if (tail == 1) {
            n->field_8 = *CUR++;
            IV_LEN(n) = (unsigned short)*CUR++;
            switch (IV_LEN(n)) {
            case 1:
                *IV_DATAP(n) = *CUR++;
                break;
            case 2:
                *(unsigned short *)IV_DATAP(n) = (unsigned short)shread();
                break;
            case 4:
                *(unsigned long *)IV_DATAP(n) = loread();
                break;
            case 8:
                ((unsigned long *)IV_DATAP(n))[0] = loread();
                ((unsigned long *)IV_DATAP(n))[1] = loread();
                break;
            }
        } else if (tail == 2) {
            int pool = 4;
            int len;
            unsigned char *d;
            initil *m;
            initil *v;
            for (m = (initil *)State()->field_850; m != 0; m = m->child) {
                for (v = m->child; v != 0; v = v->child)
                    if (v->field_8 == head->field_10) {
                        pool = 7;
                        break;
                    }
            }
            n->field_0 = 1;
            len = shread();
            IV_LEN(n) = (unsigned short)len;
            d = (unsigned char *)getmem(pool, (unsigned short)len);
            IV_DATAP(n) = d;
            for (unsigned i = (unsigned short)IV_LEN(n); i != 0; i--)
                *d++ = *CUR++;
            n->field_8 = 6;
        }

        if (kind != 6) {
            if (joining) {
                if (run != 0) {
                    unsigned char *src1;
                    unsigned char *src2;
                    unsigned char *buf;
                    int len1, len2;
                    if (run->field_0 != 1)
                        assert(0, 0x1640);
                    src1 = (run->field_8 == 6) ? IV_DATAP(run) : run->u.bytes;
                    src2 = (n->field_8 == 6) ? IV_DATAP(n) : n->u.bytes;
                    len1 = IV_LEN(run);
                    len2 = (unsigned short)IV_LEN(n);
                    buf = (unsigned char *)getmem(4, len2 + len1);
                    memcpy(buf, src1, len1);
                    memcpy(buf + len1, src2, IV_LEN(n));
                    IV_LEN(run) = (unsigned short)(IV_LEN(run) + IV_LEN(n));
                    run->field_8 = 6;
                    IV_DATAP(run) = buf;
                    free_init(n);
                } else {
                    run = n;
                }
            } else {
                owner->child = n;
                owner = n;
                if (run != 0)
                    assert(0, 0x1638);
            }
        }

        kind = *CUR++;
        if (kind == 7)
            return;
    }
}
