typedef unsigned short WChar;

struct tagBV {
    int field_0;              // +0
    unsigned char field_4;    // +4
};

struct cmdtab {
    WChar *name;              // +0
    int field_4;              // +4
    unsigned char code;       // +8
    unsigned char flags;      // +9
    char field_a[2];
};

extern cmdtab g_102f9928[];
extern unsigned char g_102f9931;
extern WChar *g_103f9894;
extern WChar *g_103f9898;

unsigned short *__cdecl nextword();
void __fastcall substr(const cmdtab *, const WChar *, int);
int __fastcall tailmatch(const WChar *, const WChar *, int);

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };

extern AccessControlled<int, ValidateNoWorkerWrite> LibD;
extern AccessControlled<int, ValidateNoWorkerWrite> LibDd;
extern AccessControlled<int, ValidateNoWorkerWrite> LibL;
extern AccessControlled<int, ValidateNoWorkerWrite> LibLd;
extern AccessControlled<int, ValidateNoWorkerWrite> LibT;
extern AccessControlled<int, ValidateNoWorkerWrite> LibTd;

struct tagGLOBALSTATE {
    char field_0[0x398];
    unsigned flags_398;        // 0x398
};
extern __declspec(thread) tagGLOBALSTATE *tls_850;

// @ 0x10187c20 open 62% layout: the profile's block order (the flags&2 arm out of line, the LibTd arm in a cold piece) and a speed build that keeps the string returns inline instead of sharing tails
char *__fastcall default_lib()
{
    unsigned flags = tls_850->flags_398;
    if (flags & 2) {
        if (flags & 1)
            return 0;
        if (LibLd.value)
            return "LIBCMTD";
        if (LibL.value)
            return "LIBCMT";
    }
    if (LibDd.value)
        return "MSVCRTD";
    if (LibTd.value)
        return (flags & 0x78000000) ? "LIBCMTGD" : "LIBCMTD";
    if (LibLd.value)
        return "LIBCD";
    if (LibD.value)
        return "MSVCRT";
    if (!LibT.value)
        return LibL.value ? "LIBC" : 0;
    return (flags & 0x78000000) ? "LIBCMTG" : "LIBCMT";
}

// @ 0x100f9730 open 87% layout: the profile keeps the match test at the loop top and the '*' arm in a cold piece; ours rotates the loop and keeps everything inline
int __fastcall crack_cmd(const cmdtab *cmd, WChar *arg, WChar *(__cdecl *get)(void), int)
{
    WChar *p, *q;

    if (!arg)
        return 0;
    g_103f9894 = arg;
    if (!g_102f9931)
        return 0;
    for (cmdtab *entry = g_102f9928; entry->flags; ++entry) {
        p = arg;
        q = entry->name;
        while (*q) {
            WChar c = *q;
            if (c == '-') {
                if (*p != '-')
                    break;
                ++p;
                ++q;
                continue;
            }
            if (c == '#') {
                if (!*p) {
                    p = nextword();
                    g_103f9898 = p;
                }
                substr(entry, p, (int)q);
                return entry->code;
            }
            if (c == '*') {
                if (!*p || !tailmatch(q, p, (int)q))
                    break;
                substr(entry, p, (int)q);
                return entry->code;
            }
            if (c != *p)
                break;
            ++p;
            ++q;
        }
        if (*q)
            continue;
        if (!*p) {
            if (entry->flags & 0x20) {
                p = nextword();
                g_103f9898 = p;
            } else if (entry->flags == 8) {
                p = arg;
            } else {
                p = 0;
            }
            substr(entry, p, (int)q);
            return entry->code;
        }
    }
    return 0;
}

struct tagBLOCK {
    tagBLOCK *next;           // 0x00
    tagBLOCK *prev;           // 0x04
    tagBLOCK *incoming;       // 0x08
    tagBLOCK *outgoing;       // 0x0c
    char field_10[8];         // 0x10
    unsigned flags;           // 0x18
    char field_1c[0x10];      // 0x1c
    tagBV *field_2c;          // 0x2c
    tagBV *field_30;          // 0x30
    tagBV *field_34;          // 0x34
    char field_38[8];         // 0x38
    tagBV *field_40;          // 0x40
    tagBV *field_44;          // 0x44
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;      // 0x08
};
struct tagBLOCKLIST;

enum tagMEMPOOL { MEMPOOL_9 = 9 };

tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall SbvFreeList(tagBV *);
void __fastcall SbvFree(tagBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
void __fastcall PtInlParamsGenKill(tagFUNC *, tagBV *);
void __fastcall PtInlIterateParamSets(tagFUNC *);
void __fastcall PtInlGetMinParamSets(tagFUNC *, tagBLOCKLIST *, tagBV *, tagBV *, tagBV *);
