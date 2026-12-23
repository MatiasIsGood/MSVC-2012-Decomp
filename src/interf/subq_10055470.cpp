// interf.obj: a new PAS entry and its interference bit vector.

struct tagBV {
    int field_0;
    unsigned char size;                                 // 0x04
    char field_5[3];
    unsigned field_8;
};

struct PasEntry {
    unsigned field_0, field_4, field_8, field_c;        // 16 bytes
};

struct InterfTls {
    char gap_0[0xebc4];
    int used;                                           // 0xebc4
    unsigned *bvIndex;                                  // 0xebc8
    char gap_ebcc[0xebd0 - 0xebcc];
    int bvCapacity;                                     // 0xebd0
    char gap_ebd4[0xebf8 - 0xebd4];
    tagBV *field_ebf8;                                  // 0xebf8
    tagBV *field_ebfc;                                  // 0xebfc
    tagBV *field_ec00;                                  // 0xec00
    char gap_ec04[0xec1c - 0xec04];
    PasEntry *entries;                                  // 0xec1c
    int capacity;                                       // 0xec20
    char gap_ec24[0xec48 - 0xec24];
    int base;                                           // 0xec48
};

extern __declspec(thread) InterfTls tls_0;

char *__fastcall getmem(unsigned pool, unsigned size);
void *__fastcall memcpy(void *dst, const void *src, unsigned n);
tagBV *__fastcall BvAllocPbv(int n);
int __fastcall SbvNextEx(unsigned *bv, int *state);
void *__fastcall SbvGetOrAddNode(void *set, int index);
void __fastcall SbvSetBit(unsigned *bv, int index);
int __fastcall SbvTestBit(unsigned *bv, int index);
void __fastcall SbvFree(void *set);
void *__fastcall SbvAlloc(void *set);
int __fastcall ItfPasInterf(int a, int b);

extern unsigned BIT_masks[];
extern unsigned g_100013b4[];

// @ 0x10055470 open 24% partial: only the PAS lookup and the entry/bit-vector growth path are written; the sparse-bit-vector merge and interference walk after it are not
unsigned __fastcall ItfNewPASAux(unsigned home, long owner, unsigned a, unsigned b, unsigned c, unsigned d)
{
    InterfTls *tls = &tls_0;
    if (d == 0) {
        int n = tls->used - tls->base;
        if (n >= 0) {
            PasEntry *e = tls->entries + n;
            for (;;) {
                if (e->field_4 == home && e->field_c == owner && e->field_8 == a)
                    return tls->base + n;
                --e;
                if (--n < 0)
                    break;
            }
        }
    }
    if (tls->used - tls->base + 1 == tls->capacity) {
        int grow = tls->capacity / 4 + 1;
        PasEntry *grown = (PasEntry *)getmem(0, (tls->capacity + grow) * 16);
        memcpy(grown, tls->entries, tls->capacity * 16);
        tls->entries = grown;
        tls->capacity += grow;
    }
    tls->used++;
    int slot = tls->used - tls->base;
    PasEntry *e = tls->entries + slot;
    e->field_0 = b;
    e->field_4 = home;
    e->field_c = owner;
    e->field_8 = a;
    if (tls->used == tls->bvCapacity) {
        int grow = tls->bvCapacity / 4 + 1;
        unsigned *grown = (unsigned *)getmem(0, (tls->bvCapacity + grow) * 4);
        memcpy(grown, tls->bvIndex, tls->bvCapacity * 4);
        tls->bvIndex = grown;
        tls->bvCapacity += grow;
    }
    tagBV *bv = BvAllocPbv(9);
    bv->size = 9;
    return slot;
}
