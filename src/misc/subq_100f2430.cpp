// MscDoInitIl (misc.obj): appends the init-list records describing an initializer leaf.
#include "tuple.h"

struct initil {
    int kind;                // 0
    initil *sub;             // 4
    unsigned type;           // 8
    unsigned short size16;   // 0xc
    unsigned short field_e;  // 0xe
    int field_10;            // 0x10
    int field_14;            // 0x14
    int cnt;                 // 0x1a
};
struct tagSYM {
    char field_0[4];
    tagSYM *field_4;         // 4
    unsigned field_8;        // 8
    tagSYM *field_c;         // 0xc
    char field_10[0x10];
    unsigned flags_20;       // 0x20
    int field_24;            // 0x24
    int field_28;            // 0x28
    char field_2c[0xb];
    char field_37;           // 0x37
};
struct InitTls {
    char pad[0x850];
    void *module;            // 0x850
};
extern __declspec(thread) InitTls tls_0;
extern int tls_index;
extern unsigned L2Key;

initil *__fastcall new_init(int kind);
unsigned __fastcall iltype(TupleType type);
initil **__fastcall InitCreateSymbolicSubrec(initil **tail, tagSYM *sym, int value, int count, int kind);
void __fastcall FMrt_r4(void *src, void *dst);
void *__fastcall getmem(int pool, int size);
int __cdecl memset(void *dst, int value, unsigned n);
void *__cdecl memcpy(void *dst, const void *src, unsigned n);
tagSYM *__fastcall symlook(unsigned type, void *module);

// @ 0x100f2430 open 75% regalloc: no frame here vs sub esp,0x10 in the original, tail lands in edi vs ebx, and the iconst/double paths spill differently (the original stores the double through a stack temp) 75%
initil **__fastcall MscDoInitIl(initil **tail, tagSYM *sym, Tuple *leaf, int count, int size)
{
    initil *in;
    if (count * size == 0)
        return tail;
    unsigned char kind = leaf->kind;
    if (kind == 7) {
        in = new_init(1);
        *tail = in;
        in->cnt = size;
        in->size16 = (unsigned short)count;
        in->type = iltype(leaf->type);
        in->field_e = (unsigned short)leaf->field_28;
        in->field_10 = leaf->field_2c;
        return &in->sub;
    }
    if (kind == 8) {
        unsigned low = leaf->type.bits & 0xfff;
        if (low != 4) {
            in = new_init(1);
            *tail = in;
            in->cnt = size;
            in->size16 = (unsigned short)count;
            in->type = iltype(leaf->type);
            double d = *(double *)&leaf->field_24;
            *(double *)&in->field_e = d;
            return &in->sub;
        }
        in = new_init(1);
        *tail = in;
        in->cnt = size;
        in->size16 = (unsigned short)count;
        in->type = iltype(leaf->type);
        FMrt_r4(&leaf->field_24, &in->field_e);
        return &in->sub;
    }
    if (kind == 4)
        return InitCreateSymbolicSubrec(tail, leaf->sym, 0, count, 2);
    if (kind != 3) {
        tagSYM *s = leaf->sym->field_4;
        if (!(s->flags_20 & 0x480)) {
            in = new_init(1);
            *tail = in;
            in->cnt = size;
            in->size16 = (unsigned short)count;
            in->field_e = (unsigned short)getmem(5, count);
            memset((void *)(unsigned)in->field_e, 0, count);
            in->type = 6;
            return &in->sub;
        }
        initil *src = ((initil *)s->field_37)->sub;
        for (; src; src = src->sub) {
            initil *c = new_init(src->kind);
            *tail = c;
            memcpy(c, src, sizeof(initil));
            if (tls_0.module != (void *)s->field_8 && (c->kind == 2 || c->kind == 0x14) && c->type < L2Key)
                c->type = symlook(c->type, (void *)s->field_8)->field_8;
            c->sub = 0;
            tail = &c->sub;
        }
        return tail;
    }
    return InitCreateSymbolicSubrec(tail, leaf->sym->field_c->field_4, leaf->sym->field_28, count, 2);
}
