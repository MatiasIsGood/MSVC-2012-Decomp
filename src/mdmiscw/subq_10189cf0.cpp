// build: /Zc:wchar_t-
// WvmMdInitEntry from mdmiscw.obj: managed/native decision for the entry being compiled.

struct SSR {
    char pad_0[0x20];
    unsigned flags;                                // 0x20
};

struct Module {
    char pad_0[0x398];
    unsigned char flags454;                        // 0x398
};

struct TlsWvm {
    char pad_0[0x850];
    Module *module;                                // 0x850
    char pad_854[0xdcd4 - 0x854];
    int field_dcd4;                                // 0xdcd4
    int field_dcd8;                                // 0xdcd8
    int field_dcdc;                                // 0xdcdc
    int field_dce0;                                // 0xdce0
    char pad_dce4[0xdd24 - 0xdce4];
    SSR *Entry;                                    // 0xdd24
    char pad_dd28[0x123f4 - 0xdd28];
    int Wvm_flag;                                  // 0x123f4
    int FWvmCanCompileFunc;                        // 0x123f8
    int FWvmMapSsrEntrys;                          // 0x123fc
    int FWvmManagedNative;                         // 0x12400
    char pad_12404[0x12418 - 0x12404];
    int field_12418;                               // 0x12418
};

extern "C" unsigned long __readfsdword(unsigned long);
extern "C" int tls_index;
extern int NoCodeGenPass;
extern int WvmUnsupportedCode;

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmAmbientManaged;
extern AccessControlled<int, ValidateNoWorkerWrite> RTC_GZFlag;

static __forceinline TlsWvm *Tls()
{
    return (TlsWvm *)((void **)__readfsdword(0x2c))[tls_index];
}

// @ 0x10189cf0 open 73% regalloc: zero temp in edx there vs ebx here, Module kept in eax there; flags454 read at Module+0x398 with bits 2/1; the profile moved blocks
void __fastcall WvmMdInitEntry(void)
{
    TlsWvm *tls = Tls();
    unsigned fl;
    Module *mf2;
    SSR *e;

    if (tls->Wvm_flag != 0 && tls->FWvmCanCompileFunc == 0)
        tls->Wvm_flag = 0;
    e = tls->Entry;
    fl = e->flags;
    mf2 = tls->module;
    tls->FWvmManagedNative = FWvmAmbientManaged.value;
    if ((fl & 0x1000000) == 0) {
        if ((fl & 0x800000) == 0) {
            if ((mf2->flags454 & 2) == 0) {
                if (NoCodeGenPass == 0)
                    e->flags = (FWvmAmbientManaged.value != 0 ? 0x1000000 : 0x800000) | fl;
            } else {
                if (tls->FWvmCanCompileFunc == 0) {
                    tls->Wvm_flag = 0;
                    tls->FWvmMapSsrEntrys = 1;
                    e->flags = (fl & 0xfeffffff) | 0x800000;
                } else {
                    tls->Wvm_flag = 1;
                    tls->FWvmMapSsrEntrys = 0;
                }
                if (NoCodeGenPass == 0)
                    e->flags |= 0x1000000;
            }
        } else if ((mf2->flags454 & 2) != 0) {
            if ((mf2->flags454 & 1) != 0)
                tls->field_12418 = 0x80;
        } else {
            tls->FWvmManagedNative = 0;
        }
    } else if ((mf2->flags454 & 2) == 0) {
        tls->FWvmManagedNative = 1;
    } else if (tls->FWvmCanCompileFunc == 0) {
        tls->Wvm_flag = 0;
        tls->FWvmMapSsrEntrys = 1;
        e->flags = (fl & 0xfeffffff) | 0x800000;
    } else {
        tls->Wvm_flag = 1;
        tls->FWvmMapSsrEntrys = 0;
    }
    if ((mf2->flags454 & 2) != 0) {
        tls->field_dce0 = 0;
        tls->field_dcdc = 0;
        tls->field_dcd8 = 0;
        RTC_GZFlag.value = 0;
        tls->field_dcd4 = 0;
    }
}

