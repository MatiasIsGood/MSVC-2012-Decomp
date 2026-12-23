// @ 0x10189b30 open 65% regalloc: the body is reconstructed from the 2005 source plus the 2012 listing (thread-state fields 0xdca8..0xdd24 and 0x1073c/0x10740, PogoFlag/PogoMasterFlag/FPogoOverride/RTC_GZFlag/FWvmSafe, WvmMdInitEntry, PogoOverridePragStat, pragstat bit decode), reached with __readfsdword(0x2c); c2 keeps p and v in registers here where the original homes them in an ebp frame (push ecx; push ecx), and the profile's cold-block split is not reproduced
#include <intrin.h>

// Thread state fields this function writes, at the offsets the original code shows.
struct ThreadState {
    char pad_0[0xdca8];
    int loopFlag;               // 0xdca8
    char pad_dcac[0x28];
    int runtimeChecks;          // 0xdcd4
    int rtcShortening;          // 0xdcd8
    int rtcStackVerify;         // 0xdcdc
    int rtcUninit;              // 0xdce0
    char pad_dce4[0x10];
    int globoptFlag;            // 0xdcf4
    int fpoFlag;                // 0xdcf8
    int loopFlag2;              // 0xdcfc
    int bottomOpt;              // 0xdd00
    int gFlag;                  // 0xdd04
    int speed;                  // 0xdd08
    int defaultInt;             // 0xdd0c
    int stackCheck;             // 0xdd10
    char pad_dd14[0x10];
    struct tagFUNC *entry;      // 0xdd24
    char pad_dd28[0x3014];
    int pogoFlag;               // 0x1073c
    int pogoSavedSpeed;         // 0x10740
};
extern "C" unsigned long _tls_index;

struct tagFUNC {
    struct Inner *field_0;       // 0
    char pad_4[0x1c];
    int field_20;               // 0x20
    char pad_24[0x38];
    int field_5c;               // 0x5c
};
struct Inner {
    char pad_0[0x58];
    struct Inner2 *field_58;    // 0x58
};
struct Inner2 {
    char pad_0[0xb7];
    int field_b7;               // 0xb7
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass, PogoMasterFlag, FPogoOverride, RTC_GZFlag, FWvmSafe;
extern int g_103e8100;
void __fastcall WvmMdInitEntry();
void __fastcall PogoOverridePragStat(tagFUNC *);

void __fastcall MscProcessPragstat(tagFUNC *p)
{
    int noCodeGen = NoCodeGenPass.value;
    unsigned v = p->field_20;

    if (noCodeGen != 0 && p->field_0->field_58 != 0)
        p->field_0->field_58->field_b7 = v;
    ThreadState *tls = (ThreadState *)((char *)__readfsdword(0x2c) + _tls_index * 4);
    tls = *(ThreadState **)tls;
    tls->defaultInt = (v >> 8) & 1;
    tls->stackCheck = v >> 31;
    if (tls->pogoFlag == 2 || (noCodeGen != 0 && PogoMasterFlag.value == 2))
        tls->pogoSavedSpeed = (v >> 23) & 1;
    else
        tls->speed = (v >> 23) & 1;
    if (v & 0x40000)
        p->field_20 |= 0x1000;
    tls->gFlag = (v >> 18) & 1;
    tls->bottomOpt = (v & 0x200000) == 0;
    tls->globoptFlag = (v & 0x200000) != 0;
    tls->fpoFlag = (v >> 11) & 1;
    tls->rtcShortening = (v >> 6) & 1;
    tls->rtcStackVerify = (v >> 3) & 1;
    tls->rtcUninit = (v >> 5) & 1;
    tls->runtimeChecks = tls->rtcStackVerify | tls->rtcShortening | tls->rtcUninit;
    if (FPogoOverride.value != 0) {
        PogoOverridePragStat(tls->entry);
        if (tls->runtimeChecks != 0 || RTC_GZFlag.value != 0) {
            tls->bottomOpt = 1;
            tls->globoptFlag = 0;
            tls->fpoFlag = 0;
            tls->loopFlag2 = 0;
        }
    } else if (tls->runtimeChecks != 0 || RTC_GZFlag.value != 0) {
        tls->bottomOpt = 1;
        tls->globoptFlag = 0;
        tls->fpoFlag = 0;
        tls->loopFlag2 = 0;
    }
    WvmMdInitEntry();
    if (tls->globoptFlag != 0 && FWvmSafe.value == 0)
        tls->loopFlag = 1;
    if (g_103e8100 != 0 && (tls->entry->field_5c & 0x100) != 0) {
        tls->bottomOpt = 1;
        tls->globoptFlag = 0;
        tls->loopFlag2 = 0;
    }
}
