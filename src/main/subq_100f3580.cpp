// build: ltcg /Ob1 /GS
// @ 0x100f3580 open 72%
// The end of a compilation: finish the object file and unmap metadata tagMODs.
// MainEnd() from main.obj, under the driver's SEH guard.
#include <excpt.h>

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

struct tagMOD {
    tagMOD *next;                      // 0x000
    void *name;                        // 0x004
    char pad_388[0x388 - 8];
    unsigned flags388;                 // 0x388
};

struct ThreadState {
    char field_0[0x850];
    tagMOD *mod;                       // 0x850 tagMOD
    void *symtab;                      // 0x854 tagMODname
};
__declspec(thread) volatile ThreadState tls_0;
#define tls_850 tls_0.mod
#define tls_854 tls_0.symtab

extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<int, ValidateNoWorkerWrite> CilToObjPass;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoOverride;
extern const unsigned short g_100287c0[];

struct _EXCEPTION_POINTERS;
int ExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
__declspec(noreturn) void assert(const unsigned short *, int);

void __fastcall PogoModuleDone(int flag);
void __fastcall obj_end();
void __fastcall LiModuleEnd();
void __fastcall MSILFinish(tagMOD *mod);

void __fastcall MainEnd(void)
{
    __try {
        if (!CilToObjPass.value && (PogoMasterFlag.value || FPogoOverride.value))
            PogoModuleDone(0);
        obj_end();
        LiModuleEnd();
        for (tls_850 = ModListHead.value; tls_850; tls_850 = tls_850->next) {
            tls_854 = tls_850->name;
            if (tls_850->flags388 & 4)
                MSILFinish(tls_850);
        }
    } __except (ExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        assert(g_100287c0, 0x287);
    }
}
