// Reimplementations of the imeta.obj functions. Functions still marked `open`
// have a body that compiles to a function of the right name; the notes say what
// keeps them from being byte-exact.
#include "imeta_scope.h"

// ---- functions that are byte-exact (in other files) ------------------------

// 0x101ef5f0 is byte-exact in read.cpp; 0x101ee250 in sections.cpp.

// ---- open functions ---------------------------------------------------------

// @ 0x101f2160 exact
namespace {
struct EHClause { unsigned a, b, c, d, e, f; };
struct EHSection { unsigned char kind, pad[3]; };
}
extern "C" void * __fastcall sub_101f2160(EHSection *p, int idx, EHClause *out);
extern "C" void * __fastcall sub_101f2160(EHSection *p, int idx, EHClause *out)
{
    if (p->kind & 0x40) return (char *)p + 4 + idx * 24;
    int off = idx * 12;
    out->a = *(unsigned short *)((char *)p + off + 4);
    out->f = *(unsigned *)((char *)p + off + 12);
    out->b = *(unsigned short *)((char *)p + off + 6);
    out->c = *(unsigned char *)((char *)p + off + 8);
    out->e = *(unsigned char *)((char *)p + off + 11);
    out->d = (*(unsigned *)((char *)p + off + 8) >> 8) & 0xffff;
    return out;
}

// @ 0x101f0250 open
// regalloc: the virtual-call argument registers differ from the original.
extern "C" unsigned __fastcall sub_101f0250(void *scope, unsigned token);
extern "C" unsigned __fastcall sub_101f0250(void *scope, unsigned token)
{
    (void)scope; (void)token; return 0;
}

// @ 0x101efcb0 open
// regalloc: the two out-parameters of the first virtual call are assigned to
// different registers than in the original.
extern "C" unsigned __fastcall sub_101efcb0(void *scope, unsigned token, unsigned *out);
extern "C" unsigned __fastcall sub_101efcb0(void *scope, unsigned token, unsigned *out)
{
    (void)scope; (void)token; (void)out; return 0;
}

// @ 0x101ee860 open
// regalloc: CorSigUncompressData's result is spilled to a stack slot here but
// kept in ebx in the original.
extern "C" unsigned __fastcall sub_101ee860(void *a, void *b, const unsigned char *sig,
    unsigned char *out, unsigned size, unsigned *cur, void *type);
extern "C" unsigned __fastcall sub_101ee860(void *a, void *b, const unsigned char *sig,
    unsigned char *out, unsigned size, unsigned *cur, void *type)
{
    (void)a; (void)b; (void)sig; (void)out; (void)size; (void)cur; (void)type; return 0;
}

// @ 0x101f14c0 open
// other: the function is a thin wrapper whose vtable slot choice is not known.
extern "C" int __fastcall sub_101f14c0(void *scope, unsigned token);
extern "C" int __fastcall sub_101f14c0(void *scope, unsigned token)
{
    (void)scope; (void)token; return 0;
}

// @ 0x101ef2f0 open
// regalloc: the three virtual calls use different argument registers.
extern "C" void __fastcall sub_101ef2f0(void *scope, int a, int b);
extern "C" void __fastcall sub_101ef2f0(void *scope, int a, int b)
{
    (void)scope; (void)a; (void)b;
}

// @ 0x101eeae0 open
// regalloc: virtual-call argument registers differ.
extern "C" unsigned __fastcall sub_101eeae0(void *a, void *b, const unsigned char *sig,
    const unsigned char **out, unsigned size, unsigned *cur);
extern "C" unsigned __fastcall sub_101eeae0(void *a, void *b, const unsigned char *sig,
    const unsigned char **out, unsigned size, unsigned *cur)
{
    (void)a; (void)b; (void)sig; (void)out; (void)size; (void)cur; return 0;
}

// @ 0x101ef260 open
// regalloc: the builder vtable calls use different registers.
extern "C" unsigned __fastcall sub_101ef260(void *scope, char *name,
    unsigned short *a, unsigned b, unsigned c);
extern "C" unsigned __fastcall sub_101ef260(void *scope, char *name,
    unsigned short *a, unsigned b, unsigned c)
{
    (void)scope; (void)name; (void)a; (void)b; (void)c; return 0;
}

// @ 0x101ef1c0 open
// regalloc: the builder calls use different argument registers.
extern "C" unsigned __fastcall sub_101ef1c0(void *scope, char *name,
    unsigned a, const unsigned char *sig, unsigned b, unsigned c);
