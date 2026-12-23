// SectEH_EHClause (imeta.obj): one exception clause of a method, widened if the section holds the small form.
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
