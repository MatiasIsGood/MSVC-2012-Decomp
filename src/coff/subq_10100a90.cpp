// Opens the object file and builds the CoffInit block (coff.obj).
// Partial: the mainline is reconstructed; the stamp chain is approximate.
#include <stdio.h>
#include <wchar.h>

struct tagMOD;
struct tagSYMBOL;
struct COFF_INIT {
    unsigned short version;       // 0x00
    unsigned short machine;       // 0x02
    int f04;                      // 0x04
    wchar_t *modname;             // 0x08
    FILE *obj;                    // 0x0c
    void *memallo;                // 0x10
    void *fatal;                  // 0x14
    void *gettime;                // 0x18
    unsigned stamp;               // 0x1c
    int ltcgmeta;                 // 0x20
};
struct tagMOD {
    tagMOD *next;                 // 0x00
    wchar_t *name;                // 0x04
    char field_8[0x348 - 8];
    int glByte;                   // 0x348
    char field_34c[0x388 - 0x34c];
    unsigned flags388;            // 0x388
    char field_38c[0x394 - 0x38c];
    unsigned flags394;            // 0x394
};

extern int P2IsCOM;
extern FILE *Obj;
extern wchar_t *Obj_name;
extern int ObjDirty;
extern tagMOD *ModListHead;
extern int Fcvtcil;
extern int Ltcg;
extern int CilToObjPass;
extern int PogoMasterFlag;
extern tagSYMBOL *Drectve;
extern wchar_t g_100163b4[];
extern void *g_100163bc;
extern void *g_100163c0;
extern void *g_100163c8;
extern void *g_100163d4;
extern char g_10027730[];
extern void *coff_fatal;
extern void *coff_memallo;
extern void *coff_gettime;
extern void (*obj_setcurrent)(tagSYMBOL *);
extern void (*obj_mbyte)(const char *, int);
extern void (*obj_comments)();
extern __declspec(thread) char tls_0[];

char *getmem(unsigned, unsigned);
wchar_t *pwcsdup(wchar_t *, unsigned);
int CoffInit(COFF_INIT *);
int newkey();
tagSYMBOL *newseg(void *, void *, unsigned long, int);
wchar_t *__NMSG_TEXT(unsigned);
void io_fatal(int, ...);
void assert(char *, unsigned);

// @ 0x10100a90 open 64%
void __fastcall coff_start(void)
{
    int stamp;
    if (!P2IsCOM) {
        Obj = 0;
        if (_wfopen_s(&Obj, Obj_name, g_100163b4) != 0) {
            wchar_t *text = __NMSG_TEXT(0xd2);
            io_fatal(0x53, Obj_name, text);
        }
    }
    tagMOD *module = ModListHead;
    ObjDirty = 1;
    if (module->flags388 & 4)
        stamp = 0xd4;
    else if (module->glByte == 0) {
        if (Fcvtcil)
            stamp = 0xd0;
        else if (!Ltcg)
            stamp = 0xce;
        else if (PogoMasterFlag == 1)
            stamp = 0xd2;
        else
            stamp = (PogoMasterFlag == 2) ? 0xd7 : 0xd2;
    } else if (module->glByte == 1) {
        if (Fcvtcil)
            stamp = 0xd1;
        else if (!Ltcg)
            stamp = 0xcf;
        else if (PogoMasterFlag == 1)
            stamp = 0xd5;
        else
            stamp = (PogoMasterFlag == 2) ? 0xd8 : 0xd3;
    } else
        stamp = 0;
    COFF_INIT *ci = (COFF_INIT *)getmem(0xa, sizeof(COFF_INIT));
    ci->version = 1;
    ci->obj = Obj;
    ci->machine = (unsigned short)(CilToObjPass ? 0xc13 : 0x8664);
    ci->f04 = -1;
    wchar_t *modname = *(wchar_t **)(tls_0 + 0x854);
    if (modname != 0) {
        int n = (int)(wcslen(modname) + 1) * 2;
        wchar_t *copy = pwcsdup(modname, 0xa);
        (void)n;
        ci->modname = copy;
    }
    ci->fatal = coff_fatal;
    ci->memallo = coff_memallo;
    ci->gettime = coff_gettime;
    ci->stamp = stamp ? (stamp << 16 | 0xee66) : 0;
    *(tagMOD **)(tls_0 + 0x850) = ModListHead;
    while (*(tagMOD **)(tls_0 + 0x850)) {
        tagMOD *m = *(tagMOD **)(tls_0 + 0x850);
        *(wchar_t **)(tls_0 + 0x854) = m->name;
        if (m->flags394 & 0x1000) {
            ci->ltcgmeta = 1;
            break;
        }
        *(tagMOD **)(tls_0 + 0x850) = m->next;
    }
    if (!CoffInit(ci))
        assert(g_10027730, 0x11d);
    if (Fcvtcil)
        return;
    unsigned key = newkey();
    Drectve = newseg(g_100163c8, g_100163c0, key, 0xa);
    *(int *)((char *)Drectve + 0x43) = 1;
    *(unsigned char *)((char *)Drectve + 0x4b) = 0;
    if (Fcvtcil)
        return;
    obj_setcurrent(Drectve);
    obj_mbyte("   ", 3);
    *(int *)((char *)Drectve + 0x18) += 3;
    obj_comments();
}
