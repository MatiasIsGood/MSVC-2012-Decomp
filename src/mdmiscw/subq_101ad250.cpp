// WvmGetUnsupportedIntrinsicFromMSIL: which unsupported-construct bits an intrinsic call sets in
// managed code.

class Tuple {
public:
    char field_0[0x48];
    unsigned short intrinNum;   // 0x48
};

struct tagGLOBALSTATE {
    char field_0[0x398];
    unsigned char flags_398;    // 0x398
};
extern __declspec(thread) tagGLOBALSTATE *tls_850;

extern unsigned Intrin_attrs[];   // 0x18-byte entries, flags at +0
extern unsigned g_102e767c[];     // 0x18-byte entries, a second word
extern int DeferredDiagnosticPragma;
extern int FWvmSafe;

static __forceinline unsigned IntrinAttrs(unsigned n)
{
    return *(unsigned *)((char *)Intrin_attrs + n * 0x18);
}
static __forceinline unsigned IntrinData(unsigned n)
{
    return *(unsigned *)((char *)g_102e767c + n * 0x18);
}

// @ 0x101ad250 open 34% other: only the 2005 algorithm skeleton is in - the 2012 body is 714 bytes (568 cold) with a much larger intrinsic-number decision tree, a second Intrin table (g_102e767c), DeferredDiagnosticPragma / FWvmSafe / tls flag guards, and profile-moved cold blocks that are not yet reconstructed
int __fastcall WvmGetUnsupportedIntrinsicFromMSIL(Tuple *t)
{
    unsigned r = 0;
    unsigned n = t->intrinNum;
    unsigned attrs = IntrinAttrs(n);
    unsigned data = IntrinData(n);
    int ok40 = 0;

    if (DeferredDiagnosticPragma != 0) {
        if (FWvmSafe == 0) {
            if ((tls_850->flags_398 & 1) == 0) {
                if ((attrs & 0x10000000) != 0) {
                    if (attrs & 0x40000)
                        r |= 0x800;
                    return r;
                }
            }
        }
    }
    if ((attrs & 0x1c000000) == 0) {
        ok40 = 1;
    } else {
        switch (n) {
        case 0x10: case 0x17: case 0x60: case 0x64: case 0x68: case 0x6a: case 0x6e:
        case 0x86: case 0x87: case 0x88: case 0x89: case 0x8a: case 0x8b:
        case 0xaf: case 0xb0: case 0xe6: case 0xe7: case 0xe8: case 0x150:
            if (FWvmSafe != 0)
                ok40 = 1;
            break;
        case 0xdc: case 0xdd: case 0x221:
            if ((tls_850->flags_398 & 1) == 0)
                r = 0x100;
            break;
        }
    }
    (void)data;
    if (ok40)
        r = 0x40;
    if (attrs & 0x40000)
        r |= 0x800;
    if ((attrs & 0xb) != 0 || (attrs & 0x100000) != 0)
        r |= 0x40;
    return r;
}
