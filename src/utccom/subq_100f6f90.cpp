// build: ltcg /Ob1 /EHs-c- /GS
// @ 0x100f6f90 open 100% layout: block order not provable (best 164 vs 161)
// CPublicSym::XPublicSym::SzNameDefaultSym from utccom.obj: for symbol kind 7
// make a CLinkData for the default name and hand it to the caller.
#include <excpt.h>
#include <stddef.h>
#include <stdlib.h>

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
struct _GUID;
struct ILinkDataRO;
struct ILinkDataRW;
extern "C" const _GUID _GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78;
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};
void LtcgGetSymDefaultName(tagSYMBOL *, void *);

// As in link_factories.cpp, the linked allocator ignores the size argument.
struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];
struct CLinkData {
    void *buffer;
    int field_4, size, mode, field_10;
    struct XLinkDataRO {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    } ro;
    struct XLinkDataRW {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    } rw;
    static void *operator new(unsigned);
    int ExternalQueryInterface(const _GUID *, void **);
    __forceinline CLinkData() {
        field_10 = 0;
        buffer = 0;
        size = 0;
        mode = 0;
    }
};

void *CLinkData::operator new(unsigned)
{
    tagRECYCLEDATA &cache = RecycleData[6];
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(CLinkData));
}

enum __MIDL___MIDL_itf_objint_0000_0000_0001 { };
typedef __MIDL___MIDL_itf_objint_0000_0000_0001 SymKind;

struct CPublicSym {
    CPublicSym();
    tagSYMBOL *symbol;
    int field_4;
    struct XPublicSym {
        virtual long __stdcall SzName(ILinkDataRO **);
        virtual long __stdcall SymType(SymKind *);
        virtual long __stdcall Slot2();
        virtual long __stdcall Slot3();
        virtual long __stdcall Slot4();
        virtual long __stdcall Slot5();
        virtual long __stdcall Slot6();
        virtual long __stdcall GetKind(int *kind);
        virtual long __stdcall SzNameDefaultSym(ILinkDataRO **);
    } iface;
};

CPublicSym::CPublicSym() : symbol(0), field_4(0) {}

template<class T, class I>
__forceinline T *owner(I *iface)
{
    return (T *)((char *)iface - offsetof(T, iface));
}

long __stdcall CPublicSym::XPublicSym::SzNameDefaultSym(ILinkDataRO **out)
{
    int kind;
    long hr = GetKind(&kind);
    if (hr < 0)
        return hr;
    __try {
        if (kind != 7)
            return 0x80004005;
        CLinkData *data = new CLinkData;
        if (!data)
            return 0x8007000e;
        data->mode = 1;
        data->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)out);
        CPublicSym *self = owner<CPublicSym>(this);
        LtcgGetSymDefaultName(self->symbol, data);
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}
