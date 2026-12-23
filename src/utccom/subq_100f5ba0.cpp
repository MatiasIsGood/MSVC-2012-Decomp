// build: /EHs-c- /GS
// @ 0x100f5ba0 open 79%
// CCOFFSym::XCOFFSymRW::SzName(ILinkDataRO **) from utccom.obj: take a CLinkData from the
// recycled-data pool, hand out its RO/RW interfaces, then give it the COFF symbol's name.
// Shape per the 2005 reference source (MSVC-2005-Decomp c2/utccom.c) and this binary's
// offsets; the pool allocation is inlined here as the original has it.
#include <excpt.h>
#include <new>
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
void *__fastcall AllocBuffer(void *, int);
int __fastcall CoffGetSymName(void *, char **);
void __fastcall CoffCopySymName(void *, char *);

struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];

// The object handed out through the COM interfaces: a name buffer, the fields the
// constructors here set, and the two interface vtables at 0x14 and 0x18.
struct CLinkData {
    char *buffer;
    int size, field_8, mode, field_10;
    struct XLinkDataRO {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    } ro;
    struct XLinkDataRW {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    } rw;
    int ExternalQueryInterface(const _GUID *, void **);
};

struct CCOFFSym {
    void *entry;
    char field_4[0x14];
    struct XCOFFSymRW {
        virtual long __stdcall SzName(ILinkDataRO **);
    } iface;
};

template<class T, class I>
__forceinline T *owner(I *iface)
{
    return (T *)((char *)iface - offsetof(T, iface));
}

long __stdcall CCOFFSym::XCOFFSymRW::SzName(ILinkDataRO **out)
{
    CLinkData *data;
    tagRECYCLEDATA &cache = RecycleData[6];
    if (cache.count > 0)
        data = (CLinkData *)cache.objects[--cache.count];
    else
        data = (CLinkData *)malloc(sizeof(CLinkData));
    if (data) {
        ::new (&data->ro) CLinkData::XLinkDataRO;
        ::new (&data->rw) CLinkData::XLinkDataRW;
        data->field_10 = 0;
        data->buffer = 0;
        data->field_8 = 0;
        data->mode = 0;
    }
    if (!data)
        return 0x8007000e;
    data->mode = 1;
    data->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)out);
    CCOFFSym *self = owner<CCOFFSym>(this);
    __try {
        char *name;
        int len = CoffGetSymName(self->entry, &name);
        if (len > 0) {
            data->buffer = name;
            data->size = len;
        } else {
            char *p = (char *)AllocBuffer(data, -len);
            CoffCopySymName(self->entry, p);
        }
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}
