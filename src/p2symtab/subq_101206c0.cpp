// build: ltcg /Oi
// The object-file name of a symbol in the thread's temporary buffer: its own name
// (truncated to the module's -H length), or a made-up one for unnamed symbols.
#include <stdio.h>

struct tagMOD {
    char field_0[0x38c];
    unsigned extNameLen;        // +0x38c
};
struct tagSYMBOL {
    char field_0[4];
    char *name;                 // +4
    char field_8[0x20];
    unsigned long key;          // +0x28
    char field_2c[8];
    unsigned char cls;          // +0x34
    unsigned char subcls;       // +0x35
    unsigned char attr;         // +0x36
    char field_37[8];
    unsigned char field_3f;     // +0x3f
    char field_40[3];
    unsigned long field_43;     // +0x43
    unsigned short field_47;    // +0x47
    char field_49[0x1a];
    unsigned char field_63;     // +0x63
};
struct ThreadState {
    char field_0[0x850];
    tagMOD *mod;                // +0x850
    char field_854[0x2024];
    char name2[0x402];           // +0x2878
};
extern __declspec(thread) ThreadState tls_0;
extern const char g_100188ec[], g_100188f0[], g_100188f4[], g_100188f8[];
extern const char g_10018900[], g_10018904[], g_10018908[], g_100189c8[];
extern const char g_1002a748[], g_1002a74c[], g_1002a75c[];
extern const char g_10018870[];

__declspec(noreturn) void __cdecl assert(const char *, ...);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char *, unsigned, const char *);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char *, unsigned, const char *);
extern "C" __declspec(dllimport) unsigned __cdecl strlen(const char *);
int our_ltoa(char *out, int, unsigned long, int);
unsigned long SSGetFunctionAssignedID(tagSYMBOL *);
char *GetShortFunctionName(void *);
template <unsigned N> int sprintf_s(char (&buf)[N], const char *format, ...);

// @ 0x101206c0 open 41% other: the 2012 arms use sprintf_s formats where 2005 built the characters by hand; profile block order
char *__fastcall namestring2(tagSYMBOL *s, unsigned char withHash)
{
    char *buf = tls_0.name2;
    if (s->name != 0) {
        if (strlen(s->name) >= 0x1020)
            assert(g_10018870, 0x9e7);
        strcpy_s(buf, 0x1020, s->name);
        if (tls_0.mod != 0 && tls_0.mod->extNameLen != 0) {
            if (tls_0.mod->extNameLen >= 0x1020)
                assert(g_10018870, 0x9f1);
            buf[tls_0.mod->extNameLen] = 0;
        }
        if (buf[0] == '?')
            return buf;
    }
    switch (s->cls) {
    case 1: {
        int n;
        if (s->name == 0) {
            buf[0] = '$';
            if (s->subcls == '$') {
                buf[1] = 'S';
                n = 2;
            } else if (s->subcls == '%') {
                buf[1] = 'S';
                buf[2] = 'G';
                n = 3;
            } else {
                buf[1] = 'T';
                n = 2;
            }
        } else {
            unsigned k = (s->attr >> 14) & 7;
            if (k != 1 && k != 3)
                break;
            if (strlen(buf) + 1 >= 0x1020)
                assert(g_10018870, 0xa19);
            strcat_s(buf, 0x1020, "$");
            if (s->field_3f <= 2)
                break;
            n = (int)strlen(buf);
        }
        our_ltoa(buf + n, 0, s->key, 0x1020 - n);
        break;
    }
    case 3: {
        char num[0x14];
        unsigned sub = s->subcls;
        if (sub == 0) {
            if (strlen(buf) >= 0x101f)
                assert(g_10018870, 0xa38);
            strcat_s(buf, 0x1020, "$");
        } else if (sub == 'Z') {
            strcat_s(buf, 0x1020, "__annotation$");
        } else {
            if (s->name != 0)
                break;
            strcpy_s(buf, 0x1020, "$L");
            if ((s->field_43 & 0x10) != 0)
                strcat_s(buf, 0x1020, "C");
            else if ((s->field_43 & 4) != 0)
                strcat_s(buf, 0x1020, "L");
            else
                strcat_s(buf, 0x1020, "N");
            our_ltoa(num, 0, s->field_3f, 0x14);
            strcat_s(buf, 0x1020, num);
        }
        our_ltoa(buf + strlen(buf), 0, s->key, 0x1020 - (int)strlen(buf));
        break;
    }
    case 4: {
        if (s->name != 0)
            break;
        buf[0] = '$';
        buf[1] = 'E';
        our_ltoa(buf + 2, 0, s->key, 0x101e);
        break;
    }
    case 9:
        break;
    default:
        __assume(0);
    }
    return buf;
}
