// @ 0x100f9730 open 87%
// getflags.obj: match one command-line argument against the switch table.
// The 2005 source (MSVC-2005-Decomp/c2/getflags.c) is the guide; the 2012
// signature is (tab, arg, nextword, unused).

typedef unsigned short u16;

struct cmdtab {
    u16 *pattern;       // 0x00
    void *target;       // 0x04
    unsigned char ret;  // 0x08
    unsigned char kind; // 0x09
    char pad_a[2];
};

extern cmdtab *p2tab;               // g_102f9928
extern unsigned char g_102f9931;
extern u16 *ErrString;              // g_103f9894
extern u16 *NextArg;                // g_103f9898

void __fastcall substr(cmdtab *e, u16 *arg, u16 *pat);
int __fastcall tailmatch(const u16 *a, const u16 *b, int);
u16 *__cdecl nextword();

int __fastcall crack_cmd(const cmdtab *tab, u16 *arg, u16 *(__cdecl *nextwordFn)(void), int)
{
    const cmdtab *e = p2tab;
    u16 *pp;
    u16 *ap;

    if (arg == 0 || g_102f9931 == 0) {
        ErrString = arg;
        substr((cmdtab *)e, arg, (u16 *)tab);
        return e->ret;
    }
    ErrString = arg;
    for (;;) {
        pp = e->pattern;
        ap = arg;
        for (;;) {
            u16 c = *pp;
            switch (c) {
            case 0:
                if (*ap != 0)
                    break;
                if (e->kind & 0x20) {
                    substr((cmdtab *)e, arg, pp);
                    return e->ret;
                }
                if (e->kind == 8) {
                    substr((cmdtab *)e, arg, pp);
                    return e->ret;
                }
                substr((cmdtab *)e, 0, pp);
                return e->ret;
            case '-':
                if (*ap != '-')
                    break;
                ap++;
                pp++;
                continue;
            case '#':
                if (*ap == 0) {
                    ap = nextword();
                    NextArg = ap;
                }
                substr((cmdtab *)e, ap, pp);
                return e->ret;
            case '*':
                if (*ap != 0 && tailmatch(ap, pp, 0)) {
                    substr((cmdtab *)e, ap, pp);
                    return e->ret;
                }
                break;
            default:
                if (c != *ap)
                    break;
                ap++;
                pp++;
                continue;
            }
            break;
        }
        e++;
        if (e->kind == 0)
            break;
    }
    return 0;
}