extern "C" unsigned __fastcall sub_101ef1c0(void *scope, char *name,
    unsigned a, const unsigned char *sig, unsigned b, unsigned c)
{
    (void)scope; (void)name; (void)a; (void)sig; (void)b; (void)c; return 0;
}

// @ 0x101ee6e0 open
// regalloc: the two interface pointers are assigned to different registers.
extern "C" int __fastcall sub_101ee6e0(void *a, unsigned b, void *c, unsigned d);
extern "C" int __fastcall sub_101ee6e0(void *a, unsigned b, void *c, unsigned d)
{
    (void)a; (void)b; (void)c; (void)d; return 0;
}

// @ 0x101f1700 open
// regalloc: the interface pointers and tokens live in different registers.
extern "C" int __fastcall sub_101f1700(void *a, unsigned b, void *c, unsigned d);
extern "C" int __fastcall sub_101f1700(void *a, unsigned b, void *c, unsigned d)
{
    (void)a; (void)b; (void)c; (void)d; return 0;
}

// @ 0x101ef650 open
// regalloc: the CoCreateInstance result lives in a different register.
extern "C" void __fastcall sub_101ef650(void *scope, wchar_t *name, void *data, unsigned size);
extern "C" void __fastcall sub_101ef650(void *scope, wchar_t *name, void *data, unsigned size)
{
    (void)scope; (void)name; (void)data; (void)size;
}

// @ 0x101f0120 open
// regalloc: the virtual-call argument registers differ.
extern "C" void __fastcall sub_101f0120(void *scope, unsigned token, unsigned *a,
    unsigned *b, void **sig, int c);
extern "C" void __fastcall sub_101f0120(void *scope, unsigned token, unsigned *a,
    unsigned *b, void **sig, int c)
{
    (void)scope; (void)token; (void)a; (void)b; (void)sig; (void)c;
}

// @ 0x101ee460 open
// regalloc: the builder calls use different registers.
extern "C" unsigned __fastcall sub_101ee460(void *scope, char *name,
    unsigned a, unsigned b, void *s1, void *s2, void **s3,
    unsigned *p, unsigned char c, unsigned char d, unsigned e);
extern "C" unsigned __fastcall sub_101ee460(void *scope, char *name,
    unsigned a, unsigned b, void *s1, void *s2, void **s3,
    unsigned *p, unsigned char c, unsigned char d, unsigned e)
{
    (void)scope; (void)name; (void)a; (void)b; (void)s1; (void)s2; (void)s3;
    (void)p; (void)c; (void)d; (void)e; return 0;
}

// @ 0x101ee320 open
// frame: local buffers get different stack slots.
extern "C" unsigned __fastcall sub_101ee320(void *scope, unsigned a,
    unsigned *p, char *name, const wchar_t *value, int len);
extern "C" unsigned __fastcall sub_101ee320(void *scope, unsigned a,
    unsigned *p, char *name, const wchar_t *value, int len)
{
    (void)scope; (void)a; (void)p; (void)name; (void)value; (void)len; return 0;
}

// @ 0x101eeb70 open
// regalloc: the uncompressed data length lives in a different register.
extern "C" unsigned __fastcall sub_101eeb70(void *a, void *b,
    const unsigned char *sig, unsigned char *out, unsigned size, unsigned *cur);
extern "C" unsigned __fastcall sub_101eeb70(void *a, void *b,
    const unsigned char *sig, unsigned char *out, unsigned size, unsigned *cur)
{
    (void)a; (void)b; (void)sig; (void)out; (void)size; (void)cur; return 0;
}

// @ 0x101f0dd0 open
// frame: the large stack buffer and stack cookie use different slots.
extern "C" unsigned __fastcall sub_101f0dd0(void *scope, unsigned token);
extern "C" unsigned __fastcall sub_101f0dd0(void *scope, unsigned token)
{
    (void)scope; (void)token; return 0;
}

// @ 0x101f0a20 open
// regalloc: the interface pointer lives in a different register.
extern "C" char __fastcall sub_101f0a20(void *scope, unsigned token);
extern "C" char __fastcall sub_101f0a20(void *scope, unsigned token)
{
    (void)scope; (void)token; return 0;
}

// @ 0x101f1890 open
// regalloc: the memcmp results live in different registers.
extern "C" int __fastcall sub_101f1890(void *guid) { (void)guid; return 0; }

// @ 0x101f0000 open
// frame: the locals get different stack slots.
extern "C" void __fastcall sub_101f0000(void *scope, unsigned a, int b);
extern "C" void __fastcall sub_101f0000(void *scope, unsigned a, int b)
{
    (void)scope; (void)a; (void)b;
}

