// Interface functions that hand out a name of the linked program as an object of its own.
// build: ltcg /Ob1 /EHs-c- /GS
#include <excpt.h>
#include <stddef.h>

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
extern "C" __declspec(dllimport) void *__cdecl malloc(unsigned);
struct _GUID;
struct ILinkDataRO;
extern "C" const _GUID _GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78;       // ILinkDataRO
struct tagSYMBOL;
int CoffGetSymName(void *, char **);
int CoffCopySymName(void *, char *, int);
void LtcgGetSymDefaultName(tagSYMBOL *, void *);

struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];
static __forceinline void *Recycled(int kind, unsigned size)
{
    tagRECYCLEDATA &cache = RecycleData[kind];
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(size);
}

struct CLinkData {
    void *buffer;
    int size, ownsData, mode;
    long references;
    struct XLinkDataRO { virtual long __stdcall QueryInterface(const _GUID &, void **); } ro;
    struct XLinkDataRW { virtual long __stdcall QueryInterface(const _GUID &, void **); } rw;
    static void *operator new(unsigned);
    static __forceinline void *operator new(unsigned size, int) { return Recycled(6, size); }     // the same, in place
    int ExternalQueryInterface(const _GUID *, void **);
    void *AllocBuffer(int);
    __forceinline CLinkData() {
        references = 0;
        buffer = 0;
        ownsData = 0;
        mode = 0;
    }
};
void *CLinkData::operator new(unsigned size) { return Recycled(6, size); }

struct CPublicSym {
    CPublicSym();
    tagSYMBOL *symbol;
    long references;
    struct XPublicSym {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall AddRef();
        virtual unsigned long __stdcall Release();
        virtual long __stdcall field_c();
        virtual long __stdcall field_10();
        virtual long __stdcall field_14();
        virtual long __stdcall field_18();
        virtual long __stdcall SymType(int *);
        virtual long __stdcall SzNameDefaultSym(ILinkDataRO **);
    } iface;
};
struct CCOFFSym {
    CCOFFSym();
    void *record;
    unsigned long index;
    int field_8;
    long references;
    void *aux, *symbolRO;
    struct XCOFFSymRW { virtual long __stdcall SzName(ILinkDataRO **); } symbolRW;
};
// Constructors out of line emit the tables of the interfaces, so that the whole-program link leaves the methods their
// public stdcall convention.
CPublicSym::CPublicSym() {}
CCOFFSym::CCOFFSym() {}

template<class T, class I>
__forceinline T *owner(I *iface, unsigned offset)
{
    return (T *)((char *)iface - offset);
}

// @ 0x100f5ba0 forced 0,1,3,4,6,8,9,11,13,17,10,5,7,12/2,14,15,16; conv ?CoffCopySymName@@YIHPAXPADH@Z dead=2
long __stdcall CCOFFSym::XCOFFSymRW::SzName(ILinkDataRO **out)
{
    CLinkData *data = new (0) CLinkData;
    if (!data)
        return 0x8007000e;
    data->mode = 1;
    data->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)out);
    CCOFFSym *self = owner<CCOFFSym>(this, offsetof(CCOFFSym, symbolRW));
    __try {
        void *record = self->record;
        char *name;
        int length = CoffGetSymName(record, &name);
        if (length > 0) {
            data->buffer = name;
            data->size = length;
        } else {
            length = -length;
            name = (char *)data->AllocBuffer(length);
            CoffCopySymName(record, name, length);          // does not read the length
        }
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x100f6f90 forced 0,1,3,4,6,8,10,14,5,9/2,7,11,12,13
long __stdcall CPublicSym::XPublicSym::SzNameDefaultSym(ILinkDataRO **out)
{
    int type;
    long result = SymType(&type);
    if (result < 0)
        return result;
    __try {
        if (type != 7)
            return 0x80004005;
        CLinkData *data = new CLinkData;
        if (!data)
            return 0x8007000e;
        data->mode = 1;
        data->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)out);
        LtcgGetSymDefaultName(owner<CPublicSym>(this, offsetof(CPublicSym, iface))->symbol, data);
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}
