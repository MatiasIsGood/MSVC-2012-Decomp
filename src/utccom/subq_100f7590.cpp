// build: ltcg /GS-
// The core of the COM CodeGen entry: hands the import data to the LTCG order lists and runs the link.
#include <excpt.h>

struct _GUID;
struct _EXCEPTION_POINTERS;
struct ILinkDataRO;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct InterlockedCounter { volatile long value; };

extern AccessControlled<int, ValidateNoWorkerWrite> WinMDOnly;
extern int Argc;
extern char **Argv;
extern volatile long AbortInProgress;
extern InterlockedCounter Nerrors;

int __fastcall ComExceptFilter(unsigned long code, _EXCEPTION_POINTERS *info);

struct ILinkDataRO {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual long __stdcall GetData(unsigned long *, unsigned __int64 **);
};

struct CLinkData {
    void *buffer;                // 0x00
    int field_4;                 // 0x04
    int size;                    // 0x08
    int field_c;                 // 0x0c
    int field_10;                // 0x10
    struct XLinkDataRO {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    } ro;                        // 0x14
    struct XLinkDataRW {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    } rw;                        // 0x18
    static void *operator new(unsigned);
    int ExternalQueryInterface(const _GUID *, void **);
    __forceinline CLinkData() throw() {
        field_10 = 0;
        buffer = 0;
        size = 0;
        field_c = 0;
    }
};

extern "C" const _GUID _GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78;

void MainCont();
void MainEnd();
void ModReleasePchs();
void MscProcessSwitches();
void LtcgMarkExtRefSyms(void *symbols);
void LtcgGetOrderList(void *data);
void LtcgGetNonICFCandidateList(void *data);
void LtcgGenerateWinMDOnly();
void LtcgUnmapAllFiles();
void realfreefreedpools();
void freemem(int pool);
extern "C" void __fastcall ExitPass(unsigned long code);

struct CC2 {
    int field_0;                 // 0x00
    char field_4[0x10];
    struct XObjHandler6 {
        virtual long __stdcall CodeGenCore(int argc, unsigned short **argv, ILinkDataRO *data,
                                           ILinkDataRO **out1, ILinkDataRO **out2);
    } handler;
};

// @ 0x100f7590 open 76% frame: SEH prologue differs (SEH_prolog + 0xc frame vs the original's SEH_prolog4 + 8), plus register and profiled block layout
long __stdcall CC2::XObjHandler6::CodeGenCore(int argc, unsigned short **argv, ILinkDataRO *data,
                                              ILinkDataRO **out1, ILinkDataRO **out2)
{
    __try {
        unsigned long size;
        unsigned __int64 *symbols;
        if (data->GetData(&size, &symbols) < 0)
            return 0x80004005;
        size /= sizeof(*symbols);
        LtcgMarkExtRefSyms(symbols);
        Argc = argc + 1;
        Argv = (char **)((char *)argv - 4);
        MscProcessSwitches();
        if (!WinMDOnly.value) {
            MainCont();
            ModReleasePchs();
            MainEnd();
        } else {
            LtcgGenerateWinMDOnly();
        }
        CLinkData *link = new CLinkData;
        if (!link)
            return 0x8007000e;
        link->field_c = 1;
        link->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)out1);
        LtcgGetOrderList(link);
        if (out2) {
            link = new CLinkData;
            if (!link)
                return 0x8007000e;
            link->field_c = 1;
            link->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)out2);
            LtcgGetNonICFCandidateList(link);
        }
        freemem(0x1e);
        LtcgUnmapAllFiles();
        freemem(5);
        realfreefreedpools();
        if (AbortInProgress)
            ExitPass(0x80);
        ((CC2 *)((char *)this - 0x14))->field_0 = 0;
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return Nerrors.value ? 0x80004005 : 0;
}