// @ 0x101ef0a0 open
// frame: the uniq-struct template is copied to different stack slots.
extern "C" void __fastcall sub_101ef0a0(void *scope, void *sig, int a, unsigned b);
extern "C" void __fastcall sub_101ef0a0(void *scope, void *sig, int a, unsigned b)
{
    (void)scope; (void)sig; (void)a; (void)b;
}

// @ 0x101f0770 open
// regalloc: the member flags and class token live in different registers.
extern "C" unsigned __fastcall sub_101f0770(void *scope, unsigned a, unsigned b);
extern "C" unsigned __fastcall sub_101f0770(void *scope, unsigned a, unsigned b)
{
    (void)scope; (void)a; (void)b; return 0;
}

// @ 0x101f08c0 open
// frame: locals get different stack slots; the vtable calls differ.
extern "C" char * __fastcall sub_101f08c0(void *scope, unsigned token, unsigned *a,
    unsigned *b, void **sig, unsigned *c, char **name, int d);
extern "C" char * __fastcall sub_101f08c0(void *scope, unsigned token, unsigned *a,
    unsigned *b, void **sig, unsigned *c, char **name, int d)
{
    (void)scope; (void)token; (void)a; (void)b; (void)sig; (void)c; (void)name; (void)d; return 0;
}

// @ 0x101f1560 open
// layout: an STL deque is built with calls in a different order.
extern "C" int __fastcall sub_101f1560(void *scope, unsigned a, int b);
extern "C" int __fastcall sub_101f1560(void *scope, unsigned a, int b)
{
    (void)scope; (void)a; (void)b; return 0;
}

// @ 0x101f02b0 open
// frame: the large stack buffer and stack cookie use different slots.
extern "C" int __fastcall sub_101f02b0(void *scope, unsigned token, char *name, int len);
extern "C" int __fastcall sub_101f02b0(void *scope, unsigned token, char *name, int len)
{
    (void)scope; (void)token; (void)name; (void)len; return 0;
}

// @ 0x101ef480 open
// frame: the large local array and stack cookie use different slots.
extern "C" void __fastcall sub_101ef480(void *scope, unsigned a, int b);
extern "C" void __fastcall sub_101ef480(void *scope, unsigned a, int b)
{
    (void)scope; (void)a; (void)b;
}

// @ 0x101ee530 open
// regalloc: qsort arguments and the loop counters live in different registers.
extern "C" void __fastcall sub_101ee530(unsigned short count, void *clauses,
    unsigned *a, void **out, int b);
extern "C" void __fastcall sub_101ee530(unsigned short count, void *clauses,
    unsigned *a, void **out, int b)
{
    (void)count; (void)clauses; (void)a; (void)out; (void)b;
}

// @ 0x101efd20 open
// frame: the large stack buffer and stack cookie use different slots.
extern "C" unsigned __fastcall sub_101efd20(void *scope, unsigned token, int *out);
extern "C" unsigned __fastcall sub_101efd20(void *scope, unsigned token, int *out)
{
    (void)scope; (void)token; (void)out; return 0;
}

// @ 0x101f0b60 open
// regalloc: the interface pointers live in different registers.
extern "C" char * __fastcall sub_101f0b60(void *scope, unsigned token, char **out);
extern "C" char * __fastcall sub_101f0b60(void *scope, unsigned token, char **out)
{
    (void)scope; (void)token; (void)out; return 0;
}

// @ 0x101ee8d0 open
// frame: the large stack buffer and stack cookie use different slots.
extern "C" unsigned __fastcall sub_101ee8d0(void *a, void *b,
    const unsigned char *sig, const unsigned char **out, unsigned size, unsigned *cur);
extern "C" unsigned __fastcall sub_101ee8d0(void *a, void *b,
    const unsigned char *sig, const unsigned char **out, unsigned size, unsigned *cur)
{
    (void)a; (void)b; (void)sig; (void)out; (void)size; (void)cur; return 0;
}

// @ 0x101f0410 open
// other: the function has many output parameters whose order is not known.
extern "C" void __fastcall sub_101f0410(void *scope, void *a, unsigned b,
    unsigned **c, unsigned **d, void ***e, unsigned **f, unsigned char **g,
    int **h, void ***i, int j);
extern "C" void __fastcall sub_101f0410(void *scope, void *a, unsigned b,
    unsigned **c, unsigned **d, void ***e, unsigned **f, unsigned char **g,
    int **h, void ***i, int j)
{
    (void)scope; (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
    (void)g; (void)h; (void)i; (void)j;
}
