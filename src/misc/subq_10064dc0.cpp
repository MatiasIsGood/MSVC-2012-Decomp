// MscDeleteUnrefSsr: under /LTCG /OPT:REF free an unreferenced ssr (other than __fltused); returns 1 if freed.
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;                         // 0x04
    char field_8[0x18];
    unsigned field_20;                  // 0x20
    char field_24[0x20];
    unsigned char field_44;             // 0x44
    char field_45[0x17];
    char field_5c;
    unsigned short field_5d;            // 0x5d
};
#pragma pack(pop)
#pragma pack(pop)

struct tagMODULE {
    char field_0[0x394];
    unsigned field_394;
    unsigned char field_398;            // 0x398
};

extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> OptRef;
extern AccessControlled<int, ValidateNoWorkerWrite> BGIEnabled;
extern __declspec(thread) char tls_8[];
extern char g_10018724[];

#define Module (*(tagMODULE **)(tls_8 + 0x850))

unsigned int __fastcall SsrFree(tagSYMBOL *);
int __cdecl memcmp(const void *, const void *, unsigned);

// @ 0x10064dc0 open 75%
unsigned char __fastcall MscDeleteUnrefSsr(tagSYMBOL *ssr)
{
    if (Ltcg.value == 0)
        return 0;
    if (OptRef.value == 0)
        return 0;
    if (ssr->field_5d != 0)
        return 0;
    if (ssr->field_20 & 0x2000)
        return 0;
    if (BGIEnabled.value != 0) {
        if (Module == 0)
            return 0;
    } else if ((Module->field_398 & 2) != 0 && (ssr->field_20 & 0x2000000) != 0) {
        return 0;
    }
    if (ssr->field_44 & 1)
        return 0;
    if (memcmp(ssr->name, g_10018724, 0xa) == 0)
        return 0;
    return (unsigned char)SsrFree(ssr);
}
